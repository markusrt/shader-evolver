/** @class GuiSlider
 *  @brief OpenGL gui slider to set a value
 *
 * Copyright (c) 2004, Markus Reinhardt -- GuiSlider.cpp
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
 * This GuiBox provides slider functionality. The user may drag the slider 
 * to set its value
 *
 * @author Markus Reinhardt, m.reinhardt@bitmap-friends.de
 * @version 1.2
 * @date    june 2004
 */
#include <sstream>
#include <iomanip>

#include "GuiSlider.h"

GuiSlider::GuiSlider( int pX, int pY, int pWidth, int pHeight,
  int pBorderWidth, float pMin, float pMax ) :
  GuiBox( pX, pY, pWidth, pHeight, pBorderWidth ), _minValue(pMin), 
  _maxValue(pMax) {
  _value = 50;
}

void GuiSlider::drawElement() {
  float range = _maxValue - _minValue;
  if( _leftMouseDown ) {
    _value = _maxValue * ( (_lastMouseX-(float)_pos[0])/(float)_size[0]);
    if( _value > _maxValue ) {
      _value = _maxValue;
    }
    else if( _value < _minValue ) {
      _value = _minValue;
    }   
  }  
  
  glBegin( GL_QUADS );
    glColor3ub(255,0,0); 
    glVertex2f( (float)_pos[0]+_borderWidth, (float)_pos[1]+_borderWidth-1 );
    glVertex2f( (float)_pos[0]+_borderWidth, 
      (float)_pos[1]+(float)_size[1]-_borderWidth );
    glColor3f(1.0-(1.0/range*_value),(1.0/range*_value),0 );
    glVertex2f( (float)_pos[0]+_value*(((float)_size[0])/range), 
      (float)_pos[1]+(float)_size[1]-_borderWidth ); 
    glVertex2f( (float)_pos[0]+_value*(((float)_size[0])/range),
      (float)_pos[1]+_borderWidth-1 );
  glEnd();
  GuiBox::drawBorder();
  
  glColor3ubv( _borderColor ); 
  std::ostringstream strstrm;
  strstrm.fill('0');
  strstrm <<std::setw(3)<<(int)_value;
  print( _pos[0], _pos[1]-2, strstrm.str(), _font );
}    

void GuiSlider::leftMouseClick() {
}  

void GuiSlider::rightMouseClick() {
}  

float GuiSlider::getValue() const {
  return _value;
}

void GuiSlider::setValue( float pValue ) {
  _value = pValue;
}  
