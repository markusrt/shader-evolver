/** @class FrameWindow
 *  @brief Display the main application
 *
 * Copyright (c) 2004, Markus Reinhardt -- FrameWindow.cpp
 *
 * This software is provided 'as-is', without any express or implied warranty. 
 * In no event will the authors be held liable for any damages arising from the 
 * use of this software.
 *
 * Permission is granted to anyone to use this software for any purpose, 
 * including commercial applications, and to alter it and redistribute it 
 * freely, subject to the following restrictions:
 *
 * 1. The origin of this software must not be misrepresented; you must not claim 
 *    that you wrote the original software. If you use this software in a 
 *    product, an acknowledgment in the product documentation would be 
 *    appreciated but is not required.
 *
 * 2. Altered source versions must be plainly marked as such, and must not be 
 *    misrepresented as being the original software.
 *
 * 3. This notice may not be removed or altered from any source distribution.
 *
 *
 * This window hosts all ShaderWindows and coordinates the calling
 * of some callback functions
 *
 * @author Markus Reinhardt, m.reinhardt@bitmap-friends.de
 * @version 1.3
 * @date    june 2004
 */
#include <algorithm>
#include <sstream>
#include <iostream>
#include <cmath>

#include "FrameWindow.h"
#include "Evolution.h"
#include "TextureManager.h"
#include "GuiBox.h"

/**
 * Initialize all gui elements and set the glut display mode, window size
 * and position
 * @param pTitlePtr Window title string
 * @param pWidth Window width
 * @param pHeight Window height
 * @param pX X-position
 * @param pY Y-position
 * @param pParent Parent window
 */
FrameWindow::FrameWindow( std::string pTitle, int pWidth, int pHeight, 
  int pX, int pY ) : GlutWindow( pTitle, pWidth, pHeight, pX, pY ),
  _fullScreen( false ), _fps(0), _fps_counter(0), _generation(0) {
  glutInitDisplayMode( GLUT_RGBA | GLUT_DOUBLE );
  glutInitWindowSize( pWidth, pHeight );
  glutInitWindowPosition( pX, pY );
  _time = time( NULL );
  
  _commandInput = new GuiInput( 0, 0, 20, "" );
  _commandSubmit = new GuiButton( 0, 0, "ENTER" );
  _evolve = new GuiButton( 0, 0, "EVOLVE" );
  _undo = new GuiButton( 0, 0, "UNDO" );
  _credits = new GuiButton( 0, 0, "CREDITS" );
  _mem.push_back( new GuiButton( 0, 0, "M1" ) );
  _mem.push_back( new GuiButton( 0, 0, "M2" ) );
  _rec.push_back( new GuiButton( 0, 0, "R1" ) );
  _rec.push_back( new GuiButton( 0, 0, "R2" ) );
  _statusBar = new GuiText( 0, 0, 80, "" );
  _statusBar->setBorderColor( 128, 128, 128 );
  _fpsCounter = new GuiText( 0, 0, 10, "FPS: 100" );
  _fpsCounter->setBorderColor( 0, 0, 0 );
  _creditBox = new GuiBox( 0, 0, 100, 200, 1 );
  _creditBox->isVisible(false);
  _guiElements.push_back( _commandInput );
  _guiElements.push_back( _commandSubmit );
  _guiElements.push_back( _statusBar );
  _guiElements.push_back( _fpsCounter );
  _guiElements.push_back( _mem[0] );
  _guiElements.push_back( _mem[1] );
  _guiElements.push_back( _rec[0] );
  _guiElements.push_back( _rec[1] );
  _guiElements.push_back( _evolve );
  _guiElements.push_back( _undo );
  _guiElements.push_back( _credits );  
  
  std::ostringstream strstrm;
  strstrm<<":w runtime/pop"<<_generation;
  processCommand( strstrm.str() );
}

/**
 * Free used memory
 */
