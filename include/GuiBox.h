/** @class GuiBox
 *  @brief Simple OpenGL gui box
 *
 * Copyright (c) 2004, Markus Reinhardt -- GuiBox.h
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
 * A simple box with background and border color.
 *
 * @author Markus Reinhardt, m.reinhardt@bitmap-friends.de
 * @version 1.1
 * @date    june 2004
 */ 
#ifndef _GUIBOX_H
#define _GUIBOX_H

#include <GL/glut.h>

#include "GuiElement.h"

class GuiBox : public GuiElement {
 protected: 
  int _borderWidth;
  GLubyte _borderColor[3], _backColor[3], _highColor[3];
  bool _highlighted;
  
  void setHighColor( GLubyte pR, GLubyte pG, GLubyte pB );
  void setHighlighted( bool pValue );
  virtual void drawElement();
  
 public: 
  GuiBox( int pX, int pY, int pWidth, int pHeight, int pBorderWidth );
  void setBorderColor( GLubyte pR, GLubyte pG, GLubyte pB );
  void setBackColor( GLubyte pR, GLubyte pG, GLubyte pB );
  virtual void drawBorder();
  virtual void leftMouseClick() {};
  virtual void rightMouseClick() {};
};

#endif
