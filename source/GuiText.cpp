/** @class GuiText
 *  @brief OpenGL gui textbox
 *
 * Copyright (c) 2004, Markus Reinhardt -- GuiText.cpp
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
 * A GuiBox with text inside.
 *
 * @author Markus Reinhardt, m.reinhardt@bitmap-friends.de
 * @version 1.2
 * @date    june 2004
 */
#include "GuiText.h"

GuiText::GuiText( int pX, int pY, int pMaxLength, std::string pText ) :
  GuiBox( pX, pY, pMaxLength*9+4, 17, 1 ), _text(pText), _maxLength(pMaxLength) {
}

void GuiText::drawElement() {
  if( _text.length() > _maxLength ) {
    _text = _text.substr( 0, _maxLength-1 );
  }  
  glColor3ubv( _borderColor ); 
  print( _pos[0]+2, _pos[1]+_size[1]-5, _text, _font );
}  

std::string GuiText::getText() const {
  return _text;
}

void GuiText::setText( std::string pText ) {
  _text = pText;
}  
