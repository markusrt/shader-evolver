/** @class GuiButton
 *  @brief Simple push button for a OpenGL
 *
 * Copyright (c) 2004, Markus Reinhardt -- GuiButton.h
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
 * @version 1.1
 * @date    june 2004
 */
#ifndef _GUIBUTTON_H
#define _GUIBUTTON_H

#include <GL/glut.h>
#include <string>

#include "GuiBox.h"

class GuiButton : public GuiBox {
   std::string _text;
 protected:
   void drawElement();
 
 public: 
  GuiButton( float pX, float pY, std::string pText );
    
  std::string getText() const;
  void leftMouseClick();
  void leftMouseRelease();
  void mouseNotOver();
};

#endif
