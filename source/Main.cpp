/** @class --
 *  @brief Main function from Shader-Evolver
 *
 * Copyright (c) 2004, Markus Reinhardt -- Main.cpp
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
 * The Shader-Evolver is a tool build during my studies in computer science
 * at Universität Würzburg, Germany, Lehrstuhl 2 in cooperation with Dr. M. Ebner
 * and Prof. J. Albert.
 *
 * It may be used to evolve vertex- and pixel shader programs. The user may 
 * choose from different randomly generated shaders. The one he likes are 
 * rewarded with good fitness values. The next step executes an evolutionary 
 * computing, to build the next generation of shaders. This following population
 * carries many of the prior selected attributes.
 *
 * The configuration files allow heavy adjustments suitable for some researches
 * within th field of evolutionary computing.
 *
 * visit http://shader-evolver.bitmap-friends.de
 *
 * @author Markus Reinhardt, m.reinhardt@bitmap-friends.de
 * @version 1.3
 * @date    june 2004
 */
#include <iostream>
#include <fstream>
#include <sstream>
#include <cstdlib>
#if defined(WIN32)
  #include "XGetopt.h"
#else
  #include <getopt.h>
#endif

#include "GlutWrapper.h"
#include "CgShaderWindow.h"
#include "FrameWindow.h"
#include "Evolution.h"
#include "Logger.h"
#include "TextureManager.h"

static const std::string 
  ERROR_CUBE_MAPPING = "cube mapping is not supported by your hardware",
  VERSION = "version 1.07";

int main(int argc, char** argv) {
  const int WINWIDTH = 640, WINHEIGHT = 480;
  int opt, level=1;
  bool verbose = false;
  std::cout
    <<"Shader-Evolver " + VERSION + ",\n"
    <<"Copyright (c) 2004 Markus Reinhardt\n\n"
    <<"Shader-Evolver comes with ABSOLUTELY NO WARRANTY\n";
  while( ( opt = getopt(argc,argv,"v12") ) != -1 ) {
    switch (opt) {
      case 'v' : verbose = true;
                 break;
      case '1' : level = 1;
                 break;
      case '2' : level = 2;
                 break;
    }       
  }
  if(verbose)LOGGER.setVerbose( level );
  // create the window manager
  GlutWrapper *GlutWrapperPtr = new GlutWrapper(argc, argv);
  
    // create the window
  try {
    FrameWindow *frame = new FrameWindow("Shader-Evolver  -  " + VERSION,
      WINWIDTH, WINHEIGHT, 50, 100 );
    // add the window to the window manager
    GlutWrapperPtr->add( frame );
    
    if( !TEXMANAGER.isCubeMappingSupported() )
      throw ERROR_CUBE_MAPPING;
    
    for( int a=0; a<EVOLUTION.getPopSize(); a++ ) {
      CgShaderWindow *subWindow = 
        new CgShaderWindow("", 1, 1, 1, 1, frame );
      // add the window to the window manager
      GlutWrapperPtr->addSubWindow( frame, subWindow );
      frame->addSubWindow( subWindow );
    } 
    frame->loadData();
    GlutWrapperPtr->mainLoop();
  } 
  catch( std::string& o ) {
    LOGGER.error( "SEVERE -> EXIT FORCED", o );
    #ifdef WIN32
      system("PAUSE");
    #endif
  }   
  return 0;
}
