#ifndef TEXTURE_MANAGER_H
#define TEXTURE_MANAGER_H
		
#define TEXMANAGER	TextureManager::getSingleton()
#define DESTROY_TEXMANAGER	TextureManager::destroy();

#include <vector>
#include <string>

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
#include <GL/glut.h>
#include <GL/glext.h>

class TextureManager {
	static TextureManager *_singleton;
	std::vector<int> _texIds;
 
 public :
	TextureManager();
	~TextureManager();
	static TextureManager& getSingleton();
  static void destroy();
  int loadTexture( const std::string pFilename, int pTexId = -1 );
	void freeTexture( int pId );
	void freeAll();
  int	getNumTextures();
  int getAvailableSpace();
  int getTexID( int nIndex );
  bool isCubeMappingSupported();
  GLuint loadCubeMap( const std::string pFilename, GLuint pTexId );
  void enableCubeMapping( GLuint mode );
  void disableCubeMapping();
  
 private :
	static void initialize();
	int getNewTextureID( int pPossTexId );
	bool checkSize( int pDimension );

};
#endif
