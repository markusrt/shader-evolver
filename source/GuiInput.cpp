/** @class GuiInput
 *  @brief OpenGL gui input textfield
 *
 * Copyright (c) 2004, Markus Reinhardt -- GuiInput.cpp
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
 * A GuiText field which can be modified
 *
 * @author Markus Reinhardt, m.reinhardt@bitmap-friends.de
 * @version 1.2
 * @date    june 2004
 */
#include "GuiInput.h"

GuiInput::GuiInput( float pX, float pY, int pMaxLength, std::string pText ) :
  GuiText( pX, pY, pMaxLength, pText ), _submitted(false), 
  _cursor( _pos[0]+_text.length()*9+2, _pos[1]+2, 0, _size[1]-4, 1 ) {
  _cursor.setBorderColor( 0, 0, 0 );
  _cursor.setBackColor( 0, 0, 0 );
  setBorderColor( 0, 0, 0 );
  setBackColor( 200, 200, 200 );
  setHighColor( 255, 255, 255 );
}

void GuiInput::registerKeyStroke( unsigned char pKey ) {
  if( _activated ) {
    if( pKey == 8 ) {
      if( _text.size() > 0 ) {
        _text.erase( _text.size()-1 );
      }  
    }  
    else if( pKey == 27 || pKey == 13 ) {
      _activated = false;
      _highlighted = false;
      if( pKey == 13 ) {
        _submitted = true;
      }    
    }  
    else {
      if( _text.length() < _maxLength ) {
        _text += (char)pKey;
      }  
    }  
  }
}

void GuiInput::leftMouseClick() {
  _submitted = false;
  _highlighted = true;
}    

void GuiInput::focusLost() {
  _highlighted = false;
} 
 
void GuiInput::drawElement() {
  _cursor.setPosition( _pos[0]+_text.length()*9+2, _pos[1]+2 );
  GuiBox::drawElement();
  GuiText::drawElement();
  if( _activated ) {
    _cursor.draw();
  }  
}  

bool GuiInput::isSubmitted() const {
  return _submitted;
}    
