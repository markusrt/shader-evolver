/** @class GlutWrapper
 *  @brief Glut Wrapper Class
 *
 * This class wraps the glut functionality in c++
 * Original copyright as follows. Little adjustments made by Markus Reinhardt
 * email: m.reinhardt@bitmap-friends.de
 *
 *<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<
 * GlutWrapper.cc -- Manages GlutWindows
 *
 * Copyright (C) 2001  Kyle Girard
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the GNU Lesser General Public
 * License as published by the Free Software Foundation; either
 * version 2.1 of the License, or (at your option) any later version.
 * 
 * This library is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 * Lesser General Public License for more details.

 * You should have received a copy of the GNU Lesser General Public
 * License along with this library; if not, write to the Free Software
 * Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA  02111-1307  USA
 *<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<
 *
 * @author Kyle Girard
 * @date    2001
 */

#include "stdlib.h"
#include "GlutWindow.h"
#include "GlutWrapper.h"

int         GlutWrapper::currentWindowId = 0;
GlutWindow *GlutWrapper::windowList[MAX_WINDOWS];

/**
 *  Constructor which takes command line arguments and then calls glutInit()
 *
 *  @param argc -- 
 *  @param argv -- an array of char pointers, command line arguments
 */
GlutWrapper::GlutWrapper(int &argc, char** argv) {
    glutInit(&argc, argv);
}




/**
 *  Calls the display function of the window that generated the call-back
 */
void GlutWrapper::displayFunc(){
    int windowId = glutGetWindow();
    windowList[windowId]->displayFunc();    
}

/**
 *  Calls the reshapeFunc function of the window that generated the call-back
 *
 *  @param width  -- the new width of the window
 *  @param height -- the new height of the window
 */
void GlutWrapper::reshapeFunc(int wIdth, int height){
    int windowId = glutGetWindow();
    windowList[windowId]->reshapeFunc(wIdth, height);    
}

void GlutWrapper::keyboardFunc( unsigned char pKey, int pX, int pY) {
  int windowId = glutGetWindow();
  windowList[windowId]->keyboardFunc( pKey, pX, pY);    
}

void GlutWrapper::idleFunc() {
  int windowId = glutGetWindow();
  windowList[windowId]->idleFunc();    
}

void GlutWrapper::mouseFunc( int button, int state, int x, int y ) {
  //middle mouse causes linux crash ??? / M. Reinhardt
  if( button != 4 ) {
    int windowId = glutGetWindow();
    windowList[windowId]->mouseFunc( button, state, x, y );  
  }
}

void GlutWrapper::motionFunc(int x, int y) {
  int windowId = glutGetWindow();
  windowList[windowId]->motionFunc( x, y );    
}
/**
 *  Adds the passed GlutWindow to the list of windows and assigns the GlutWindow
 *  an Id.
 *
 *  @param  windowPtr -- A new window for GlutWrapper to manage.
 *  @return the windowId created by GLUT
 */
int GlutWrapper::add(GlutWindow *windowPtr) {
    int windowId = glutCreateWindow( windowPtr->getTitle().c_str() );
    windowPtr->setWindowId(windowId);
    windowList[windowId] = windowPtr;
    enableCallBacks();
    windowPtr->initGL();
    return windowId;    
}

int GlutWrapper::addSubWindow( GlutWindow* parent, GlutWindow *windowPtr ) {
    int windowId = glutCreateSubWindow(parent->getWindowId(), windowPtr->getInitX(), 
      windowPtr->getInitY(), windowPtr->getWidth(), windowPtr->getHeight() );
    windowPtr->setWindowId(windowId);
    windowList[windowId] = windowPtr;
    enableCallBacks();
    windowPtr->initGL();
    return windowId;    
}

void GlutWrapper::enableCallBacks() {    
    glutDisplayFunc(displayFunc);
    glutReshapeFunc(reshapeFunc);
    glutIdleFunc(idleFunc);
    glutMouseFunc(mouseFunc);
//    glutVisibilityFunc(NULL);
//    glutOverlayDisplayFunc(NULL);
    glutKeyboardFunc(keyboardFunc);
//    glutSpecialFunc(NULL);
    glutMotionFunc(motionFunc);
//    glutPassiveMotionFunc(NULL);
//    glutVisibilityFunc(NULL);
//    glutEntryFunc(NULL);
//    glutSpaceballMotionFunc(NULL);
//    glutSpaceballRotateFunc(NULL);
//    glutSpaceballButtonFunc(NULL);
//    glutButtonBoxFunc(NULL);
//    glutDialsFunc(NULL);
//    glutTabletMotionFunc(NULL);
//    glutTabletButtonFunc(NULL);
//    glutMenuStatusFunc(NULL);
    
    //new with glut 3.7
//    glutKeyboardUpFunc(NULL);
//    glutSpecialUpFunc(NULL);
//    glutForceJoystickFunc();
//    glutJoystickFunc(NULL, 0);
    
}

void GlutWrapper::mainLoop() {
    glutMainLoop();
}
