/** @class Datatypes
 *  @brief Collection of valid datatypes for program generation.
 *
 * Copyright (c) 2004, Markus Reinhardt -- Datatypes.cpp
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
#include "Datatypes.h"
#include "Logger.h"

#include <iostream>
#include <fstream>
#include <algorithm>

/**
 * pointer to the singleton
 */
Datatypes* Datatypes::_singleton = 0;

/**
 * The constructor is called automatically
 */
Datatypes::Datatypes() {
}

/**
 * It is easier to use DATATYPES.function() instead of
 * Datatypes::getSingleton().function()
 * @return reference to the singleton
 * @see DATATYPES
 */
Datatypes& Datatypes::getSingleton() {
	if (!_singleton) {
		_singleton = new Datatypes;
	}
	return *_singleton;
}

/**
 * Load data from XML file
 * @param pFilename file to load
 * @exception ...
 */
void Datatypes::loadFile( XMLString pFilename ) {
  CXMLFactory factory;
	CXMLDocumentBuilder builder;
	CXMLDocument* pDocument;
	pDocument = factory.CreateDocument("datatypes");
  LOGGER.verbose( "\nloading datatypes from file \"" + pFilename + "\"" );
	builder.BuildDocument( pFilename, pDocument, &factory);
	_singleton->loadXmlElement( pDocument );
}

/**
 * load xml element
 * @param pRoot element root
 */
void Datatypes::loadXmlElement( CXMLObject* pRoot ) {
	while( pRoot ) {
		_singleton->processXml( pRoot );
		pRoot = pRoot->GetNext();
	}
};

/**
 * process xml object and zoom in xml structure
 * @param pObj xml object to process
 */
void Datatypes::processXml( CXMLObject* pObj ) {
	switch( pObj->GetType() ) {
	  case xmlElement:
		  _singleton->processElement( pObj ); break;
		default: break;
	}
	_singleton->loadXmlElement( pObj->Zoom() );
}

/**
 * process xml element if it has a valid name
 * @param pObj xml element to process
 */
void Datatypes::processElement(CXMLObject* pObj) {
	CXMLElement* element = (CXMLElement*) pObj;
	CXMLCharacterData* data;
  if( element->GetName() == "type" ) {
	  pObj = element->Zoom();
	  if( pObj ) {
	    if( pObj->GetType() == xmlCharacterData ) {
        data = (CXMLCDATASection*)pObj; 
        _singleton->add( data->GetData() );
      }
    }
  }
}

/**
 * add datatype to the collection
 * @param pType string containing the type name
 */
void Datatypes::add( XMLString pType ) {
  std::vector<XMLString>::iterator i =
    std::find( _singleton->_types.begin(), _singleton->_types.end(), pType );
  if( i == _singleton->_types.end() ) {
    _singleton->_types.push_back( pType );
    LOGGER.verbose( "added new datatype \"" + pType + "\"" );
  }
  else {
    LOGGER.verbose( "discarded datatype \"" + pType + "\" (already stored)" );
  }
}

/**
 * tell if a specific datatype is included in this collection
 * @param pType string containing the type name
 * @return true/false
 */
bool Datatypes::isIncluded( XMLString pType ) {
  std::vector<XMLString>::iterator i =
    std::find( _singleton->_types.begin(), _singleton->_types.end(), pType );
  return (i != _singleton->_types.end());
}
  
