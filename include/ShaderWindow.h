#ifndef _SHADER_WINDOW_H
#define _SHADER_WINDOW_H

/** @class ShaderWindow
 *  @brief Superclass for all possible ShaderWindows
 *
 * Copyright (c) 2004, Markus Reinhardt -- ShaderWindow.h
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
 * doesn't do much :)
 *
 * @author Markus Reinhardt, m.reinhardt@bitmap-friends.de
 * @version 1.2
 * @date    june 2004
 */
#include <Cg/cg.h>
#include <Cg/cgGL.h>

#include "GlutWindow.h"
#include "GuiSlider.h"


class ShaderWindow : public GlutWindow { 
 static int s_clickedWindow;
 
 protected:
  static GlutWindow* s_parentWindow;  
  bool _sharedContext;
   
public:

  ShaderWindow( char *pTitlePtr, int pWidth, int pHeight, int pX, int pX, 
    GlutWindow* pParent );
  ~ShaderWindow();
   
  virtual void displayFunc() = 0;
  virtual void doAnimation() = 0;
  virtual void initGL() = 0;
  virtual void reshapeFunc( int pWidth, int pHeight ) = 0;
  virtual void motionFunc(int x, int y) = 0;
  virtual void setShader( std::string pVs, std::string pPs ) = 0;
  virtual int getFitness() = 0;
  virtual void mouseFunc(int button, int state, int x, int y);
  virtual void keyboardFunc( unsigned char pKey, int pX, int pY) = 0;
   
  bool isContextShared() const {
    return _sharedContext;
  }
  void isContextShared( bool pIs ) {
    _sharedContext = pIs;
  } 
  bool isSelected() const;  
};

#endif
