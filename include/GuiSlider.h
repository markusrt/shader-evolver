/** @class GuiSlider
 *  @brief OpenGL gui slider to set a value
 *
 * Copyright (c) 2004, Markus Reinhardt -- GuiSlider.h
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
 * @version 1.1
 * @date    june 2004
 */
#ifndef _GUISLIDER_H
#define _GUISLIDER_H

#include <GL/glut.h>

#include "GuiBox.h"

class GuiSlider : public GuiBox {
  float _minValue, _maxValue, _value;
 
 protected:
   void drawElement();
 
 public:
  GuiSlider( int pX, int pY, int pWidth, int pHeight, int pBorderWidth, 
    float pMin, float pMax );
  void leftMouseClick();
  void rightMouseClick();
  float getValue() const;
  void setValue( float pValue );
};

#endif       
