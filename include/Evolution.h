#ifndef _EVOLUTION_H
#define _EVOLUTION_H

/**
 * This is a reference to the singleton object
 */
#define EVOLUTION	Evolution::getSingleton()

/** @class Evolution
 *  @brief Evolove vertex- and pixelshader programs
 *
 * Copyright (c) 2004, Markus Reinhardt -- Evolution.h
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
 * @version 1.2
 * @date    june 2004
 */
#include <vector>

#include "GA/GASimpleGA.h"
#include "GA/GA1DArrayGenome.h"

enum ProgramCreationMethod { ARG_COUNT, MAX_ARG_COUNT };

class Evolution {
  static Evolution* _singleton;
  GASimpleGA* _ga;
  unsigned _seed;
  std::string _vertexShaderFile, _pixelShaderFile, _selectionMethod,
    _shaderConfigDir;
  ProgramCreationMethod _programCreation;
  bool _doEvolution;
  
 public:
	Evolution();
	static Evolution& getSingleton();
  void setFitness( std::vector<int> pFitness );
  void evolve();
  int getPopSize() const;
  void toggleProgramCreation();
  void writePrograms();
  void savePopulation( std::string pFilename );
  void loadPopulation( std::string pFilename );
  void saveIndiviual( int pInd, std::string pFilename );
  void loadIndividual( int pInd, std::string pFilename );

  std::string getVertexShader( int pInd );
  std::string getPixelShader( int pInd );
  
 private:
  void writePrograms( GAPopulation& pPop );
  void writeProgram( GA1DArrayGenome<unsigned int> &pGenome, std::string pFilename );
 
};

#endif
