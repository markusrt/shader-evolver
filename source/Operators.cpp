/** @class Operators
 *  @brief Collection of valid operators for program generation.
 *
 * Copyright (c) 2004, Markus Reinhardt -- Operators.cpp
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
 * @version 1.3
 * @date    june 2004
 */
#include <iostream>
#include <fstream>
#include <algorithm>

#include "XMLException.h"
#include "Operators.h"
#include "Logger.h"

static const std::string 
  XML_PROCESSING = "xml processing", 
  SYNTAX_IGNORED = "  syntax ignored",
  ADDED_PARAMETER = "    added parameter of type \"",
  ADDED_SYNTAX = "  added syntax",
  ADDED_OPERATOR = "added operator",
  SET_DEFAULT_SYNTAX = "  set as default syntax",
  SINGLE_QUOTE = "\"",
  IGNORED_SYNTAX = "  ignored syntax definition (no command specified)",
  CREATED_SYNTAX = "  created new syntax with command \"",
  DISCARDED_OPERATOR = "discarded operator (no syntax specified)",
  IGNORED_OPERATOR = "ignored operator definition (no name specified)",
  CREATED_OPERATOR = "created new operator with name \"",
  LOADING_OPERATORS = "loading operators from file \"";
  

Operators* Operators::_singleton = 0;

Operators::Operators() : _currentOp(NULL), _currentSyn(NULL), _level(0),
  _maxArgCount(0) {
}

Operators& Operators::getSingleton() {
	if (!_singleton) {
		_singleton = new Operators;
	}
	return *_singleton;
}

void Operators::loadFile( XMLString pFilename ) {
  CXMLFactory factory;
	CXMLDocumentBuilder builder;
	CXMLDocument* pDocument;
	pDocument = factory.CreateDocument("operators");	
  LOGGER.verbose( "\n" + LOADING_OPERATORS + pFilename + SINGLE_QUOTE );
  builder.BuildDocument( pFilename, pDocument, &factory);
	_singleton->loadXmlElement( pDocument );
  _singleton->storeCurrentSyn();
	_singleton->storeCurrentOp();
}

void Operators::loadXmlElement( CXMLObject* pRoot ) {
	while( pRoot ) {
		_singleton->processXml( pRoot );
		pRoot = pRoot->GetNext();
	}
};

void Operators::processXml( CXMLObject* pObj ) {
	switch( pObj->GetType() ) {
	  case xmlElement:
		  _singleton->processElement( pObj ); break;
	}
	_singleton->_level++;
	_singleton->loadXmlElement( pObj->Zoom() );
  _singleton->_level--;
}

void Operators::processElement(CXMLObject* pObj) {
	CXMLElement* element = (CXMLElement*) pObj;
	CXMLCharacterData* data;
  element = (CXMLElement*)pObj; 
  if( element->GetName() == "operator" && _singleton->_level == 2 ) {
    try {
      _singleton->storeCurrentSyn();
      _singleton->storeCurrentOp();
  	  pObj = element->Zoom();
  	  if( !pObj ) throw 1;
    	pObj = pObj->GetNext();
    	if( !pObj ) throw 1;
	    if( pObj->GetType() == xmlElement ) {
        element = (CXMLElement*) pObj;
        if( element->GetName() == "name" ) {
          pObj = element->Zoom();
          if( !pObj ) throw 1;
          if( pObj->GetType() == xmlCharacterData ) {
            data = (CXMLCharacterData*)pObj; 
            if( data->GetLength() <= 0 ) throw 1; 
            LOGGER.verbose( CREATED_OPERATOR + data->GetData() + SINGLE_QUOTE );
            _singleton->_currentOp = new Operator( data->GetData() );
          }
        }
      }
    }
    catch( int &o ) {}
    if( _singleton->_currentOp == NULL ) {
      LOGGER.verbose( IGNORED_OPERATOR );
    }
  }
  else if( element->GetName() == "syntax" && _singleton->_level == 3 &&
    _singleton->_currentOp != NULL ) {
    try {
      _singleton->storeCurrentSyn();
      element = (CXMLElement*)pObj; 
      pObj = element->Zoom();
      if( !pObj ) throw 1;
      pObj = pObj->GetNext();
      if( !pObj ) throw 1;
  	  if( pObj->GetType() == xmlElement ) {
  	    element = (CXMLElement*) pObj;
        if( element->GetName() == "command" ) {
          pObj = element->Zoom();
          if( !pObj ) throw 1;
          if( pObj->GetType() == xmlCharacterData ) {
            data = (CXMLCharacterData*)pObj;
        		LOGGER.verbose( CREATED_SYNTAX + data->GetData() + SINGLE_QUOTE );
            _singleton->_currentSyn = new Syntax( data->GetData() );
          }          
        }
      }
    }
    catch( int &o ) {}
    if( _singleton->_currentSyn == NULL ) {
      LOGGER.verbose( IGNORED_SYNTAX );
    }
  }
  else if( element->GetName() == "type" && _singleton->_level == 4 &&
    _singleton->_currentSyn != NULL ) {
    pObj = element->Zoom();
    if( pObj ) {
      if( pObj->GetType() == xmlCharacterData ) {
        data = (CXMLCharacterData*)pObj; 
        try {
          _singleton->_currentSyn->addType( data->GetData() );
          LOGGER.verbose( ADDED_PARAMETER + data->GetData() + SINGLE_QUOTE );
        }
        catch( UnknownType &o ) {
          LOGGER.error( XML_PROCESSING, o.toString() + SYNTAX_IGNORED );
          delete _singleton->_currentSyn;
          _singleton->_currentSyn = NULL;
        }
      }
    }
  }
}

void Operators::storeCurrentSyn() {
  if( _singleton->_currentSyn != NULL ) {
    if( _singleton->_currentSyn->getArgTypes().size() == 0 ) {
      LOGGER.verbose( SET_DEFAULT_SYNTAX );
      _singleton->_currentOp->setDefaultSyntax( _singleton->_currentSyn );
    }
    else {
      LOGGER.verbose( ADDED_SYNTAX );
      _singleton->_currentOp->addSyntax( _singleton->_currentSyn );
    }
    _singleton->_currentSyn = NULL;
  }
}

void Operators::storeCurrentOp() {
  if( _singleton->_currentOp != NULL ) {
    if( _singleton->_currentOp->getSyntaxCount() > 0 ) {
      LOGGER.verbose( ADDED_OPERATOR );
      if( _singleton->_currentOp->getArgCount() > _maxArgCount ) {
        _maxArgCount = _singleton->_currentOp->getArgCount();
      }
      _singleton->_operators.push_back( _singleton->_currentOp );
    }
    else {
      LOGGER.verbose( DISCARDED_OPERATOR );
    }
    _singleton->_currentOp = NULL;
  }
}

const Operator* Operators::getOperator( int pId ) const {
  if( pId >= _singleton->_operators.size() ) {
    pId %= _singleton->_operators.size();
  }
  return _singleton->_operators[ pId ];
}

int Operators::getMaxArgCount() const {
  return _maxArgCount;
}
