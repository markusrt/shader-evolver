/** @class Syntax
 *  @brief Stores the data of one syntax definition
 *
 * Copyright (c) 2004, Markus Reinhardt -- Syntax.h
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
 * This is used by class Operator
 *
 * @author Markus Reinhardt, m.reinhardt@bitmap-friends.de
 * @version 1.1
 * @date    june 2004
 */
#ifndef _SYNTAX_H
#define _SYNTAX_H

#include <string>
#include <vector>
#include <iostream>
#include <sstream>

#include "Parameter.h"

class Syntax {
  std::string _command;
  std::vector<std::string> _types;
  
 public:
  Syntax( std::string pCommand );
  void addType( std::string pType );
  int getArgCount() const;
  std::string getCommand() const;
  std::string getArgType( int pPosition ) const;
  std::string fillWithParams( std::vector<const Parameter*> pParams ) const;
  std::vector<std::string> Syntax::getArgTypes() const;
  friend bool operator==( const Syntax* p1, const Syntax& p2 ) {
    return( p1->getArgTypes() == p2.getArgTypes() &&
      p1->getCommand() == p2.getCommand() );
  }
};

/** @class SyntaxError
 *  @brief base class for every SyntaxError
 */
class SyntaxError {
 public:
  virtual std::string toString() {}
};

/** @class UnavailableArgument
 *  @brief get thrown if invalid argument is requested
 */
class UnavailableArgument : public SyntaxError {
  std::string _command;
  int _position;
 public:
  UnavailableArgument( std::string pCommand, int pPosition ) :
    _command(pCommand), _position(pPosition) {
  }
  std::string toString() {
    std::ostringstream strstrm;
    strstrm<<"argument "<<_position<<" is not available in command \""<<
      _command<<"\"";
    return strstrm.str();
  }
};

#endif
