/** @class Operator
 *  @brief Stores the data of one operator
 *
 * Copyright (c) 2004, Markus Reinhardt -- Operator.h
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
 * @version 1.1
 * @date    june 2004
 */
#ifndef _OPERATOR_H
#define _OPERATOR_H

#include <vector>
#include <string>
#include <sstream>

#include "Syntax.h"

static const std::string
  ERROR_NO_MATCHING_SYNTAX =
    "no matching syntax found for specified arguments (no default available)",
  ERROR_UNNAMED_OPERATOR = "unnamed operator found";

class Operator {
  std::vector<const Syntax*> _syntax;
  std::string _name;
  const Syntax* _defaultSyntax;
  int _argCount;
 
 public:
  Operator( std::string pName );

  void addSyntax( const Syntax* pSyntax );
  void setDefaultSyntax( const Syntax* pSyntax );
  const Syntax* Operator::getDefaultSyntax() const;
  std::string getCommand( std::vector<const Parameter*> pParams ) const;
  int getSyntaxCount() const;
  int getArgCount() const;
  
 private:
  void checkArgCount( const Syntax* pSyntax );
};

/** @class OperatorError
 *  @brief base class for every OperatorError
 */
class OperatorError {
 public:
  virtual std::string toString() {} 
};

/** @class NoMatchingSyntax
 *  @brief get thrown, when the operator doesn't have a matching syntax
 *  
 *  The defined syntax of the operator doesn't match the given parameter set
 */
class NoMatchingSyntax : public OperatorError {
 public:  
  std::string toString() {
    return ( ERROR_NO_MATCHING_SYNTAX );
  }
};

/** @class UnnamedOperator
 *  @brief get thrown, when a unnamed operator is found
 */
class UnnamedOperator : public OperatorError {
 public:
  std::string toString() {
    return ( ERROR_UNNAMED_OPERATOR );
  }
};

/** @class InvalidArgCount
 *  @brief get thrown, when two syntax have different argument amounts
 */
class InvalidArgCount : public OperatorError {
  std::string _command;
  int _argCount;
 public:
  InvalidArgCount( std::string pCommand, int pArgCount ) : 
    _command(pCommand), _argCount(pArgCount) {
  }
  std::string toString() {
    std::ostringstream strstrm;
    strstrm<<"invalid argument count in syntax command \""<<_command<<
      "\" expected "<<_argCount;
    return strstrm.str();
  }
};

#endif
