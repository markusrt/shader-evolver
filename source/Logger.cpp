/** @class Logger
 *  @brief Prints errors, warnings on screen
 *
 * Copyright (c) 2004, Markus Reinhardt -- Logger.cpp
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
#include "Logger.h"

#include <iostream>
/**
 * pointer to the singleton
 */
Logger* Logger::_singleton = 0;

/**
 * The constructor is called automatically
 */
Logger::Logger() : _verbose(0) {
}

/**
 * It is easier to use LOGGER.function() instead of
 * Logger::getSingleton().function()
 * @return reference to the singleton
 * @see LOGGER
 */
Logger& Logger::getSingleton() {
	if (!_singleton) {
		_singleton = new Logger;
	}
	return *_singleton;
}


void Logger::setVerbose( int pVerbose ) {
  _verbose = pVerbose;
}

std::string Logger::createMessage( std::string pType, std::string pOrigin, 
  std::string pMessage ) {
  std::string ret = pType + " (" + pOrigin + "):\n  " + pMessage + "\n";
  return ret;
}

void Logger::error( std::string pOrigin, std::string pMessage ) {
  std::cerr<<createMessage( "ERROR", pOrigin, pMessage );
}

void Logger::info( std::string pOrigin, std::string pMessage ) {
  if( _verbose == 2 ) {
    std::cout<<createMessage( "INFORMATION", pOrigin, pMessage );
  }
}

void Logger::verbose( std::string pMessage ) {
  if( _verbose >= 1 ) {
    std::cout<<pMessage<<"\n";
  }
}