FrameWindow::~FrameWindow() {
  delete _commandInput;
  delete _commandSubmit;
  delete _statusBar;
  delete _fpsCounter;
  delete _mem[0];
  delete _mem[1];
  delete _rec[0];
  delete _rec[1];
  delete _evolve;
  delete _undo;
  glutDestroyWindow( _id );
}    

/**
 * Virtual function that is defined by GlutWindow. Is called automatically.
 * Initialize OpenGL and try to enable context sharing to save memory
 */
void FrameWindow::initGL() {
  initContextSharing();
  glClearColor( .78f, .76f, .78f, 0.0f );
}

/**
 * Virtual function that is defined by GlutWindow. Is called automatically.
 * Display the scene
 * For every subwindow contained in this frame, the displayFunc and 
 * doAnimationFunc is called. Calculates the FPS and display them. Draws all
 * gui elements.
 */
void FrameWindow::displayFunc() {
  glClear(GL_COLOR_BUFFER_BIT );
  
  std::vector<CgShaderWindow*>::iterator i = _subWindows.begin();
  do {
    glutSetWindow( (*i)->getWindowId() );
    (*i)->doAnimation();
    (*i)->displayFunc();
  }while( ++i < _subWindows.end() );

  glutSetWindow( _id ); 
  
  //draw gui overlay (needs to be at the end of display func)
 	GuiElement::setupOpenGlForDrawing( _width, _height );
  for( int a=0; a<_guiElements.size(); a++ ) {
    _guiElements[a]->draw();
  }
  glColor3ub(0, 0, 0);
  std::ostringstream strstrm;
  strstrm << "FPS: " << _fps ;
  _fpsCounter->setText( strstrm.str() );
  
  if( _creditBox->isVisible() ) {
    drawCredits();
  }  
  
  GuiElement::resetOpenGl();
  
  glutSwapBuffers();
  glutPostRedisplay();
}

/**
 * Virtual function that is defined by GlutWindow. Is gets called automatically
 * everytime the renderer is not busy. Measure FPSs
 */
void FrameWindow::idleFunc() {
  if( difftime(time(NULL) , _time ) >= 1 ) {
    _fps = _fps_counter;
    _fps_counter = 0;
    _time = time(NULL);
  }
  else {
    _fps_counter++;
  }
  glutPostRedisplay();
}

/**
 * Virtual function that is defined by GlutWindow. Is called automatically.
 * Reshape the Window and recalculate the size/position of the subwindows
 */
