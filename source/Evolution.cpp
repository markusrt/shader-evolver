/** @class Evolution
 *  @brief Evolove vertex- and pixelshader programs
 *
 * Copyright (c) 2004, Markus Reinhardt -- Evolution.cpp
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
 * This class does all the evolution (via GAlib) and also generates
 * the pixel- and vertexshader programs. The idea of program generation
 * is, to read the Datatypes, the Parameters and the Operators. 
 * Now each integer an our liner representation is interpreted either
 * as parameter or operator (depending which one is needed).
 * Every operator that has been successfully filled with parameters is then
 * written to the shader. This is repeated until the end of the individual is
 * reached. The last remaining integers are mapped to output parameters 
 * (if needed).
 *
 * @warning SINGLETON CLASS
 * @author Markus Reinhardt, m.reinhardt@bitmap-friends.de
 * @version 1.5
 * @date    june 2004
 */
#include <sstream>
#include <algorithm>
#include <iostream>
#include <fstream>
#include <ctime>

#include "Logger.h"
#include "Evolution.h"
#include "Syntax.h"
#include "Operator.h"
#include "Operators.h"
#include "Parameters.h"
#include "XMLException.h"

// definition of displayed messages
static const std::string 
  OPERATOR_LOADING = "operator loading",
  SYNTAX_LOADING = "syntax loading",
  GA_CONFIG_FILE = "../config/settings.cfg",
  XML_READING = "xml file reading",
  GA_INIT = "GA initialization",
  PROGRAM_CREATION = "program creation",
  USER_POP_DIR = "../save/populations/",
  USER_IND_DIR = "../save/shaders/",
  SHADER_TEMPLATE = "template.cg",
  SHADER_NAME = "shader",
  SHADER_DIR = "../generated_shaders/",
  GA_NOW = "The GA now",
  
  ERROR_POPSIZE_WRONG_RANGE = "parameter population_size in file \"" + GA_CONFIG_FILE +
    "\" has to be in range [1-200]\n",
  ERROR_UNKNOWN_EXCEPTION = "unknown exception occured",
  ERROR_TEMPLATE_TAG_MISSING = "Vertex shader template file corrupted (%VERTEX_SHADER% tag missing)",
  ERROR_WRITE_FILE = "error writing file ",
  ERROR_READ_FILE = "error reading file ";

#define NO_AUTO_INST
// If your compiler does not do automatic instantiation (e.g. g++ 2.6.8),
// then define the NO_AUTO_INST directive.
#ifdef NO_AUTO_INST
  #include <GA/GA1DArrayGenome.C>
  #if defined(__GNUG__)
    template class GA1DArrayGenome<unsigned int>;
  #else
    GA1DArrayGenome<unsigned int>;
  #endif
#endif

/**
 * pointer to the singleton
 */
Evolution* Evolution::_singleton = 0;

float Objective( GAGenome& );
void Initializer( GAGenome& );

/**
 * The constructor is called automatically
 *
 * Open the configuration file "../config/settings.cfg" and set
 * all needed parameters for evolution and program creation. Load Datatypes,
 * Parameters and Operators. Initialize the genetic algorithm
 * @throws Until now only a std::string if a severe error occured
 */
