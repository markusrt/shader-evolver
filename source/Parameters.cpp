/** @class Parameters
 *  @brief Collection of valid parameters for program generation.
 *
 * Copyright (c) 2004, Markus Reinhardt -- Parameters.cpp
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
 * Reads a collection of parameters from XML file
 * and stores them in Parameter objects
 * Generates all the needed strings for usage of these
 * params in generated program files
 *
 * @warning SINGLETON CLASS
 * @author Markus Reinhardt, m.reinhardt@bitmap-friends.de
 * @version 1.4
 * @date    june 2004
 */
#include "Parameters.h"

#include <iostream>
#include <sstream>
#include <algorithm>

#include "Logger.h"
#include "XMLException.h"

static const std::string 
  STATE_LOADING_PARAMETERS = "loading parameters",
  PARAMETER_IGNORED = " parameter ignored",
  ADDED_PARAMETER = "added new parameter \"",
  SINGLE_QUOTE = "\"",
  PARAMETER_IGNORED_INIT_TYPE_MISSING =
    "parameter ignored (init, type and variable are necessary in definition)",
  LOADING_PARAMETERS = "loading parameters from file \"";
  

Parameters* Parameters::_singleton = 0;

Parameters::Parameters() : _currentParam(NULL), _level(0) {
}

Parameters& Parameters::getSingleton() {
	if (!_singleton) {
		_singleton = new Parameters;
	}
	return *_singleton;
}

void Parameters::loadFile( XMLString pFilename ) {
  CXMLFactory factory;
	CXMLDocumentBuilder builder;
	CXMLDocument* pDocument;
	pDocument = factory.CreateDocument("parameters");
  LOGGER.verbose( "\n" + LOADING_PARAMETERS + pFilename + SINGLE_QUOTE );
  builder.BuildDocument( pFilename, pDocument, &factory);
	_singleton->loadXmlElement( pDocument );
  _singleton->storeCurrentParam();
}

void Parameters::loadXmlElement( CXMLObject* pRoot ) {
	while( pRoot ) {
		_singleton->processXml( pRoot );
		pRoot = pRoot->GetNext();
	}
};

void Parameters::processXml( CXMLObject* pObj ) {
	switch( pObj->GetType() ) {
	  case xmlElement:
		  _singleton->processElement( pObj ); break;
	}
	_singleton->_level++;
	_singleton->loadXmlElement( pObj->Zoom() );
  _singleton->_level--;
}

void Parameters::processElement(CXMLObject* pObj) {
	CXMLElement* element = (CXMLElement*) pObj;
	CXMLCharacterData* data;
  element = (CXMLElement*)pObj; 
  if( element->GetName() == "parameter" && _singleton->_level == 2 ) {
    _singleton->storeCurrentParam();
    _singleton->_currentParam = new Parameter();
  }
  else if( element->GetName() == "init" && _singleton->_level == 3 &&
    _singleton->_currentParam != NULL ) {
    pObj = element->Zoom();
    if( pObj ) {
      if( pObj->GetType() == xmlCharacterData ) {
        data = (CXMLCharacterData*)pObj;
        _singleton->_currentParam->setInit( data->GetData() );
      }
    }
  }
  else if( element->GetName() == "type" && _singleton->_level == 3 &&
    _singleton->_currentParam != NULL ) {
    pObj = element->Zoom();
    if( pObj ) {
      if( pObj->GetType() == xmlCharacterData ) {
        try {
          data = (CXMLCharacterData*)pObj; 
          _singleton->_currentParam->setType( data->GetData() );
        }
        catch( UnknownType &o ) {
          LOGGER.error( STATE_LOADING_PARAMETERS, o.toString() + PARAMETER_IGNORED );
          delete _currentParam;
          _currentParam = NULL;
        }
      }
    }
  }
  else if( element->GetName() == "variable" && _singleton->_level == 3 &&
    _singleton->_currentParam != NULL ) {
    pObj = element->Zoom();
    if( pObj ) {
      if( pObj->GetType() == xmlCharacterData ) {
        data = (CXMLCharacterData*)pObj; 
        _singleton->_currentParam->setVariable( data->GetData() );
      }
    }
  }
  else if( element->GetName() == "access" && _singleton->_level == 3 &&
    _singleton->_currentParam != NULL ) {
    pObj = element->Zoom();
    if( pObj ) {
      if( pObj->GetType() == xmlCharacterData ) {
        data = (CXMLCharacterData*)pObj; 
        _singleton->_currentParam->setAccess( data->GetData() );
      }
    }
  }
}

void Parameters::storeCurrentParam() {
  if( _singleton->_currentParam != NULL ) {
    if( _singleton->_currentParam->isValid() ) {
      std::vector<const Parameter*>* params;
      if( _singleton->_currentParam->getAccess() == Parameter::OUTPUTPARAM ) {
        params = &_singleton->_outparams;
      }
      else {
        params = &_singleton->_params;
      }    
      std::vector<const Parameter*>::iterator i = find( params->begin(), 
        params->end(), *_singleton->_currentParam );
      if( i == params->end() ) {
        params->push_back( _singleton->_currentParam );
        LOGGER.verbose( ADDED_PARAMETER + 
            _singleton->_currentParam->getVariable()   + SINGLE_QUOTE );
      }
      else {
        LOGGER.verbose( "parameter \"" + _singleton->_currentParam->getInit() + 
            "\" ignored \n" + "(variable \"" + 
            _singleton->_currentParam->getVariable() + 
            "\" already used in parameter \"" + (*i)->getInit() + "\")\n" );
      }   
    }
    else {
      LOGGER.error( STATE_LOADING_PARAMETERS, 
          PARAMETER_IGNORED_INIT_TYPE_MISSING );
    }
    _singleton->_currentParam = NULL;
  }
}

const Parameter* Parameters::getParameter( int pId ) const {
  if( pId >= _singleton->_params.size() ) {
    pId %= _singleton->_params.size();
  }
  return _singleton->_params[ pId ];
}

std::string Parameters::getInitString() const {
  std::ostringstream strstrm;
  int i = 0;
  while( i < _params.size() ) {
    if( _params[i]->getInit() != "NONE" ) {
      strstrm<<"  "<<_params[i]->getType()<<" "<<_params[i]->getVariable()<<
        " = "<<_params[i]->getInit()<<"\n";
    }  
    i++;
  }
  strstrm<<std::endl;
  return strstrm.str();
}

int Parameters::getOutputParamCount() const {
  return _outparams.size();
}

std::string Parameters::getOutputParamString( int pOutParamId, 
  const Parameter* pParam ) const {
  std::ostringstream strstrm;
  if( pOutParamId < _singleton->_outparams.size() ) {
    strstrm<<"  "<<_singleton->_outparams[pOutParamId]->getVariable()<<" = "<<
      pParam->getVariable()<<";";
  }
  strstrm<<std::endl;
  return strstrm.str();  
} 
