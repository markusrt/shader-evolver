/** @class CgShaderWindow
 *  @brief Display a Cg vertex, pixel shader
 *
 * Copyright (c) 2004, Markus Reinhardt -- CgShaderWindow.cpp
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
 * This class provides the ability to display a vertex and/or pixel shader
 * that is applied on an object. All Cg specific initialization happens here.
 * The superclass ShaderWindow provides basic OpenGL window abilities.
 *
 * @author Markus Reinhardt, m.reinhardt@bitmap-friends.de
 * @version 1.3
 * @date    june 2004
 */
#include "TextureManager.h"
#include "CgShaderWindow.h"
#include "FrameWindow.h"
#include "Ltga.h"
#include "Logger.h"

#include "bunny2.cpp"

////////////////////////////////////////////////////////////////////////////////
//STATIC VARIABLES AND FUNCTIONS
////////////////////////////////////////////////////////////////////////////////

//the Cg stuff
CGcontext CgShaderWindow::s_context;
CGprofile CgShaderWindow::s_vertexProfile, CgShaderWindow::s_pixelProfile;
CgShaderWindow::glutObjects CgShaderWindow::s_renderedObject = SPHERE;

//the displayed objects
GLUquadricObj *CgShaderWindow::s_sphereCone;
GLuint CgShaderWindow::s_bunnydl;

float CgShaderWindow::s_xAngle = 180.0f, CgShaderWindow::s_yAngle = 0.0f;
int CgShaderWindow::s_lastMouseX = 0, CgShaderWindow::s_lastMouseY = 0;

bool CgShaderWindow::s_renderSky = true, CgShaderWindow::s_shaderEnabled = true,
  CgShaderWindow::s_staticDataInitialized=false;
  
static const std::string 
  INIT_VP = "initializing cg vertex profile",
  INIT_PP = "initializing cg pixel profile",
  ERROR_VP_NOT_SUPPORTED = "Your grafic hardware does not support any Cg \
vertex profile, feature will be disabled!",
  ERROR_PP_NOT_SUPPORTED = "Your grafic hardware does not support any Cg \
pixel profile, feature will be disabled!",
  PROGRAM_BEGIN = "(PROGRAM BEGIN)\n",
  PROGRAM_END = "(PROGRAM END)",
  LAST_CG_LISTING = "last cg listing";

/**
 * Switch shader usage on/off.
 */
void CgShaderWindow::toggleShader() {
  s_shaderEnabled = !s_shaderEnabled;
}

/**
 * Switch sky on/off.
 */
void CgShaderWindow::toggleSky() {
  s_renderSky = !s_renderSky;
}

/**
 * Switch through displayed objects.
 */
void CgShaderWindow::toggleObject() {
  if( s_renderedObject == CUBE ) {
    s_renderedObject = SPHERE;
  }
  else if( s_renderedObject == SPHERE ) {
    s_renderedObject = TORUS;
  }
  else if( s_renderedObject == TORUS ) {
    s_renderedObject = CUBE;
  } 
}

/**
 * Load the needed textures and generate the bunny display list.
 */
void CgShaderWindow::loadTextures() {
  TEXMANAGER.loadCubeMap( "../gfx/sky_%s.tga", CUBE_MAP );
  TEXMANAGER.loadTexture( "../gfx/sky_back.tga", BACKGROUND );
  TEXMANAGER.loadTexture( "../gfx/texture0.tga", TEX0 );
  TEXMANAGER.loadTexture( "../gfx/texture1.tga", TEX1 );
  
  s_bunnydl = Gen3DObjectList();
}

/**
 * Static data needs to be initialized only once.
 */
void CgShaderWindow::initStaticData() {
  //create the Cg context
  s_context = cgCreateContext();
  
  //determine the best vertex profile
  s_vertexProfile = cgGLGetLatestProfile( CG_GL_VERTEX );
  cgGLSetOptimalOptions( s_vertexProfile );
  if( s_vertexProfile == CG_PROFILE_UNKNOWN ) {
    LOGGER.error( INIT_VP, ERROR_VP_NOT_SUPPORTED );
  }
  
  //determine the best pixel profile
  s_pixelProfile = cgGLGetLatestProfile( CG_GL_FRAGMENT );
  cgGLSetOptimalOptions( s_pixelProfile );
  if( s_pixelProfile == CG_PROFILE_UNKNOWN ) {
    LOGGER.error( INIT_PP, ERROR_PP_NOT_SUPPORTED );
  }

  //generate the quadric objects with texture coordinates
  s_sphereCone=gluNewQuadric();	
  gluQuadricNormals( s_sphereCone, GLU_SMOOTH );
  gluQuadricTexture( s_sphereCone, true);
}  
////////////////////////////////////////////////////////////////////////////////
//STATIC VARIABLES AND FUNCTIONS END
////////////////////////////////////////////////////////////////////////////////
 
