/** @class Datatypes
 *  @brief Collection of valid datatypes for program generation.
 *
 * Copyright (c) 2004, Markus Reinhardt  -- Datatypes.h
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
 * Reads a collection of datatype names from an XML file
 * and stores these types in std::string vector.
 * Duplicated values are diecarded.
 *
 * @warning SINGLETON CLASS
 * @author Markus Reinhardt, m.reinhardt@bitmap-friends.de
 * @version 1.2
 * @date    june 2004
 */
#ifndef _DATATYPES_H
#define _DATATYPES_H

/**
 * This is a reference to the singleton object
 */
#define DATATYPES	Datatypes::getSingleton()

#include <vector>

#include "XMLDocument.h"
#include "XMLDocumentBuilder.h"
#include "XMLUtils.h"

using namespace CSL::XML;

class Datatypes {
  std::vector<XMLString> _types;
  static Datatypes* _singleton;
  
public:
	Datatypes();
	static Datatypes& getSingleton();
  void loadFile( XMLString pFilename );
	bool isIncluded( XMLString pType );
  
 private:
	void loadXmlElement( CXMLObject* pRoot );
  void processXml( CXMLObject* pObj );
  void processElement(CXMLObject* pObj);
  void add( XMLString pType );
};

/** @class DatatypeError
 *  @brief base class for every DatatypeError
 */
class DatatypeError {
};

/** @class UnknownType
 *  @brief gets thrown if unknown type is requested
 */
class UnknownType : public DatatypeError {
  std::string _type;
 public:  
  UnknownType( std::string pType ) {
    _type = pType;
  }
  std::string toString() {
    return( "unknown datatype \""+_type+"\"" );
  }
};

#endif
