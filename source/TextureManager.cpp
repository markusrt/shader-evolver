/** @class TextureManager
 *  @brief Manages the used Textures ;)
 *
 * A texture manager for loading of textures and cube maps
 *
 * Credits go to Christopher.Smith@Trinity.edu (www.cs.trinity.edu/~csmith8)
 * who published a tutorial on this theme on Gamedev.net
 * http://www.gamedev.net/reference/articles/article1439.asp
 * Some changes I made ended up to the worse I think... :)
 *
 * @author Markus Reinhardt, m.reinhardt@bitmap-friends.de
 * @warning SINGLETON CLASS
 * @version 1.1
 * @date    june 2004
 */
#include <string>
#include <cstdio>
#include <cctype>
#include <algorithm>
#include <sstream>

#include <iostream>

#include "TextureManager.h"
#include "Ltga.h"
#include "Logger.h"

TextureManager* TextureManager::_singleton = 0;

TextureManager::TextureManager() {
}

TextureManager::~TextureManager( ) {
}

TextureManager& TextureManager::getSingleton( ) {
	if( !_singleton ) {
		_singleton = new TextureManager;
		initialize( );
	}
	return *_singleton;
}

void TextureManager::initialize( ) {
	LOGGER.info("TEXMAN", "Texture Manager Initialized!");
}

void TextureManager::destroy() {
	if( _singleton ) {
		_singleton->_texIds.clear();
		delete _singleton;
		_singleton = 0;
	}
}

int TextureManager::loadTexture( const std::string pFilename, int pTexId ) {
	LTGA tga;
  bool error = false;
  std::string filename = pFilename;
  
  LOGGER.info("TEXMAN", "loading texture... " + pFilename);
  
	GLenum type = 0;

	transform( filename.begin(), filename.end(), filename.begin(), tolower );
	if( filename.find( "tga", filename.size()-3) < filename.size() ) {
 	  if( tga.LoadFromFile( pFilename ) ) { 
      switch( tga.GetImageType() ) {
        case itRGB:
          type = GL_RGB;
        break;
        case itRGBA:
          type = GL_RGBA;
        break;
        case itGreyscale:
          type = GL_LUMINANCE;
        break;
        default:
          error = true;
          LOGGER.error( "TEXMAN", "texture image type undefined" );
        break;
      }
    }
    else {
      error = true;
      LOGGER.error("TEXMAN", "texture file corrupted" );
    }
	}
	else {
	  error = true; 
    LOGGER.error("TEXMAN", "unable to load texture file extension... " +
      pFilename.substr( pFilename.size()-3, pFilename.size() ) );
	}
  if( !error ) {
  	
    //int newTexId = getNewTextureID( pTexId );
    glBindTexture(  GL_TEXTURE_2D, pTexId );
  
  	glTexParameteri( GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST );
  	glTexParameteri( GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST );
  
  	glTexParameteri( GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP );
  	glTexParameteri( GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP );
    
//    glTexImage2D (GL_TEXTURE_2D,  0, tga.GetPixelDepth()/8, tga.GetImageWidth(),
//      tga.GetImageHeight(), 0, GL_RGB, GL_UNSIGNED_BYTE, tga.GetPixels() );
  	gluBuild2DMipmaps( GL_TEXTURE_2D, tga.GetPixelDepth()/8, tga.GetImageWidth(), 
      tga.GetImageHeight(), GL_RGB, GL_UNSIGNED_BYTE, tga.GetPixels() );
  
  	LOGGER.info("TEXMAN", "loaded texture " + pFilename);
    
    return pTexId;	  
  }	
  else {
    return -1;
  }
}


void TextureManager::freeTexture( int pId ) {
	int index = -1;
	std::vector<int>::iterator i = 
    find( _singleton->_texIds.begin(), _singleton->_texIds.end(), pId );
	if( i != _singleton->_texIds.end() ) {
		unsigned int glId =(unsigned int)pId;
		glDeleteTextures(  1, &glId );
		*i = -1;
	}
}

void TextureManager::freeAll( ) {
	std::vector<unsigned int> glIds( _singleton->_texIds.size() );
	std::vector<int>::iterator i = _singleton->_texIds.begin();
  int a=0;
  do {
  	if( *i != -1 ) {
			glIds[ a ] = *i;
			a++;
		}
	}while( ++i<_singleton->_texIds.end() );

	glDeleteTextures( _singleton->_texIds.size(), &glIds[0] );

	glIds.clear();
	_singleton->_texIds.clear();
}

int TextureManager::getNewTextureID( int pPossTexId ) {
	std::vector<int>::iterator i;
  if(  pPossTexId != -1 ) {
    i = find( _singleton->_texIds.begin(), _singleton->_texIds.end(), pPossTexId );
		if( i != _singleton->_texIds.end() ) {
 		  freeTexture( pPossTexId );
	  }
	}
	int newTexId;
	if( pPossTexId == -1 ) {
		unsigned int glId;	
		glGenTextures(  1, &glId );
		newTexId = (int)glId;
	}
	else
		newTexId = pPossTexId;
	
	int index = 0;
	i = find( _singleton->_texIds.begin(), _singleton->_texIds.end(), -1 );
  if( i == _singleton->_texIds.end() ) {
    _singleton->_texIds.push_back( newTexId );
  } 
	else
		*i = newTexId;
	return newTexId;
}