/**
 * Initializes the static data (once) and generates the gui stuff
 * @param pTitlePtr Window title string
 * @param pWidth Window width
 * @param pHeight Window height
 * @param pX X-position
 * @param pY Y-position
 * @param pParent Parent window
 */
CgShaderWindow::CgShaderWindow( char *pTitlePtr, int pWidth, int pHeight, 
  int pX, int pY, GlutWindow* pParent ) :
  ShaderWindow( pTitlePtr, pWidth, pHeight, pX, pY, pParent ),
  _anim(0.0f), _drawBorder( true ), _animDelta(0.01) {
  if( !s_staticDataInitialized ) {
    initStaticData();
    s_staticDataInitialized = true;
  }   
  glutInitDisplayMode( GLUT_RGBA | GLUT_DOUBLE );
  glutInitWindowSize( _width, _height );
  glutInitWindowPosition( _initX, _initY );
  
  _fitnessSlider = new GuiSlider( 0, 0, 0, 0, 1, 0, 100 );
  _guiElements.push_back( _fitnessSlider );
  
  _border = new GuiBox( 1, 1, 0, 0, 2 );
} 

/**
 * Checks if Cg error occured.
 */
bool CgShaderWindow::checkCgError() {
  CGerror err = cgGetError();
  if( err != CG_NO_ERROR ) {
    LOGGER.info( "checkCgError", cgGetErrorString(err) );
    if( err == CG_COMPILER_ERROR ) {
      LOGGER.error( LAST_CG_LISTING, cgGetLastListing(s_context) );
      #ifdef WIN32
        //system("PAUSE");
      #endif
    }
    return true; 
  }
  else return false;
}

/**
 * Load vertex and/or pixel shader file which should be displayed in this
 * window.
 * @param pVs vertex shader filename
 * @param pPs pixel shader filename
 */
void CgShaderWindow::setShader( std::string pVs, std::string pPs ) {
  s_shaderEnabled = true;
  //reset the fitness slider
  _fitnessSlider->setValue( 0.0f );
  
  //is program specified and vertex profile valid
  if( pVs.length() && s_vertexProfile != CG_PROFILE_UNKNOWN ) {
    //destroy the old program
    if( cgIsProgram( _vertexProgram ) ) cgDestroyProgram( _vertexProgram );
    //create a new one from file
    _vertexProgram = cgCreateProgramFromFile( s_context, CG_SOURCE,
      pVs.c_str(), s_vertexProfile, NULL, NULL );
    checkCgError();
    
    LOGGER.info( LAST_CG_LISTING, cgGetLastListing(s_context) +
      PROGRAM_BEGIN + cgGetProgramString( _vertexProgram, 
      CG_COMPILED_PROGRAM ) + PROGRAM_END );
    
    //is program valid?    
    if( _vertexProgram != NULL ) {
      //try to load it
      cgGLLoadProgram( _vertexProgram );
      if( checkCgError() ) {
        //on error: destroy it
        cgDestroyProgram( _vertexProgram );
        _vertexProgram = 0;
      }
      else {
        //on success: set the parameter pointers to their corresponding
        //            program values
        _modelView = cgGetNamedParameter( _vertexProgram, "modelView" );
        _modelViewProj = cgGetNamedParameter( _vertexProgram, "modelViewProj" );
        _modelViewInverse = 
          cgGetNamedParameter( _vertexProgram, "modelViewInverse" );
        _animator = cgGetNamedParameter( _vertexProgram, "animator" );
      }
    }
  }
  else {
    // :((
    _vertexProgram = 0;
  }
  
  //is program specified and pixel profile valid
  if( pPs.length() && s_pixelProfile != CG_PROFILE_UNKNOWN ) {
    //destroy the old program
    if( cgIsProgram( _pixelProgram ) ) cgDestroyProgram( _pixelProgram );
    //create a new one from file
    _pixelProgram = cgCreateProgramFromFile( s_context, CG_SOURCE, 
      pPs.c_str(), s_pixelProfile, NULL, NULL );
    checkCgError();
    
    LOGGER.info( LAST_CG_LISTING, cgGetLastListing(s_context) +
      PROGRAM_BEGIN + cgGetProgramString( _pixelProgram, 
      CG_COMPILED_PROGRAM ) + PROGRAM_END );
    
    //is program valid?    
    if( _pixelProgram != NULL ) {
      //try to load it
      cgGLLoadProgram(_pixelProgram);
      if( checkCgError() ) {
        //on error: destroy it
        cgDestroyProgram( _pixelProgram );
        _pixelProgram = 0;
      }
      else {
        //on success: set the parameter pointers to their corresponding
        //            program values
        _tex0 = cgGetNamedParameter( _pixelProgram, "tex0" );
        if( _tex0 != NULL ) {
          cgGLSetTextureParameter( _tex0, TEX0 );
        }  
        _tex1 = cgGetNamedParameter( _pixelProgram, "tex1" );
        if( _tex1 != NULL ) {
          cgGLSetTextureParameter( _tex1, TEX1 );
        }  
        _envMap0 = cgGetNamedParameter( _pixelProgram, "environmentMaps[0]" );
        _envMap1 = cgGetNamedParameter( _pixelProgram, "environmentMaps[1]" );
        if( _envMap0 != NULL && _envMap1 != NULL ) {
          cgGLSetTextureParameter( _envMap0, CUBE_MAP );
          cgGLSetTextureParameter( _envMap1, CUBE_MAP );
        }
      }  
    }
  }
  else {
    // :((
    _pixelProgram = 0;
  }
}

