/** @class ShaderWindow
 *  @brief Superclass for all possible ShaderWindows
 *
 * Copyright (c) 2004, Markus Reinhardt -- ShaderWindow.cpp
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
 * doesn't do much :)
 *
 * @author Markus Reinhardt, m.reinhardt@bitmap-friends.de
 * @version 1.1
 * @date    june 2004
 */
#include "TextureManager.h"
#include "ShaderWindow.h"
#include "FrameWindow.h"
#include "Ltga.h"
#include "Logger.h"

//STATIC VARIABLES AND FUNCTIONS
int ShaderWindow::s_clickedWindow = -1;
GlutWindow* ShaderWindow::s_parentWindow = NULL;  
//STATIC VARIABLES AND FUNCTIONS END
 
ShaderWindow::ShaderWindow( char *pTitlePtr, int pWidth, int pHeight, 
  int pX, int pY, GlutWindow* pParent ) :
  GlutWindow( pTitlePtr, pWidth, pHeight, pX, pY ) {
  s_parentWindow = pParent;
}

ShaderWindow::~ShaderWindow() {
  glutDestroyWindow( _id );
}    

void ShaderWindow::mouseFunc(int button, int state, int x, int y) {
  s_clickedWindow = _id;
  glutSetWindow( s_parentWindow->getWindowId() );
  s_parentWindow->mouseFunc( button, state, x, y ); 
}

bool ShaderWindow::isSelected() const {
  return s_clickedWindow == _id;
}  
  
