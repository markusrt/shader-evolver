/** @class FrameWindow
 *  @brief Display the main application
 *
 * Copyright (c) 2004, Markus Reinhardt -- FrameWindow.h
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
 * This window hosts all ShaderWindows and coordinates the calling
 * of some callback functions
 *
 * @author Markus Reinhardt, m.reinhardt@bitmap-friends.de
 * @version 1.1
 * @date    june 2004
 */
#ifndef _FRAME_WINDOW_H
#define _FRAME_WINDOW_H

#include <vector>
#include <ctime>

#include "GlutWindow.h"
#include "CgShaderWindow.h"
#include "GuiInput.h"
#include "GuiButton.h"
#include "GuiText.h"
#include "Logger.h"

const int UPPER_BAR = 50;

class FrameWindow : public GlutWindow {
  time_t _time; // stores time for fps counting
  std::vector<CgShaderWindow*> _subWindows; // the subwindows contained in this frame
  // width/height before fullscreen, fps counter, recent fps, generation of evolution  
  int oldWidth, oldHeight,          _fps_counter, _fps,       _generation;
  GuiInput *_commandInput; // command input box
  GuiButton *_commandSubmit, *_evolve, *_undo, *_credits; // the buttons
  std::vector<GuiButton*> _mem; // the memory and
  std::vector<GuiButton*> _rec; // recall buttons
  GuiText *_statusBar, *_fpsCounter; // text fields
  GuiBox *_creditBox;
  // vector containing pointers to all gui elements for mouse listening
  std::vector<GuiElement*> _guiElements; 
  bool _fullScreen; // fullscreen enabled?

public:
  FrameWindow( std::string pTitle, int pWidth, int pHeight, int pX, int pY );
  ~FrameWindow();
   
  void displayFunc();
  void initGL();
  void reshapeFunc( int pWidth, int pHeight );
  void mouseFunc(int button, int state, int x, int y);
  void motionFunc(int x, int y);
  void keyboardFunc( unsigned char pKey, int pX, int pY);
  void idleFunc();
  void addSubWindow( CgShaderWindow* pWindow );
  void loadData();
  bool isInputActive() {
    return _commandInput->isActivated();
  }  
  
  void setStatusText( std::string pText ) {
    _statusBar->setText(pText);
  }  

private:
  void doEvolution();
  void drawCredits();
  void reloadAllShaders(); 
  void processCommand( std::string pCommand );
};

#endif
