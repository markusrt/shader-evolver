/** @class Parameter
 *  @brief Stores the data of one parameter
 *
 * Copyright (c) 2004, Markus Reinhardt -- Parameter.cpp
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
 * @version 1.3
 * @date    june 2004
 */
#include <algorithm>
#include <cctype>

#include "Parameter.h"
#include "Datatypes.h"

Parameter::Parameter() : _init(""), _type(""), _variable(""), _access(INOUTPARAM) {
}

void Parameter::setInit( std::string pInit ) {
  _init = pInit;
}

void Parameter::setType( std::string pType ) {
  if( ! DATATYPES.isIncluded( pType ) ) {
    throw UnknownType( pType );
  }
  _type = pType;
}

void Parameter::setVariable( std::string pVar ) {
  _variable = pVar;
}

void Parameter::setAccess( std::string pAccess ) {
  //transform( pAccess.begin(), pAccess.end(), pAccess.begin(), tolower );
  if( pAccess == "OUT" ) {
    _access = OUTPUTPARAM;
  }
  /*else if( pAccess == "IN" ) {
    _access = IN;
  }*/
  else {
    _access = INOUTPARAM;
  }  
}  

bool Parameter::isValid() const {
  return _init.size()>0 && _type.size()>0 && _variable.size()>0;
}

std::string Parameter::getInit() const {
  return _init;
}

std::string Parameter::getType() const {
  return _type;
}

std::string Parameter::getVariable() const {
  return _variable;
}

Parameter::AccessType Parameter::getAccess() const {
  return _access;
}  