Evolution::Evolution() : _doEvolution(true), 
  _programCreation(MAX_ARG_COUNT) {
  int width    = 30;  //width (in integers) of our linear representation
  std::string vsConfDir, psConfDir;
  
  //use a GAParameterList objecto to read some needed configurations
  GAParameterList params;
  //first initialize the parameter list
  params.add( "genome_size", "gensize", GAParameter::INT, &width);
  params.add( "pixel_shader", "pshader", GAParameter::STRING,
    &_pixelShaderFile);
  params.add( "vertex_shader", "vshader", GAParameter::STRING, 
    &_vertexShaderFile);
  params.add( "selection_method", "selmethod", GAParameter::STRING,
    &_selectionMethod );
  params.add( "vertex_shader_config_dir", "vsconfdir", GAParameter::STRING,
    &vsConfDir );
  params.add( "pixel_shader_config_dir", "psconfdir", GAParameter::STRING,
    &psConfDir );
      
  //read params from file
  params.read( GA_CONFIG_FILE.c_str(), gaFalse );
  
  //get parameter values from param object
  params.get( "genome_size", &width );
  params.get( "pixel_shader", &_pixelShaderFile );
  params.get( "vertex_shader", &_vertexShaderFile );
  params.get( "selection_method", &_selectionMethod );
  
  //its not profitable to evolve vertex- AND pixelshaders simultaneously
  if( _vertexShaderFile == "[EVOLVE]" && _pixelShaderFile == "[EVOLVE]" ) {
    LOGGER.error( GA_INIT, "Only one of the two parameters vertex_shader and pixel_shader in file " +
      GA_CONFIG_FILE + " is allowed to have the value [EVOLVE]" );
    throw GA_INIT;
  }  
  //either one
  else if( _vertexShaderFile == "[EVOLVE]" ) {
    /* TODO (#1#): Checken ob pixel bzw. vertexshader datei da ist */
    params.get( "vertex_shader_config_dir", &vsConfDir );
    _shaderConfigDir = vsConfDir;
  }
  //or the other
  else if ( _pixelShaderFile == "[EVOLVE]" ) {
    params.get( "pixel_shader_config_dir", &psConfDir );
    _shaderConfigDir = psConfDir;
  }
  //or none of them - this switches off evolution
  else {
    _doEvolution = false;
  }  
  if( _doEvolution ) {
    //does our directory end with a /
    if( _shaderConfigDir[ _shaderConfigDir.length()-1 ] != '/' ) {
      _shaderConfigDir += '/';
    }
    std::string xmlFile;  
    try {
      //load Datatypes, Parameters and Operators
      DATATYPES.loadFile( xmlFile = _shaderConfigDir + "datatypes.xml" );
      OPERATORS.loadFile( xmlFile = _shaderConfigDir + "operators.xml" );
      PARAMETERS.loadFile( xmlFile = _shaderConfigDir + "parameters.xml" );
    }
    catch( OperatorError &o ) {
      LOGGER.error( OPERATOR_LOADING + " : " + xmlFile, o.toString() );
      throw GA_INIT;
    }
    catch( SyntaxError &o ) {
      LOGGER.error( SYNTAX_LOADING + " : " + xmlFile, o.toString() );
      throw GA_INIT;
    }
    catch( CXMLException& o ) {
  		LOGGER.error( XML_READING + " : " + xmlFile, o.GetMsg() );
  		throw GA_INIT;
  	}
  	catch( ... ) {
      LOGGER.error( XML_READING, ERROR_UNKNOWN_EXCEPTION );
      throw GA_INIT;
    } 
    
    //check if the template file is available
    std::ifstream templateFile( 
      (_shaderConfigDir + SHADER_TEMPLATE).c_str(), ios::in );
    if( !templateFile.is_open() ) {
      LOGGER.error( GA_INIT, ERROR_READ_FILE + _shaderConfigDir + SHADER_TEMPLATE );
      throw GA_INIT;
    }  
    templateFile.close();
    
    //generate one sample genome, which is needed to build
    //the population of our genetic algorithm
    GA1DArrayGenome<unsigned int> genome(width, Objective );
    //bind the Initializer function to our genome
    genome.initializer(::Initializer);
    
    //construct the ga
    _ga = new GASimpleGA( genome );
    _ga->populationSize( 10 ); //preset if config file has errors
    //open config file again to initialize the ga
    _ga->parameters( GA_CONFIG_FILE.c_str() );
    //mutation < 0 gets a special treatment
    if( _ga->pMutation() < 0 ) {
      _ga->pMutation( ((-1.0f)*(_ga->pMutation()) / 
        (float)width) );
    }
    //check for to big or to small population sizes an reset if needed
    if( _ga->populationSize() > 200 || _ga->populationSize() == 0 ) {
      LOGGER.error( GA_INIT, ERROR_POPSIZE_WRONG_RANGE );
      throw GA_INIT; 
    }
    //set the selection Method
    if( _selectionMethod == "RANK" ) {
      _ga->selector( GARankSelector());
    }
    else if( _selectionMethod == "ROULETTEWHEEL" ) {
      _ga->selector( GARouletteWheelSelector( GASelectionScheme::RAW ));
    }
    else if( _selectionMethod == "UNIFORM" ) {
      _ga->selector( GAUniformSelector());
    }
    else if( _selectionMethod == "SRS" ) {
      _ga->selector( GASRSSelector());
    }
    else if( _selectionMethod == "DS" ) {
      _ga->selector( GADSSelector());
    }
    //tournament is default
    else {
      if( _selectionMethod != "TOURNAMENT" ) {
        LOGGER.error( GA_INIT, "Unknown selection Method: " + _selectionMethod +
          ", using default (TOURNAMENT)" );
      }
      _ga->selector( GATournamentSelector());
    }
    //initialize ga -> first population is generated
    _ga->initialize();
    std::ostringstream strstrm;
    strstrm<<_ga->population(); 
    LOGGER.verbose( "\nThe GA initialized:\n" +  strstrm.str() );
    //translate our first pop to shaders
    writePrograms();
  }  
}

