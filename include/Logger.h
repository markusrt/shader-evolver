/** @class Logger
 *  @brief Prints errors, warnings on screen
 *
 * Copyright (c) 2004, Markus Reinhardt -- Logger.h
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
 * May be easily extended for file logging...
 *
 * @warning SINGLETON CLASS
 * @author Markus Reinhardt, m.reinhardt@bitmap-friends.de
 * @version 1.2
 * @date    june 2004
 */
#ifndef _LOGGER_H
#define _LOGGER_H

/**
 * This is a reference to the singleton object
 */
#define LOGGER	Logger::getSingleton()

#include <string>

class Logger {
  static Logger* _singleton;
  int _verbose;
  
public:
	Logger();
  static Logger& getSingleton();
	
  void setVerbose( int pVerbose );
  
  std::string createMessage( std::string pType, std::string pOrigin, 
    std::string pMessage );
  void error( std::string pOrigin, std::string pMessage );
  void info( std::string pOrigin, std::string pMessage );
  void verbose( std::string pMessage );

};

#endif