void FrameWindow::reshapeFunc( int pWidth, int pHeight ) {
  _width = pWidth;
  pHeight = pHeight>UPPER_BAR?pHeight:UPPER_BAR+1;
  _height = pHeight;
  
  //Calculate the new border size for the subwindows 
  pHeight -= UPPER_BAR;
  int bigger = max( pWidth, pHeight ), smaller = min( pWidth, pHeight );
  //calc upper bound
  int subWinBorderSize = 
      (int)std::sqrt( (double)(pWidth*pHeight / _subWindows.size()) );
  //count down
  while( (pWidth/subWinBorderSize) * (pHeight/subWinBorderSize) < 
    _subWindows.size() ) {
    subWinBorderSize--;
  }
  
  int columns = min( (int)_subWindows.size(), bigger/subWinBorderSize ),
    rows = min( (int)_subWindows.size(), smaller/subWinBorderSize );
  if( pWidth < pHeight ) {
    int tmp = columns;
    columns = rows;
    rows = tmp;
  }
  
  int x_offset = (pWidth-(columns*subWinBorderSize))/2,
    y_offset = UPPER_BAR + (pHeight-(rows*subWinBorderSize))/2;
  int count=0;
  for( int a=0; a<rows; a++ ) {
    for( int b=0; b<columns && count<_subWindows.size(); b++, count++ ) {
      glutSetWindow( _subWindows[ count ]->getWindowId() );
      glutPositionWindow(x_offset + b*subWinBorderSize, 
        y_offset + a*subWinBorderSize);
      glutReshapeWindow( subWinBorderSize, subWinBorderSize );
    }
  }
  
  _statusBar->setPosition( x_offset, y_offset-44 );
  _fpsCounter->setPosition( _width-80, 10 );
  _creditBox->setPosition( 0, 1 );
  _creditBox->setSize( _width-2, y_offset-2 );
  const int GAP = 8;
  _commandInput->setPosition( x_offset, y_offset-22 );
  x_offset += _commandInput->getWidth()+4;
  _commandSubmit->setPosition( x_offset, y_offset-22 );
  x_offset += _commandSubmit->getWidth()+GAP;
  _mem[0]->setPosition( x_offset, y_offset-22 );  
  x_offset += _mem[0]->getWidth()+1;
  _rec[0]->setPosition( x_offset, y_offset-22 );
  x_offset += _rec[0]->getWidth()+GAP;  
  _mem[1]->setPosition( x_offset, y_offset-22 );
  x_offset += _mem[1]->getWidth()+1;  
  _rec[1]->setPosition( x_offset, y_offset-22 );
  x_offset += _rec[1]->getWidth()+GAP; 
  _evolve->setPosition( x_offset, y_offset-22 );
  x_offset += _evolve->getWidth()+GAP; 
  _undo->setPosition( x_offset, y_offset-22 );
  x_offset += _undo->getWidth()+GAP; 
  _credits->setPosition( x_offset, y_offset-22 ); 
  
  glutSetWindow( _id ); 
  glViewport(0, 0, _width, _height);
  glMatrixMode(GL_PROJECTION);
  glLoadIdentity();
  gluOrtho2D(0, _width, _height, 0);
  glMatrixMode(GL_MODELVIEW);
  glLoadIdentity();
}

/**
 * Virtual function that is defined by GlutWindow. Is called automatically.
 * Check for button clicks.
 */
void FrameWindow::mouseFunc(int button, int state, int x, int y) {
  if( !_creditBox->isVisible() ) {
    for( int a=0; a<_guiElements.size(); a++ ) {
      _guiElements[a]->registerMouseClick( button, state, x, y );
    }
  }
  else {
    _credits->isActivated( false );
    _creditBox->isVisible( false );
  }
       
  if( _commandSubmit->isActivated() ) {
    processCommand( _commandInput->getText() );
  }  
  else if( _mem[0]->isActivated() ) {
    processCommand( ":ws runtime/mem0" );
  }  
  else if( _mem[1]->isActivated() ) {
    processCommand( ":ws runtime/mem1" );
  }  
  else if( _rec[0]->isActivated() ) {
    processCommand( ":es runtime/mem0" );
  }  
  else if( _rec[1]->isActivated() ) {
    processCommand( ":es runtime/mem1" );
  }  
  else if( _evolve->isActivated() ) {
    doEvolution();
  } 
  else if( _undo->isActivated() ) {
    if( _generation > 0 ) {
      _generation--;
      std::ostringstream strstrm;
      strstrm<<":e runtime/pop"<<_generation;
      processCommand( strstrm.str() );
    }  
  }
  else if( _credits->isActivated() ) {
    _creditBox->isVisible(true);
  } 
}

/**
 * Virtual function that is defined by GlutWindow. Is called automatically.
 * Forward mouse motion to gui elements.
 */
void FrameWindow::motionFunc(int x, int y) {
  for( int a=0; a<_guiElements.size(); a++ ) {
    _guiElements[a]->registerMouseMotion( x, y );
  }  
}

/**
 * Virtual function that is defined by GlutWindow. Is called automatically.
 * Application specific keyboard behavior is handled here
 */