/**
 * @return the size of the population
 */
int Evolution::getPopSize() const {
  if( _doEvolution ) {
    return _ga->populationSize();
  }
  return 1;  
}

/**
 * It is easier to use EVOLUTION.function() instead of
 * Evolution::getSingleton().function()
 * @return reference to the singleton
 * @see EVOLUTION
 */
Evolution& Evolution::getSingleton() {
	if (!_singleton) {
		_singleton = new Evolution;
	}
	return *_singleton;
}

/**
 * Set the fitness values for all individuals.
 * @param pFitness float vector with fitness values
 */
void Evolution::setFitness( std::vector<int> pFitness ) {
  if( _doEvolution ) {
    for( int a=0; a<_ga->population().size(); a++ ) {
      _ga->population().individual( a ).fitness(
        (float)pFitness[a]>=0?(float)pFitness[a]:0.0f);
    }  
  }  
}

/**
 * The Objective function is needed by GAlib and does the evaluation
 * of the individuals.
 * @param g GAGenome
 */
float Objective(GAGenome& g) {
  GA1DArrayGenome<unsigned int> & genome = (GA1DArrayGenome<unsigned int> &)g;
  return genome.fitness();
}

/**
 * The Initializer Function fills the genome with 'random' numbers
 * @param g GAGenome
 */
void Initializer(GAGenome& g) {
  GA1DArrayGenome<unsigned int>& genome = (GA1DArrayGenome<unsigned int>&)g;
  for( int a=0; a<genome.length(); a++ ) 
    genome.gene( a, GARandomInt( 0, 255 ) );
}

/**
 * Evolves the population one step
 */
void Evolution::evolve() {
  if( _doEvolution ) {
    ++(*_ga);
    std::ostringstream strstrm;
    strstrm<<"(Generation - "<<_ga->generation()<<")"<<
        _ga->population(); 
    LOGGER.verbose( "\nThe GA now:\n" + strstrm.str() );
  }
}

/**
 * Calls writePrograms for the current population
 */
void Evolution::writePrograms() {
  if( _doEvolution ) {
    GAPopulation pop = _ga->population(); 
    writePrograms( pop );
  }  
}

/**
 * Calls writeProgram with the right filename
 * for every individual in the passed population
 * @param pPop a population
 */
void Evolution::writePrograms( GAPopulation& pPop ) {
  std::ostringstream strstrm;
  for( int cInd=0; cInd<pPop.size(); cInd++ ) {
    GA1DArrayGenome<unsigned int>& genome =
      (GA1DArrayGenome<unsigned int>&)pPop.individual(cInd);
    strstrm<<SHADER_DIR+SHADER_NAME<<cInd<<".cg";
    writeProgram( genome, strstrm.str() );
    strstrm.str("");
  }
}  

/**
 * Writes a pixel- vertexshader program that is generated converting
 * a linear representation of integers to Operators
 * @param pGenome the lin. representation genome
 * @param pFilename full filename to write
 */