bool TextureManager::checkSize(  int pDimension ) {
	int i = 1;
	while(  i < pDimension ) {
		i <<= 1;
		if(  i == pDimension )
			return true;
	}
	return false;
}

int	TextureManager::getNumTextures( ) {
	return _singleton->_texIds.size();
}

int TextureManager::getTexID( int pIndex ) {
	if(  pIndex >= 0 && pIndex < _singleton->_texIds.size() )
		return _singleton->_texIds[ pIndex ];
	return 0;
}

bool TextureManager::isCubeMappingSupported() {
  return (strstr((const char*)glGetString(GL_EXTENSIONS),
	  "GL_ARB_texture_cube_map") != NULL);
}

GLuint TextureManager::loadCubeMap( const std::string pFilename, GLuint pTexId ) {
	LTGA tga;
  bool error = false;
  std::string filename = pFilename;
  static const std::string names[6] = { "right", "left",  "top", "bottom",  "front", "back"  };
  static const GLenum targets[6] = { 
    GL_TEXTURE_CUBE_MAP_POSITIVE_X_ARB,
    GL_TEXTURE_CUBE_MAP_NEGATIVE_X_ARB,
    GL_TEXTURE_CUBE_MAP_POSITIVE_Y_ARB,
    GL_TEXTURE_CUBE_MAP_NEGATIVE_Y_ARB,
    GL_TEXTURE_CUBE_MAP_POSITIVE_Z_ARB,
    GL_TEXTURE_CUBE_MAP_NEGATIVE_Z_ARB
  };
  
	glEnable(GL_TEXTURE_CUBE_MAP_ARB);
	glGenTextures( 1, &pTexId );
	glBindTexture(GL_TEXTURE_CUBE_MAP_ARB,pTexId);
  glTexParameteri(GL_TEXTURE_CUBE_MAP_ARB, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
  glTexParameteri(GL_TEXTURE_CUBE_MAP_ARB, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
  
  for( int map=0; map<6; map++ ) {
    std::string fnCopy = filename;
    int prozSpos = fnCopy.find( "%s" );
    fnCopy.replace( prozSpos, 2, names[ map ] );
    
    LOGGER.info("TEXMAN", "loading cubemap texture... " + fnCopy );
    
  	GLenum type = 0;
  
  	transform( fnCopy.begin(), fnCopy.end(), fnCopy.begin(), tolower );
  	if( fnCopy.find( "tga", fnCopy.size()-3) < fnCopy.size() ) {
   	  if( tga.LoadFromFile( fnCopy ) ) { 
        switch( tga.GetImageType() ) {
          case itRGB:
            type = GL_RGB;
          break;
          case itRGBA:
            type = GL_RGBA;
          break;
          case itGreyscale:
            type = GL_LUMINANCE;
          break;
          default:
            error = true;
            LOGGER.error("TEXMAN", "texture image type undefined" );
          break;
        }
      }
      else {
        error = true;
        LOGGER.error("TEXMAN", "texture file corrupted" );
      }
  	}
  	else {
  	  error = true; 
      LOGGER.error("TEXMAN", "unable to load texture file extension... " +
        fnCopy.substr( fnCopy.size()-3, fnCopy.size() ) );
  	}
    if( !error ) {
  	  glTexImage2D ( targets[ map ],  0, tga.GetPixelDepth()/8, tga.GetImageWidth(),
        tga.GetImageHeight(), 0, GL_RGB, GL_UNSIGNED_BYTE, tga.GetPixels() );
    	
    	LOGGER.info("TEXMAN", "loaded cubemap texture " + pFilename );
    }	
    else {
      return 0;
    }
  }
  glDisable(GL_TEXTURE_CUBE_MAP_ARB);
  return pTexId;	  
}
 
void TextureManager::enableCubeMapping( GLuint mode ) {
  glEnable(GL_TEXTURE_CUBE_MAP_ARB);
  if( mode == 0 ) {
    glTexGeni(GL_S, GL_TEXTURE_GEN_MODE, GL_REFLECTION_MAP_ARB);
    glTexGeni(GL_T, GL_TEXTURE_GEN_MODE, GL_REFLECTION_MAP_ARB);
    glTexGeni(GL_R, GL_TEXTURE_GEN_MODE, GL_REFLECTION_MAP_ARB);
  }
  else if( mode == 1 ) {
    glTexGeni(GL_S, GL_TEXTURE_GEN_MODE, GL_NORMAL_MAP_ARB);
    glTexGeni(GL_T, GL_TEXTURE_GEN_MODE, GL_NORMAL_MAP_ARB);
    glTexGeni(GL_R, GL_TEXTURE_GEN_MODE, GL_NORMAL_MAP_ARB);
  }
  glEnable(GL_TEXTURE_GEN_S);
  glEnable(GL_TEXTURE_GEN_T);
  glEnable(GL_TEXTURE_GEN_R);
}

void TextureManager::disableCubeMapping() {
  glDisable(GL_TEXTURE_GEN_S);
  glDisable(GL_TEXTURE_GEN_T);
  glDisable(GL_TEXTURE_GEN_R);
  glDisable(GL_TEXTURE_CUBE_MAP_ARB);
}

