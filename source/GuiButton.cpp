/** @class GuiButton
 *  @brief Simple push button for a OpenGL
 *
 * Copyright (c) 2004, Markus Reinhardt -- GuiButton.cpp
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
 * This button class is derived from GuiBox. Additional it has a text value and
 * implements mouse event functions.
 *
 * @author Markus Reinhardt, m.reinhardt@bitmap-friends.de
 * @version 1.2
 * @date    june 2004
 */
#include <algorithm>
#include <cctype>

#include "GuiButton.h"

GuiButton::GuiButton( float pX, float pY, std::string pText ) :
  GuiBox( pX, pY, pText.length()*9+8, 17, 1 ), _text(pText) {
  transform( _text.begin(), _text.end(), _text.begin(), toupper );
  setHighColor( 0, 0, 128 );
}

void GuiButton::drawElement() {
  GuiBox::drawElement();
  print( _pos[0]+4, _pos[1]+_size[1]-4, _text, _font );
}  

std::string GuiButton::getText() const {
  return _text;
}

void GuiButton::leftMouseClick() {
  _highlighted = true;
  _activated = false;
}
  
void GuiButton::leftMouseRelease() {
  _highlighted = false;
  _activated = true;
}  

void GuiButton::mouseNotOver() {
  if( _leftMouseDown ) {
    _highlighted = false;
  }  
}      
