/** @class GuiText
 *  @brief OpenGL gui textbox
 *
 * Copyright (c) 2004, Markus Reinhardt -- GuiText.h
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
 * @version 1.1
 * @date    june 2004
 */
#ifndef _GUITEXT_H
#define _GUITEXT_H

#include <GL/glut.h>
#include <string>

#include "GuiBox.h"

class GuiText : public GuiBox {
 protected:
   std::string _text;
   int _maxLength;
   void drawElement();
   
 public: 
  GuiText( int pX, int pY, int pMaxLength, std::string pText );
    
  void setText( std::string pText );
  std::string getText() const;
};

#endif