void Evolution::writeProgram( GA1DArrayGenome<unsigned int> &pGenome, std::string pFilename ) {
  if( _doEvolution ) {
    try {
      //try to open the template file
      std::ifstream templateFile( (_shaderConfigDir + SHADER_TEMPLATE).c_str(),
        ios::in );
      if( !templateFile.is_open() ) 
        throw ERROR_READ_FILE + _shaderConfigDir + SHADER_TEMPLATE;
      std::ostringstream strstrm;
      strstrm << templateFile.rdbuf();
      //read it to templateString and close
      std::string templateString = strstrm.str();
      strstrm.str("");
      templateFile.close();
        
      std::string templateCopy = templateString; //copy is needed later
      int outParamsBegin = 0; 
      
      //try to open a file to write the shader
      ofstream shaderfile( pFilename.c_str(), ios::out );
      if( !shaderfile.is_open() ) 
        throw ERROR_WRITE_FILE + pFilename;
      
      //print the intialization string to our shader, needs to be first
      //because undeclared variables would lead to errors
      strstrm<<PARAMETERS.getInitString();
      
      //loop over all genome ineger values
      for( int a=0; a<pGenome.length(); a++ ) {
        //generate an operator with the first gene
        const Operator* op = OPERATORS.getOperator( pGenome.gene(a++) );
        std::vector<const Parameter*> params;
        //max_args is the stop criteria of the following for loop
        int max_args;
        if( _programCreation == MAX_ARG_COUNT ) {
          max_args = OPERATORS.getMaxArgCount();
        }
        else if( _programCreation == ARG_COUNT ) {
          max_args = op->getArgCount();
        }
        //are there enough ints left?
        if( a + max_args + PARAMETERS.getOutputParamCount() < pGenome.length() ) { 
          //generate parameters for max_arg number of integers
          for( int b=0; b < max_args; b++, a++ ) {
            params.push_back( PARAMETERS.getParameter( pGenome.gene(a) ) );
          }
          //fill the operator with parameters and print it to file
          strstrm<<"  "<<op->getCommand( params )<<"\n";  
        }
        else { //not enough left
          outParamsBegin = a; //store current position
          break; //leave the loop
        }    
      }
      //assign every output parameter a value, again gepending on the
      //integer on our genome
      for( int a=0; a<PARAMETERS.getOutputParamCount(); a++ ) {
        strstrm<<PARAMETERS.getOutputParamString( a, 
          PARAMETERS.getParameter( pGenome.gene(outParamsBegin++) ) );
      }  
      //search the tag in teplate file
      int pos=templateCopy.find( "%GENERATED_SHADER%" ); 
      if( pos > templateCopy.length() ) //not found??
        throw ERROR_TEMPLATE_TAG_MISSING;
      //else copy our generated shader to this position, overwriting the tag
      templateCopy.replace( pos, 18, strstrm.str() );
      shaderfile<<templateCopy;
      shaderfile.close();
    }
    catch( std::string &o ) {
      LOGGER.error( PROGRAM_CREATION, o );
    }
    catch( ... ) {
      LOGGER.error( PROGRAM_CREATION, ERROR_UNKNOWN_EXCEPTION );
    }   
  }  
}

/**
 * Changes the program generation method:
 *
 * ARG_COUNT converts our lin. repres. to programs by interpreting the first
 * int as operator and then taking as much ints as needed by the op for
 * parameters.
 * MAX_ARG_COUNT similar to ARG_COUNT, but always the same amount of ints
 * (the maximum of all operator needs) are interpreted as parameters leading
 * to overassignment in mous cases but the evolution results may be better
 */
void Evolution::toggleProgramCreation() {
  if( _programCreation == ARG_COUNT ) {
    _programCreation = MAX_ARG_COUNT;
  }
  else if( _programCreation == MAX_ARG_COUNT ) {
    _programCreation = ARG_COUNT;
  }
}

/*
 * Saves the current population to a file
 * @param pFilename
 */
void Evolution::savePopulation( std::string pFilename ) {
  if( _doEvolution ) {
    pFilename = USER_POP_DIR + pFilename + ".pop";
    ofstream popfile( pFilename.c_str(), ios::out );
    if( !popfile.is_open() ) throw ERROR_WRITE_FILE + pFilename;
    _ga->population().write( popfile );
    popfile.close();
  }  
}  

/*
 * Loads the current population from file
 * @param pFilename
 */
