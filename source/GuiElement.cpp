/** @class GuiElement
 *  @brief Basic OpenGL gui element
 *
 * Copyright (c) 2004, Markus Reinhardt -- GuiElement.cpp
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
 * Base class for a gui element, stores size and position and registers events.
 *
 * @author Markus Reinhardt, m.reinhardt@bitmap-friends.de
 * @version 1.2
 * @date    june 2004
 */
#include "GuiElement.h"

GuiElement::GuiElement( int pX, int pY, int pW, int pH ) :
  _leftMouseDown(false), _rightMouseDown(false), _activated(false),
  _mouseOver(false), _visible( true ), _font(GLUT_BITMAP_9_BY_15) {
  _pos[ 0 ] = pX;
  _pos[ 1 ] = pY;
  _size[ 0 ] = pW;
  _size[ 1 ] = pH;
}
    
void GuiElement::registerMouseClick( int pButton, int pState, int pX, int pY ) {
  _lastMouseX = pX;
  _lastMouseY = pY;
  if( _lastMouseX >= _pos[0] && _lastMouseX <= _pos[0]+_size[0] && 
    _lastMouseY >= _pos[1] && _lastMouseY <= _pos[1]+_size[1] ) {
    if( pButton == GLUT_LEFT_BUTTON ) {
      if( pState == GLUT_DOWN ) {
        if( !_leftMouseDown ) {
          _leftMouseDown = true;
          _activated = true;
          leftMouseClick();
        }  
      }
      else if( _leftMouseDown ) {
        _leftMouseDown = false;
        leftMouseRelease();
      }
    }
    else if( pButton == GLUT_RIGHT_BUTTON ) {
      if( pState == GLUT_DOWN ) {  
        if( !_rightMouseDown ) {    
          _rightMouseDown = true;
          rightMouseClick();
        }  
      }
      else if( _rightMouseDown ) {
        _rightMouseDown = false;
        rightMouseRelease();
      }
    }      
  }
  else {
    if( pState == GLUT_DOWN ) { 
      _activated = false;
      focusLost();
    }  
    _rightMouseDown = false;
    _leftMouseDown = false;
  }  
}

void GuiElement::registerMouseMotion( int pX, int pY ) {
  //if( _leftMouseDown || _rightMouseDown ) {
  _lastMouseX = pX;
  _lastMouseY = pY;
  if( _lastMouseX >= _pos[0] && _lastMouseX <= _pos[0]+_size[0] && 
    _lastMouseY >= _pos[1] && _lastMouseY <= _pos[1]+_size[1] ) {
    if( !_mouseOver ) {
      _mouseOver = true;
      mouseOver();
    }  
  } 
  else {
    if( _mouseOver ) {
      _mouseOver = false;
      mouseNotOver();
    }  
  }   
  //}
}    

int GuiElement::getX() {
  return _pos[0];
}  

int GuiElement::getY() {
  return _pos[1];
}  


int GuiElement::getWidth() {
  return _size[0];
}  

int GuiElement::getHeight() {
  return _size[1];
}  

void GuiElement::setPosition( int pX, int pY ) {
  _pos[ 0 ] = pX;
  _pos[ 1 ] = pY;
}
  
void GuiElement::setSize( int pW, int pH ) {
  _size[ 0 ] = pW;
  _size[ 1 ] = pH;
}  

void GuiElement::print( int pX, int pY, std::string pText, GLvoid* pFont ) {
  if( pText.length() ) {
    int pos = 0;
    glRasterPos2f( pX, pY );
    while( pos < pText.length() ) { 
      glutBitmapCharacter( pFont, pText.at( pos++ ) );
    }
  }
}

bool GuiElement::isActivated() const {
  return _activated;
}

void GuiElement::isActivated( bool pValue ) {
  _activated = pValue;
}

bool GuiElement::isVisible() const {
  return _visible;
}

void GuiElement::isVisible( bool pValue ) {
  _visible = pValue;
}    

void GuiElement::setupOpenGlForDrawing( int pWinWidth, int pWinHeight ) {
  glMatrixMode(GL_PROJECTION);
  glPushMatrix();
	glLoadIdentity();
	gluOrtho2D( 0, pWinWidth, pWinHeight, 0);
	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();
	glDisable( GL_DEPTH_TEST );
}
  
void GuiElement::resetOpenGl() {
  glEnable( GL_DEPTH_TEST );
  glMatrixMode(GL_PROJECTION);
	glPopMatrix();
	glMatrixMode(GL_MODELVIEW);
}    

void GuiElement::draw() {
  if( _visible ) {
    drawElement();
  }
}   

void GuiElement::setFont( void* pFont ) {
  _font = pFont;
}   