/**
 * Virtual function that is defined by GlutWindow. Is called automatically.
 * Initialize OpenGL
 */
void CgShaderWindow::initGL() {
  initContextSharing();
  glClearColor( 0.0f, 0.0f, 0.0f, 0.0f );
  glClearDepth( 1.0f );
  
  glEnable( GL_DEPTH_TEST );
  glEnable( GL_CULL_FACE );
  glShadeModel( GL_SMOOTH );
  glHint( GL_PERSPECTIVE_CORRECTION_HINT, GL_NICEST );
}


/**
 * Virtual function that is defined by GlutWindow. Is called automatically.
 * Display the scene
 */
void CgShaderWindow::displayFunc() {
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
  glLoadIdentity();
  glColor3ub( 255, 255, 255 );
  
  //render the skybox without depth testing
  if( s_renderSky ) {
    glDisable( GL_DEPTH_TEST );
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, BACKGROUND );     
    glBegin (GL_QUADS);
      glTexCoord2i( 1, 1 );	
      glVertex3i (-1, -1, -1);
      glTexCoord2i( 0, 1 );	
      glVertex3i (1, -1, -1);
      glTexCoord2i( 0, 0 );	
      glVertex3i (1, 1, -1);
      glTexCoord2i( 1, 0 );		
      glVertex3i (-1, 1, -1);
    glEnd ();
    glEnable( GL_DEPTH_TEST );
    glDisable(GL_TEXTURE_2D);
  }
  glTranslatef( 0.0f, 0.0f, -1.0f );
  glRotatef( s_xAngle, 1.0, 0.0, 0.0 );
  glRotatef( s_yAngle, 0.0, 1.0, 0.0 );
  
  //enable shader stuff
  if( s_shaderEnabled ) {
    if( _vertexProgram != NULL ) {
      //set the vertex shader parameter values 
      if( _modelViewProj != NULL ) {
        //model->view projection matrix
        cgGLSetStateMatrixParameter( _modelViewProj, 
          CG_GL_MODELVIEW_PROJECTION_MATRIX, CG_GL_MATRIX_IDENTITY );
      }
      if( _modelViewInverse != NULL ) {
        //model->view projection matrix inverse
        cgGLSetStateMatrixParameter( _modelViewInverse, 
          CG_GL_MODELVIEW_MATRIX, CG_GL_MATRIX_INVERSE_TRANSPOSE );
      }    
      if( _modelView != NULL ) {
        //model->view matrix
        cgGLSetStateMatrixParameter( _modelView,
          CG_GL_MODELVIEW_MATRIX, CG_GL_MATRIX_IDENTITY );
      }
      if( _animator != NULL ) {
        //animator variable for some movement
        cgGLSetParameter1f( _animator, _anim );
      }
      //enable the vertex profile and bind the program
      cgGLEnableProfile( s_vertexProfile );
      checkCgError();
      cgGLBindProgram( _vertexProgram );
      
      //pixel program is only used with vertex program 
      if( _pixelProgram != NULL ) { 
        if( _tex0 != NULL ) {
          //set texture 1
          cgGLEnableTextureParameter( _tex0 ); 
        }  
        if( _tex1 != NULL ) {
          //set texture 2
          cgGLEnableTextureParameter( _tex1 );
        }  
        if( _envMap0 != NULL && _envMap1 != NULL ) {
          //set sky cubemap twice
          cgGLEnableTextureParameter( _envMap0 );
          cgGLEnableTextureParameter( _envMap1 );
        } 
        //enable the pixel profile and bind the program
        cgGLEnableProfile( s_pixelProfile );
        checkCgError();
        cgGLBindProgram( _pixelProgram );
      }  
    }
  }
  else {
    //no shaders, no fun, just plain light ;-)
    glEnable( GL_LIGHT0 );
    glEnable( GL_LIGHTING );
  }
  
  //display on of the objects
  if( s_renderedObject == CUBE ) {
    glDisable( GL_CULL_FACE );
    //front face
    drawTesselatedQuad( -0.5f, 0.5f, 0.0f, 1.0f, 1.0f, 20, -1.0f );
    //back face
    drawTesselatedQuad( -0.5f, 0.5f, 0.001f, 1.0f, 1.0f, 20, 1.0f );
    glEnable( GL_CULL_FACE );
  }
  else if( s_renderedObject == SPHERE ) {
    gluSphere( s_sphereCone, 0.5f, 32,32 );
  }
  else if( s_renderedObject == TORUS ) {
    glCallList(s_bunnydl);
  }
  
  //shutdown the shaders 
  if( s_shaderEnabled ) {
    if( _vertexProgram != NULL ) cgGLDisableProfile( s_vertexProfile );
    if( _pixelProgram != NULL ) {
      cgGLDisableProfile( s_pixelProfile );
      if( _tex0 != NULL ) {
        cgGLDisableTextureParameter( _tex0 ); 
      }  
      if( _tex1 != NULL ) {
        cgGLDisableTextureParameter( _tex1 );
      }
      if( _envMap0 != NULL && _envMap1 != NULL ) {
        cgGLDisableTextureParameter( _envMap0 );
        cgGLDisableTextureParameter( _envMap1 );
      } 
    }  
  }
  else {
    glDisable( GL_LIGHT0 );
    glDisable( GL_LIGHTING );
  }
  
  //draw gui overlay (needs to be at the end of display func)
  GuiElement::setupOpenGlForDrawing( _width, _height );
  for( int a=0; a<_guiElements.size(); a++ ) {
    _guiElements[a]->draw();
  }
  if( _drawBorder ) {
    if( isSelected() ) {
      _border->setBorderColor( 255, 0, 0 );
    }  
    _border->drawBorder();
    if( isSelected() ) {
      _border->setBorderColor( 255, 255, 255 );
    }  
  }  
  GuiElement::resetOpenGl();

  glutSwapBuffers();
}

