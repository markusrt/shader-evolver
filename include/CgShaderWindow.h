/** @class CgShaderWindow
 *  @brief Display a Cg vertex, pixel shader
 *
 * Copyright (c) 2004, Markus Reinhardt -- CgShaderWindow.h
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
 * @version 1.2
 * @date    june 2004
 */
#ifndef _CGSHADER_WINDOW_H
#define _CGSHADER_WINDOW_H

#include <Cg/cg.h>
#include <Cg/cgGL.h>
#include <vector>

#include "ShaderWindow.h"
#include "GuiSlider.h"

enum{ INVALID, CUBE_MAP, BACKGROUND, TEX0, TEX1, TEX2 };
static const GLfloat CLIP_NEAR = 0.1f, CLIP_FAR = 100.0f, FOV_ANGLE = 90.0f;

class CgShaderWindow : public ShaderWindow {
  
  // pointer to the vertex and pixel program
  CGprogram _vertexProgram, _pixelProgram;
  // pointers to the variables used in cg programs
  CGparameter _modelView,_modelViewProj, _modelViewInverse, _animator,
    _tex0, _tex1, _envMap0, _envMap1;
  float _anim, _animDelta; // animation variables 
  GuiSlider *_fitnessSlider; // slider gui element to set the fitness value
  GuiBox *_border; // border for the window
  // vector containing pointers to all gui elements for mouse listening
  std::vector<GuiElement*> _guiElements;
  bool _sharedContext, // indicates if the OpenGL context is shared
    // should the window border be drawn (selected) 
    _drawBorder;
  
  //STATICS
  // different objects to display
  enum glutObjects { CUBE, SPHERE, TORUS, USER };
  static glutObjects s_renderedObject;
  static CGcontext s_context; // pointer to the Cg context
  static CGprofile s_vertexProfile, s_pixelProfile; // current Cg profile
  // the display list for the bunny (generated in bunny2.cpp)
  static GLuint s_bunnydl;
  // glu quadric object used for sphere rendering
  static GLUquadricObj *s_sphereCone;
  // x and y rotation angle of the displayed object
  static float s_xAngle, s_yAngle;
  static int s_lastMouseX, s_lastMouseY; // last mouse positions
  // render sky on/off,    shader on/off,   initalized statics yes/no
  static bool s_renderSky, s_shaderEnabled, s_staticDataInitialized;
  
public:

  CgShaderWindow( char *pTitlePtr, int pWidth, int pHeight, int pX, int pX, 
    GlutWindow* pParent );
   
  void displayFunc();
  void doAnimation();
  void initGL();
  void reshapeFunc( int pWidth, int pHeight );
  void keyboardFunc( unsigned char pKey, int pX, int pY);
  void mouseFunc(int button, int state, int x, int y);
  void motionFunc(int x, int y);
  void setShader( std::string pVs, std::string pPs );
  
  int getFitness();

  static void loadTextures();
  
private:
  bool checkCgError();
  void drawGuiElements();
  static void toggleShader();
  static void toggleObject();
  static void toggleSky();
  static void initStaticData();
  void drawTesselatedQuad( float pX, float pY, float pZ,
    float pWidth, float pHeight, int pNTessels, float pNormalZ );
   
};

#endif
