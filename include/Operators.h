/** @class Operators
 *  @brief Collection of valid operators for program generation.
 *
 * Copyright (c) 2004, Markus Reinhardt -- Operators.h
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
 * Reads a collection of operators from XML file
 * and stores them in Operator objects
 *
 * @warning SINGLETON CLASS
 * @author Markus Reinhardt, m.reinhardt@bitmap-friends.de
 * @version 1.2
 * @date    june 2004
 */
#ifndef _OPERATORS_H
#define _OPERATORS_H

#define OPERATORS	Operators::getSingleton()

#include <vector>

#include "XMLDocument.h"
#include "XMLDocumentBuilder.h"
#include "XMLUtils.h"
#include "Operator.h"
#include "Syntax.h"
#include "Parameter.h"
#include "Datatypes.h"

using namespace CSL::XML;

class Operators {
  std::vector<const Operator*> _operators;
  Operator* _currentOp;
  Syntax* _currentSyn;
  int _level, _maxArgCount;
  static Operators* _singleton;
  
public:
	Operators();
	static Operators& getSingleton();
  void loadFile( XMLString pFilename );
	const Operator* getOperator( int pId ) const;
  int getMaxArgCount() const;
  
 private:
	void loadXmlElement( CXMLObject* pRoot );
  void processXml( CXMLObject* pObj );
  void processElement(CXMLObject* pObj);
  void storeCurrentSyn();
  void storeCurrentOp();
};

#endif