/**
 * Virtual function that is defined by ShaderWindow. Is called by FrameWindow.
 * Time to change the animators
 */
void CgShaderWindow::doAnimation() {
  _anim += _animDelta;
  if( _anim > 360.0f  ) {
    _anim = 0.0f;
  }
}

/**
 * Virtual function that is defined by GlutWindow. Is called automatically.
 * Reshape the Window and reposition the fitness slider
 */
void CgShaderWindow::reshapeFunc( int pWidth, int pHeight ) {
  _width = pWidth;
  _height = pHeight;
  glViewport( 0, 0, _width, _height );
  glMatrixMode( GL_PROJECTION );
  glLoadIdentity();
  if ( _height==0 ) {
    gluPerspective( FOV_ANGLE, (GLfloat)_width, CLIP_NEAR, CLIP_FAR );
  }  
  else {
    gluPerspective( FOV_ANGLE, (GLfloat)_width/(GLfloat)_height,
      CLIP_NEAR, CLIP_FAR);
  }
  glMatrixMode( GL_MODELVIEW );
  glLoadIdentity();
  
  _fitnessSlider->setPosition( (_width-_width/1.5)/2, _height-(_height/10) );
  _fitnessSlider->setSize( _width/1.5, _height/15 );
  
  _border->setSize( _width-2, _height-2 );
}

