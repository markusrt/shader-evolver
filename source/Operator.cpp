/** @class Operator
 *  @brief Stores the data of one operator
 *
 * Copyright (c) 2004, Markus Reinhardt -- Operator.cpp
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
 * Sorry, I had not enough time to comment this class until now.
 *
 * @author Markus Reinhardt, m.reinhardt@bitmap-friends.de
 * @version 1.2
 * @date    june 2004
 */
#include <algorithm>

#include "Operator.h"
#include "Parameter.h"


bool operator==( std::vector<std::string> p1, std::vector<const Parameter*> p2 ) {
  bool match = true;
  for( int a=0; a < p2.size() && a < p1.size(); a++ ) {
    if( p1[ a ] != p2[ a ]->getType() && p1[ a ] != "OPEN" ) {
      match = false;
      break;
    }
  }
  return match;
}

Operator::Operator( std::string pName ) : _defaultSyntax( NULL ), _name( pName ),
  _argCount( 0 ) {
}

void Operator::addSyntax( const Syntax* pSyntax ) {
  std::vector<const Syntax*>::iterator i =
    std::find( _syntax.begin(), _syntax.end(), *pSyntax );
  if( i == _syntax.end() ) {
    checkArgCount( pSyntax );
    _syntax.push_back( pSyntax );
  }
}

void Operator::checkArgCount( const Syntax* pSyntax ) {
  if( _argCount == 0 ) { 
    _argCount = pSyntax->getArgCount();
  }
  if( pSyntax->getArgCount() != _argCount ) {
    throw InvalidArgCount( pSyntax->getCommand(), _argCount );
  }
}

int Operator::getArgCount() const {
  return _argCount;
}

void Operator::setDefaultSyntax( const Syntax* pSyntax ) {
  checkArgCount( pSyntax );
  _defaultSyntax = pSyntax;
}

const Syntax* Operator::getDefaultSyntax() const {
  return _defaultSyntax;
}

std::string Operator::getCommand( std::vector<const Parameter*> pParams ) const {
  const Syntax* match = NULL;
  int i = 0;
  while( i < _syntax.size() && match == NULL ) {
    if( pParams.size() > 0 ) {
      if( _syntax[i]->getArgTypes() == pParams ) {
          match = _syntax[i];
      }
    }
    i++;
  } 
  if( match == NULL ) {
    if( _defaultSyntax != NULL ) {
      match = _defaultSyntax;
    }
    else {
      throw NoMatchingSyntax();
    }
  }
  return match->fillWithParams( pParams );
}

int Operator::getSyntaxCount() const {
  int ret = _syntax.size();
  if( _defaultSyntax != NULL ) {
    ret++;
  }
  return ret;
}