void FrameWindow::keyboardFunc( unsigned char pKey, int pX, int pY) {
  if( _commandInput->isActivated() ) {
    _commandInput->registerKeyStroke( pKey );
    if( _commandInput->isSubmitted() ) {
      processCommand( _commandInput->getText() );
    }  
  }
  else {
    switch ( pKey ) {
      case 27:
        delete this;
        exit ( 0 );
      break;
      case 'F':
      case 'f':
        if( !_fullScreen ) {
          oldHeight = _height;
          oldWidth = _width;
          glutFullScreen( );
          _fullScreen = true;
        }
      break;
      case 'W':
      case 'w':
        if( _fullScreen ) {
          glutReshapeWindow( oldWidth, oldHeight );
          glutPositionWindow( _initX, _initY );
          _fullScreen = false;
        }
      break;
      case 'c':
      case 'C': {
        EVOLUTION.toggleProgramCreation();
        EVOLUTION.writePrograms();
        reloadAllShaders();
      }
      break;
      case 'e':
      case 'E': {
        doEvolution();
      }
      break;
      default:
        if( pX != -10 ) {
          _subWindows[0]->keyboardFunc( pKey, -10, -10 );
        }
      break;  
    }
  }  
}

/**
 * Add a new subwindow to this frame. Check for duplicated entry. Try to
 * share the OpenGL context to save memory. Set the vertex/pixel shader.
 * @param pWindow CgShaderWindow to add
 */
void FrameWindow::addSubWindow( CgShaderWindow* pWindow ) {
  std::vector<CgShaderWindow*>::iterator i = 
    std::find( _subWindows.begin(), _subWindows.end(), *pWindow );
  
  if( i == _subWindows.end() ) {
    _subWindows.push_back( pWindow );
    glutSetWindow( _subWindows[ _subWindows.size()-1 ]->getWindowId() );
  }
  _subWindows[ _subWindows.size()-1 ]->isContextShared( 
    shareContext( _subWindows[ _subWindows.size()-1 ]->getContext() ) );
 
  _subWindows[ _subWindows.size()-1 ]->
    setShader( EVOLUTION.getVertexShader( _subWindows.size()-1 ), 
      EVOLUTION.getPixelShader( _subWindows.size()-1 ) );
  glutSetWindow( _id );
}

/**
 * Load OpenGl data like textures/display lists for every subwindow.
 * If context sharing is enabled for all subwindows,
 * this has to be done only once.
 */
void FrameWindow::loadData() {
  bool doIt = false;
  std::vector<CgShaderWindow*>::iterator i = _subWindows.begin();
    
  do {
    if( (*i)->isContextShared() ) {
      doIt = true;
    }
    else {
      glutSetWindow( (*i)->getWindowId() );
      (*i)->loadTextures();
    }
  }while( ++i < _subWindows.end() );
  glutSetWindow( _id );
  if( doIt ) {
    CgShaderWindow::loadTextures();
  }
  

}

/**
 * Take one step in evolution, if not all fitness values are 0
 * Save undo population.
 */
void FrameWindow::doEvolution() {
  std::vector<int> fitness;
  std::vector<CgShaderWindow*>::iterator i = _subWindows.begin();
  bool doEvolution = false;
  do {
    if( (*i)->getFitness() != 0 ) {
      doEvolution = true;
    }  
    fitness.push_back( (*i)->getFitness() );
  }while( ++i < _subWindows.end() );
  if( doEvolution ) {
    std::ostringstream strstrm;
    strstrm<<":w runtime/pop"<<_generation;
    processCommand( strstrm.str() );
    EVOLUTION.setFitness( fitness ); 
    EVOLUTION.evolve();
    EVOLUTION.writePrograms();
    reloadAllShaders();
    _generation++;
  }  
  else {
    setStatusText( "error: all fitness values are 0" );
  }  
}

/**
 * Reload the shaders for every subwindow.
 */
void FrameWindow::reloadAllShaders() {  
  for( int a=0; a<_subWindows.size(); a++ ) {
    glutSetWindow( _subWindows[a]->getWindowId() );
    _subWindows[ a ]->setShader( 
      EVOLUTION.getVertexShader( a ), 
      EVOLUTION.getPixelShader( a ) );
  }
  glutSetWindow( _id );
}