/**
 * Virtual function that is defined by GlutWindow. Is called automatically.
 * Window specific keyboard behavior is handled here
 */
void CgShaderWindow::keyboardFunc( unsigned char pKey, int pX, int pY) {
  //check if the command input box of the parent window is active
  if( ((FrameWindow*)s_parentWindow)->isInputActive() ) {
    //if so, forward the keys (-10 to avoid loops)
    s_parentWindow->keyboardFunc( pKey, -10, -10 );
  }
  //else handle the keys
  else {
    switch ( pKey ) {
      case 'b':
      case 'B':
        toggleSky();
      break;
      case 'o':
      case 'O':
        toggleObject();
      break;
      case 's':
      case 'S': 
       toggleShader();
      break;
      default:
        //forward every other key to parent window despite the
        //ones that origin from there (pX == -10)
        if( pX != -10 ) {
          glutSetWindow( s_parentWindow->getWindowId() );
          s_parentWindow->keyboardFunc( pKey, -10, -10 );
        }  
      break;
    }
  }  
}

/**
 * Virtual function that is defined by GlutWindow. Is called automatically.
 * Handle mouse click events
 */
void CgShaderWindow::mouseFunc(int button, int state, int x, int y) {
  //tell all gui elements what the mouse does
  for( int a=0; a<_guiElements.size(); a++ ) {
    _guiElements[a]->registerMouseClick( button, state, x, y );
  }
  ShaderWindow::mouseFunc( button, state, -10, -10 );
}

/**
 * Virtual function that is defined by GlutWindow. Is called automatically.
 * Handle mouse motion events
 */
void CgShaderWindow::motionFunc(int x, int y) {
  //tell all gui elements what the mouse does
  for( int a=0; a<_guiElements.size(); a++ ) {
    _guiElements[a]->registerMouseMotion( x, y );
  }
  
  //move the object
  if( !_fitnessSlider->isActivated() ) {
    if( s_lastMouseX > x ) {
      s_yAngle -= 8.0f;
    }
    else if ( s_lastMouseX < x ) { 
       s_yAngle += 8.0f;
    } 
    if( s_lastMouseY > y ) {
      s_xAngle -= 8.0f;
    }
    else if ( s_lastMouseY < y ) { 
       s_xAngle += 8.0f;
    } 
    s_lastMouseX = x;
    s_lastMouseY = y;
  }  
}

/**
 * Access the fitness value slider
 * @return this shaders fitness value
 */
int CgShaderWindow::getFitness() {
  return (int)_fitnessSlider->getValue();
}

/**
 * Simply draw a tesselated quad without any possible optimizations
 * @param pX X-position
 * @param pY Y-position
 * @param pZ Z-position
 * @param pWidth width
 * @param pHeight height
 * @param pNTessels number of tesselation steps
 * @param pNormalZ z-direction of normal vector
 */
void CgShaderWindow::drawTesselatedQuad( float pX, float pY, float pZ,
  float pWidth, float pHeight, int pNTessels, float pNormalZ ) {
  float wStep = pWidth/pNTessels;
  float hStep = pHeight/pNTessels;

  float actY, actX;
  
  actY = pY; 
  for( int row=0; row<pNTessels-1; row++ ) { 
    actX = pX;
    glBegin( GL_TRIANGLE_STRIP ); 
    for( int col=0; col<pNTessels; col++ ) {
       glNormal3f( 0.0f, 0.0f, pNormalZ );
       glTexCoord2f( 0.0f+col*wStep, 1.0-row*hStep );
       glVertex3f( actX, actY, pZ );
       glNormal3f( 0.0f, 0.0f, pNormalZ );
       glTexCoord2f( 0.0f+col*wStep, 1.0-(row+1)*hStep );
       glVertex3f( actX, actY-hStep, pZ );
       actX += wStep;
       
    }  
    glEnd();
    actY -= hStep; 
  }
}    

