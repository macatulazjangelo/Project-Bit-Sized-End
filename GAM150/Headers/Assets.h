#ifndef ASSETS_HEADER
#define ASSETS_HEADER

#include "AEEngine.h"
#include "Types.h"
#include <string>

using Mesh = struct {
	AEGfxVertexList* quad;
	Size size;
};

using Sprite = struct {
	AEGfxTexture* texture;
	std::string spriteFileName;
};

using Font = struct {
	s8 font;
	std::string fontFileName;
};

namespace Assets {
	AEGfxVertexList* createMesh(Size size);
	AEGfxTexture* loadSprite(std::string spriteFileName);
	s8 loadFont(std::string fontFileName);
	void destroyMeshes();
	void unloadSprites();
	void unloadFonts();
}

namespace Audio {}


#endif // !ASSETS_HEADER