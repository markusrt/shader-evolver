/** @class GuiElement
 *  @brief Basic OpenGL gui element
 *
 * Copyright (c) 2004, Markus Reinhardt -- GuiElement.h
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
 * Base class for a gui element, stores size and position and registers events
 *
 * @author Markus Reinhardt, m.reinhardt@bitmap-friends.de
 * @version 1.2
 * @date    june 2004
 */
#ifndef _GUIELEMENT_H
#define _GUIELEMENT_H

#include <GL/glut.h>
#include <string>

class GuiElement {
 protected: 
  int _pos[2], _size[2];
  int  _lastMouseX, _lastMouseY;
  void* _font;
  bool _leftMouseDown, _rightMouseDown, _activated, _mouseOver, _visible;
  
  void print( int pX, int pY, std::string pText, GLvoid* pFont );
  virtual void drawElement() = 0;
  
 public:
  GuiElement( int pX, int pY, int pW, int pH );
  void registerMouseClick( int pButton, int pState, int pX, int pY );
  void registerMouseMotion( int pX, int pY );
  
  int getX();
  int getY();
  int getWidth();
  int getHeight();
  void setPosition( int pX, int pY );
  void setSize( int pW, int pH );
  bool isActivated() const;
  void isActivated( bool pValue ); 
  bool isVisible() const;
  void isVisible( bool pValue ); 
  void draw();
  void setFont( void* pFont );
  
  virtual void leftMouseClick() {}
  virtual void rightMouseClick() {}
  virtual void leftMouseRelease() {}
  virtual void rightMouseRelease() {}
  virtual void mouseOver() {}
  virtual void mouseNotOver() {}
  virtual void focusLost() {}
  virtual void registerKeyStroke( unsigned char pKey ) {}
  
  static void setupOpenGlForDrawing( int pWinWidth, int pWinHeight );
  static void resetOpenGl();
};

#endif  
