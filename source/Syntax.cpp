/** @class Syntax
 *  @brief Stores the data of one syntax definition
 *
 * Copyright (c) 2004, Markus Reinhardt -- Syntax.cpp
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
#include "Syntax.h"
#include "Datatypes.h"

#include <algorithm>

Syntax::Syntax( std::string pCommand ) : _command(pCommand) {
}

void Syntax::addType( std::string pType ) {
  if( ! DATATYPES.isIncluded( pType ) ) {
    throw UnknownType( pType );
  }
  _types.push_back( pType );
}

int Syntax::getArgCount() const {
  int count=1;
  ostringstream strstrm;
  strstrm<<"%"<<count;
  while( _command.find( strstrm.str() ) < _command.length() ) {
    count++;
    strstrm.str("");
    strstrm<<"%"<<count;
  } 
  return count-1;
}

std::string Syntax::fillWithParams( std::vector<const Parameter*> pParams ) const {
  int count=1, pos=0;
  ostringstream strstrm;
  std::string ret = _command;
  strstrm<<"%"<<count;
  std::vector<const Parameter*>::iterator i = pParams.begin();
  while( i < pParams.end() ) {
    while( ( pos = ret.find( strstrm.str() ) ) < ret.length() ) {
      ret.replace( pos, strstrm.str().length(), (*i)->getVariable() );
    }
    strstrm.str("");
    count++;
    pos=0;
    strstrm<<"%"<<count;
    i++; 
  }
  return ret;
}

std::string Syntax::getArgType( int pPosition ) const {
  if( pPosition < getArgCount() ) {
    return _types[ pPosition ];
  }
  else throw UnavailableArgument( _command, pPosition );
}

std::vector<std::string> Syntax::getArgTypes() const {
  return _types;
}

std::string Syntax::getCommand() const {
  return _command;
}