void Evolution::loadPopulation( std::string pFilename ) {
  if( _doEvolution ) {
    pFilename = USER_POP_DIR + pFilename + ".pop";
    ifstream popfile( pFilename.c_str(), ios::in );
    if( !popfile.is_open() ) throw ERROR_READ_FILE + pFilename;
    std::vector<unsigned int> ind;
    int a;
    while( !popfile.eof() ) {
      popfile>>a;
      ind.push_back( a );
    }
    popfile.close();
    //DEBUG: remove last element because it's always read twice (???)
    ind.pop_back();
    //END DEBUG
    if( ind.size() ==  ((GA1DArrayGenome<unsigned int>&)
      _ga->population().individual(0)).length()*_ga->population().size() ) {
      int count = 0;
      for( a=0; a<_ga->population().size(); a++ ) {
        for( int b=0; b<((GA1DArrayGenome<unsigned int>&)
          _ga->population().individual(a)).length(); b++, count++ ) {
          ((GA1DArrayGenome<unsigned int>&)
            _ga->population().individual(a)).gene( b, ind[count] );
        }
      }
      writePrograms();
    }      
    else {
      ostringstream strstrm;
      strstrm<<"Popsize does not match the current length setting ("<<
        ind.size()<<"<->"<<((GA1DArrayGenome<unsigned int>&)
        _ga->population().individual(0)).length()*_ga->population().size()<<
        ")";
      throw strstrm.str();
    }   
  }  
}  

/*
 * Saves an individual of the current population to file
 * @param pInd individual number
 * @param pFilename
 */
void Evolution::saveIndiviual( int pInd, std::string pFilename ) {
  if( _doEvolution ) {
    writeProgram( (GA1DArrayGenome<unsigned int>&)_ga->population().individual(pInd), 
      USER_IND_DIR + pFilename + ".cg" );
    
    pFilename = USER_IND_DIR + pFilename + ".ind";
    ofstream indfile( pFilename.c_str(), ios::out );
    if( !indfile.is_open() ) throw ERROR_WRITE_FILE + pFilename;
    _ga->population().individual(pInd).write( indfile );
    indfile.close();
  }  
}  

/*
 * Loads an individual of the current population from file
 * @param pInd individual number
 * @param pFilename
 */
void Evolution::loadIndividual( int pInd, std::string pFilename ) {
  if( _doEvolution ) {
    pFilename = USER_IND_DIR + pFilename + ".ind";
    ifstream indfile( pFilename.c_str(), ios::in );
    if( !indfile.is_open() ) {
      throw ERROR_READ_FILE + pFilename;
    }  
    std::vector<unsigned int> ind;
    int a;
    while( !indfile.eof() ) {
      indfile>>a;
      ind.push_back( a );
    }
    indfile.close();
    //DEBUG: remove last element because it's always read twice (???)
    ind.pop_back();
    //END DEBUG
    std::ostringstream strstrm;
    if( ind.size() == ((GA1DArrayGenome<unsigned int>&)
      _ga->population().individual(pInd)).length() ) {
      for( a=0; a<ind.size(); a++ ) {
        ((GA1DArrayGenome<unsigned int>&)
          _ga->population().individual(pInd)).gene( a, ind[a] );
      }
      strstrm<<SHADER_DIR+SHADER_NAME<<pInd<<".cg";
      writeProgram( (GA1DArrayGenome<unsigned int>&)_ga->population().individual(pInd), 
        strstrm.str() );
    }    
    else {
      strstrm<<"Indsize does not match the current length setting ("<<
        ind.size()<<"<->"<<((GA1DArrayGenome<unsigned int>&)
        _ga->population().individual(0)).length()<<")";
      throw strstrm.str();
    } 
  }  
}  

/**
 * @return current vertex shader filename
 */  
std::string Evolution::getVertexShader( int pInd ) {
  if( _vertexShaderFile == "[EVOLVE]" ) {
    std::ostringstream strstrm;
    strstrm<<SHADER_DIR+SHADER_NAME<<pInd<<".cg";
    return( strstrm.str() );
  }
  else {
    return _vertexShaderFile;
  }
}     

/**
 * @return current pixel shader filename
 */  
std::string Evolution::getPixelShader( int pInd ) {
  if(  _pixelShaderFile == "[EVOLVE]" ) {
    std::ostringstream strstrm;
    strstrm<<SHADER_DIR+SHADER_NAME<<pInd<<".cg";
    return( strstrm.str() );
  }
  else {
    return _pixelShaderFile;
  }
} 