/**
 * Process a command enterd in the input box.
 * @param pCommand entered command
 */
void FrameWindow::processCommand( std::string pCommand ) {
  int readPos=0;
  enum { SAVEPOP, SAVESHADER, LOADPOP, LOADSHADER, NOP };
  std::string commandStrings[4] = { "w ", "ws ", "e ", "es " };
  std::ostringstream strstrm;
  int commandValues[4] = { SAVEPOP, SAVESHADER, LOADPOP, LOADSHADER };
  int currentCommand = NOP;
  try {
    if( pCommand.length() < 0 ) throw "";  
    if( pCommand[0] == ':' ) {
      readPos++;
      for( int a=0; a<4; a++ ) {
        if( pCommand.length()-readPos >= commandStrings[a].length() ) {
          std::string sub = pCommand.substr( readPos, 
            readPos+commandStrings[a].length()-1 );
          if( sub == commandStrings[a] ) {
            currentCommand = commandValues[a];
            readPos += commandStrings[a].length();
            break;
          }
        }
      }
    }
    if( currentCommand == NOP ) throw "unknown command: " + pCommand;
    std::string value = pCommand.substr( readPos, pCommand.length()-1 );
    int selectedShader = -1;
    for( int a=0; a<_subWindows.size(); a++ ) {
      if( _subWindows[a]->isSelected() ) {
        selectedShader = a;
        break;
      }
    }
    if( currentCommand == SAVESHADER || currentCommand == LOADSHADER ||
      currentCommand == SAVEPOP || currentCommand == LOADPOP ) {
      if( value.length() == 0 ) throw "filename missing, command: " + pCommand;
      if( currentCommand == SAVESHADER || currentCommand == LOADSHADER ) {
        if( selectedShader == -1 ) throw 
          "no shader selected, command: " + pCommand;
        if( currentCommand == SAVESHADER ) {
          EVOLUTION.saveIndiviual( selectedShader, value );
        }
        else {
          EVOLUTION.loadIndividual( selectedShader, value );
          glutSetWindow( _subWindows[ selectedShader ]->getWindowId() );
          _subWindows[ selectedShader ]->setShader( 
            EVOLUTION.getVertexShader( selectedShader ), 
            EVOLUTION.getPixelShader( selectedShader ) );
          glutSetWindow( _id );
        }
      }
      else {
        if( currentCommand == SAVEPOP ) {
          EVOLUTION.savePopulation( value );
        }
        else {
          EVOLUTION.loadPopulation( value );
          reloadAllShaders();
        }
      }
    }               
  }    
  catch( std::string &o ) {
    if( o.length() > 0 ) {
      LOGGER.error( "command processing", o );
      setStatusText( o );
    }  
  }         
}  

/**
 * Draws the credits box.
 */
void FrameWindow::drawCredits() {
  _creditBox->draw();
  int x_offset = 0;
  if( (_creditBox->getWidth()-80*8) > 0 ) {
    x_offset = (_creditBox->getWidth()-80*8)/2;
  } 
  int y_offset = (_creditBox->getHeight()-45)/2;
  GuiText *text1 = new GuiText( 5+x_offset, 0+y_offset, 80, 
    "Copyright (c) 2004, Markus Reinhardt            -           Developed during a" );
  GuiText *text2 = new GuiText( 5+x_offset, 12+y_offset, 80,
    "practical at \"Lehrstuhl fuer Informatik II\", University of Wuerzburg, July '04" );
  GuiText *text3 = new GuiText( 6+x_offset, 30+y_offset, 80,
    "infos: shader-evolver.bitmap-friends.de/m.reinhardt@bitmap-friends.de" );
  
  text1->setFont(GLUT_BITMAP_8_BY_13);
  text2->setFont(GLUT_BITMAP_8_BY_13);
  text1->draw();
  text2->draw();
  text3->setBorderColor( 0, 200, 200 );
  text3->draw();
  delete text1;
  delete text2;
  delete text3;
}    

