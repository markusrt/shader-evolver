/** @class Parameters
 *  @brief Collection of valid parameters for program generation.
 *
 * Copyright (c) 2004, Markus Reinhardt -- Parameters.h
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
 * @version 1.2
 * @date    june 2004
 */
#ifndef _PARAMETERS_H
#define _PARAMETERS_H

#define PARAMETERS	Parameters::getSingleton()

#include <vector>

#include "XMLDocument.h"
#include "XMLDocumentBuilder.h"
#include "XMLUtils.h"
#include "Parameter.h"
#include "Datatypes.h"

using namespace CSL::XML;

class Parameters {
  std::vector<const Parameter*> _params, _outparams;
  Parameter* _currentParam;
  int _level;
  static Parameters* _singleton;
  
public:
	Parameters();
	static Parameters& getSingleton();
  void loadFile( XMLString pFilename );
	const Parameter* Parameters::getParameter( int pId ) const;
  std::string Parameters::getInitString() const;
  int getOutputParamCount() const;
  std::string getOutputParamString( int pOutParamId,  const Parameter* pParam  ) const;
   
 private:
	void loadXmlElement( CXMLObject* pRoot );
  void processXml( CXMLObject* pObj );
  void processElement(CXMLObject* pObj);
  void storeCurrentParam();
};

#endif
