/** @class GuiBox
 *  @brief Simple OpenGL gui box
 *
 * Copyright (c) 2004, Markus Reinhardt -- GuiBox.cpp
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
 * @version 1.2
 * @date    june 2004
 */ 
#include "GuiBox.h"

GuiBox::GuiBox( int pX, int pY, int pWidth, int pHeight, int pBorderWidth ) :
  GuiElement( pX, pY, pWidth, pHeight ), _borderWidth(pBorderWidth) {
  setBorderColor( 255, 255, 255 );
  setBackColor( 100, 100, 100 );
  setHighColor( 100, 100, 100 );
}

void GuiBox::setBorderColor( GLubyte pR, GLubyte pG, GLubyte pB ) {
  _borderColor[0] = pR;
  _borderColor[1] = pG;
  _borderColor[2] = pB;
}

void GuiBox::setBackColor( GLubyte pR, GLubyte pG, GLubyte pB ) {
  _backColor[0] = pR;
  _backColor[1] = pG;
  _backColor[2] = pB;
}

void GuiBox::setHighColor( GLubyte pR, GLubyte pG, GLubyte pB ) {
  _highColor[0] = pR;
  _highColor[1] = pG;
  _highColor[2] = pB;
}

void GuiBox::setHighlighted( bool pValue ) {
  _highlighted = pValue;
}  
    
void GuiBox::drawElement() {
  glBegin( GL_QUADS );
    if( _highlighted ) {
      glColor3ubv( _highColor ); 
    }
    else {
      glColor3ubv( _backColor ); 
    }    
    glVertex2i( _pos[0], _pos[1] );
    glVertex2i( _pos[0], _pos[1]+_size[1] );
    glVertex2i( _pos[0]+_size[0], _pos[1]+_size[1] ); 
    glVertex2i( _pos[0]+_size[0], _pos[1] );
  glEnd();
  glLineWidth( _borderWidth );
  glBegin( GL_LINE_LOOP );
    glColor3ubv( _borderColor ); 
    glVertex2i( _pos[0], _pos[1]+_size[1] );
    glVertex2i( _pos[0], _pos[1] );
    glVertex2i( _pos[0]+_size[0], _pos[1] );
    glVertex2i( _pos[0]+_size[0], _pos[1]+_size[1] ); 
  glEnd();
  glPointSize( _borderWidth );
    glBegin( GL_POINTS );
    glColor3ubv( _borderColor ); 
    glVertex2i( _pos[0], _pos[1]+_size[1] );
    glVertex2i( _pos[0], _pos[1] );
    glVertex2i( _pos[0]+_size[0], _pos[1] );
    glVertex2i( _pos[0]+_size[0], _pos[1]+_size[1] );
  glEnd();  
}

void GuiBox::drawBorder() {
  glLineWidth( _borderWidth );
  glBegin( GL_LINE_LOOP );
    glColor3ubv( _borderColor ); 
    glVertex2f( _pos[0], _pos[1]+_size[1] );
    glVertex2f( _pos[0], _pos[1] );
    glVertex2f( _pos[0]+_size[0], _pos[1] );
    glVertex2f( _pos[0]+_size[0], _pos[1]+_size[1] ); 
  glEnd();
  glPointSize( _borderWidth );
    glBegin( GL_POINTS );
    glColor3ubv( _borderColor ); 
    glVertex2f( _pos[0], _pos[1]+_size[1] );
    glVertex2f( _pos[0], _pos[1] );
    glVertex2f( _pos[0]+_size[0], _pos[1] );
    glVertex2f( _pos[0]+_size[0], _pos[1]+_size[1] );
  glEnd();  
}
