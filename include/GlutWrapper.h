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
#ifndef _GLUT_WINDOW_MANAGER_
#define _GLUT_WINDOW_MANAGER_

    ////////////////////////////////////////////////////
    //Class Description
    ////////////////////////////////////////////////////

    // This library is used to control the GlutWindows.
    // and to register glut Call Backs.  All call back 
    // functions are static as glut requires.
    
    ////////////////////////////////////////////////////
    //Includes
    ////////////////////////////////////////////////////

#include <GL/glut.h>
#include "GlutWindow.h"
    ////////////////////////////////////////////////////
    //Globals
    ////////////////////////////////////////////////////

#define MAX_WINDOWS 256

    ////////////////////////////////////////////////////
    //Class Definition
    ////////////////////////////////////////////////////

class GlutWrapper {

public:

    ////////////////////////////////////////////////////
    //Constructors && Destructors
    ////////////////////////////////////////////////////
    GlutWrapper(int &argc, char **argv);
    ~GlutWrapper(){}
  
public:

    int  add(GlutWindow* windowPtr);
    int addSubWindow( GlutWindow* parent, GlutWindow* windowPtr );
    void enableCallBacks();
    void mainLoop();


private:
    
    ////////////////////////////////////////////////////
    //Static instance variables
    ////////////////////////////////////////////////////
    static GlutWindow* windowList[MAX_WINDOWS];
    static int         currentWindowId;


private:

    ////////////////////////////////////////////////////
    //Static call back functions
    ////////////////////////////////////////////////////
    static void displayFunc();
    static void overlayDisplayFunc(){}
    static void reshapeFunc(int width, int height);
    static void keyboardFunc(unsigned char key, int x, int y);
    static void mouseFunc(int button, int state, int x, int y);
    static void motionFunc(int x, int y);
    static void passiveMotionFunc(int x, int y){}
    static void visibilityFunc(int visible){}
    static void entryFunc(int state) {}
    static void specialKeyboardFunc(int key, int x, int y){}
    static void spaceballMotionFunc(int x, int y, int z){}
    static void spaceballRotateFunc(int x, int y, int z){}
    static void spaceballButtonFunc(int x, int y, int z){}
    static void buttonBoxFunc(int button, int state) {}
    static void dialsFunc(int dial, int value) {}
    static void tabletMotionFunc(int x , int y) {}
    static void tableButtonFunc(int button, int state,int x, int y){}
    static void menuStatusFunc(int status, int x, int y) {}
    static void idleFunc();

    //new with glut 3.7
    static void forceJoystickFunc(void){}
    static void joystickFunc(unsigned int buttonMask, int x, int y, int z){}
    static void keyboardUpFunc(unsigned char key, int x, int y){}
    static void specialUpFunc(int key, int x, int y){}
        
};

#endif
