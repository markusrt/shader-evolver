/** @class Parameter
 *  @brief Stores the data of one parameter
 *
 * Copyright (c) 2004, Markus Reinhardt -- Parameter.h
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
#ifndef _PARAMETER_H
#define _PARAMETER_H

#include <string>

class Parameter {
  std::string _init, _type, _variable;
 public:
  Parameter();
  enum AccessType { INPUTPARAM, OUTPUTPARAM, INOUTPARAM };

  void setInit( std::string pInit );
  void setType( std::string pType );
  void setVariable( std::string pVar );
  void setAccess( std::string pAccess );
  bool isValid() const;
  std::string getInit() const;
  std::string getType() const;
  std::string getVariable() const;
  AccessType getAccess() const;
  
  friend bool operator==( const Parameter* p1, const Parameter& p2 ) {
    return( p1->getVariable() == p2.getVariable() || 
      p1->getVariable() == "OPEN" );
  }
 private:
  AccessType _access;
};

#endif
