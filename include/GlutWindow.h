/** @class GlutWindow
 *  @brief Glut Window Class
 *
 * This class is a basic GLut window
 * Original copyright as follows. Little adjustments made by Markus Reinhardt
 * email: m.reinhardt@bitmap-friends.de
 *
 *<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<
 * GlutWindow.h -- C++ wrapper for the glut library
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
 */

#ifndef _GLUT_WINDOW_H
#define _GLUT_WINDOW_H

#if defined(WIN32)
  #include <windows.h>
#else
  #include <GL/glx.h>
#endif
  
#include <GL/glut.h>
#include <string>

class GlutWindow {

public:

    GlutWindow() {}  
  
    GlutWindow( std::string pTitle, int pW, int pH, int pX, int pY ) : 
            _title(pTitle), _width(pW), _height(pH), _initX(pX), _initY(pY) {
    }
            
    virtual ~GlutWindow(){}
    
    friend bool operator==( const GlutWindow* p1, const GlutWindow& p2 ) {
      return( p1->getWindowId()==p2.getWindowId() );
    }
    
    void print( int pX, int pY, std::string pText, GLvoid* pFont ) {
      if( pText.length() ) {
        int pos = 0;
        glRasterPos2i( pX, pY );
        while( pos < pText.length() ) { 
          glutBitmapCharacter( pFont, pText.at( pos++ ) );
        }
      }
    }
    
    void setPosition( int pX, int pY ) {
      _initX = pX;
      _initY = pY;
      glutPositionWindow( pX, pY );
    }
    
    #if defined(WIN32)
      HGLRC getContext() { return _context; }
    #else
      GLXContext getContext() { return _context; }
    #endif

    virtual void displayFunc() = 0;
    virtual void initGL() = 0;

    virtual void overlayDisplayFunc(){}
    virtual void reshapeFunc(int width, int height){}
    virtual void keyboardFunc(unsigned char key, int x, int y){}
    virtual void mouseFunc(int button, int state, int x, int y){}
    virtual void motionFunc(int x, int y){}
    virtual void passiveMotionFunc(int x, int y){}
    virtual void visibilityFunc(int visible){}
    virtual void entryFunc(int state) {}
    virtual void specialFunc(int key, int x, int y){}
    virtual void spaceballMotionFunc(int x, int y, int z){}
    virtual void spaceballRotateFunc(int x, int y, int z){}
    virtual void spaceballButtonFunc(int x, int y, int z){}
    virtual void buttonBoxFunc(int button, int state) {}
    virtual void dialsFunc(int dial, int value) {}
    virtual void tabletMotionFunc(int x , int y) {}
    virtual void tableButtonFunc(int button, int state,int x, int y){}
    virtual void menuStatusFunc(int status, int x, int y) {}
    virtual void menuState(int status) {}
    virtual void idleFunc(){}

    //new with glut 3.7
    virtual void forceJoystickFunc(void){}
    virtual void joystickFunc(unsigned int buttonMask, int x, int y, int z){}
    virtual void keyboardUpFunc(unsigned char key, int x, int y){}
    virtual void specialUpFunc(int key, int x, int y){}
    
    inline int   getWindowId() const { return _id; }
    inline std::string getTitle() const    { return _title;}
    inline int   getWidth() const    { return _width; }
    inline int   getHeight() const   { return _height; }
    inline int   getInitX() const    { return _initX; }
    inline int   getInitY() const    { return _initY; }
      
    inline void setWindowId( int pId ) { _id = pId; }
    
protected:
    #if defined(WIN32)
      bool shareContext( HGLRC pContext ) {
        return wglShareLists( _context, pContext );
      }
    #else
      bool shareContext( GLXContext pContext ) {
        if(1) {
          return false;
        }
        else {
          bool success = false;
          int value;
         
          static int sAttribList[] = {
          GLX_RGBA,
          GLX_RED_SIZE, 1,
          GLX_GREEN_SIZE, 1,
          GLX_BLUE_SIZE, 1,
          None };
      
          Display *dpy;
          XVisualInfo *vi;
          XSetWindowAttributes swa;
          Window win;
          GLXContext cx;
          XEvent event;
          int swap_flag = GL_FALSE;
      
          dpy = glXGetCurrentDisplay();
          GLXDrawable drawable = glXGetCurrentDrawable();
      
          if ((vi = glXChooseVisual(dpy, DefaultScreen(dpy), sAttribList)) == NULL) {
              fprintf(stderr, "ERROR: Can't find suitable visual!\n");
              exit(-1);
          }
          cx = glXCreateContext(dpy, vi, pContext, GL_TRUE);
      
          glXMakeCurrent(dpy, drawable, cx); 
        }
      }
    #endif
    void initContextSharing() {
      #if defined(WIN32)
        _context = wglGetCurrentContext();
      #else
        _context = glXGetCurrentContext();
      #endif
    }
    int _id, _width, _height, _initX, _initY;
    std::string _title;
    #if defined(WIN32)
      HGLRC _context;
    #else
      GLXContext _context;
    #endif
};
#endif
