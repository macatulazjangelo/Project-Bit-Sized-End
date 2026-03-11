
#include "Assets.h"
#include "Graphics.h"
#include <vector>

namespace Assets {

	std::vector<Mesh> meshes = {};
	std::vector<Sprite> sprites = {};
	std::vector<Font> fonts = {};

	AEGfxVertexList* createMesh(Size size) {
		for (Mesh mesh : meshes)
			if (size.width == mesh.size.width && size.height == mesh.size.height)
				return mesh.quad;
		AEGfxVertexList* newQuad = Graphics::CreateRectangleMesh(size.width, size.height);
		meshes.push_back({newQuad, size});
		return newQuad;
	}

	AEGfxTexture* loadSprite(std::string spriteFileName) {
		if (!spriteFileName[0])
			return nullptr;
		for (Sprite sprite : sprites)
			if (spriteFileName.compare(sprite.spriteFileName) == 0)
				return sprite.texture;
		std::string filePath = "Assets\\Art\\" + spriteFileName + ".png";
		AEGfxTexture* newSprite = AEGfxTextureLoad(filePath.c_str());
		std::string errMsg = "Cannot load " + filePath;
		AE_ASSERT_MESG(newSprite, errMsg.c_str());
		sprites.push_back({ newSprite , spriteFileName });
		return newSprite;
	}

	s8 loadFont(std::string fontFileName) {
		if (!fontFileName[0])
			return 0;
		for (Font font : fonts)
			if (fontFileName.compare(font.fontFileName) == 0)
				return font.font;
		std::string filePath = "Assets\\Art\\Fonts\\" + fontFileName + ".ttf";
		s8 newFont = AEGfxCreateFont(filePath.c_str(),FONT_RESOLUTION);
		std::string errMsg = "Cannot load " + filePath;
		if (newFont == -1)
			AE_ASSERT_MESG(0,errMsg.c_str());
		fonts.push_back({ newFont , fontFileName });
		return newFont;
	}

	void destroyMeshes() {
		for (Mesh mesh : meshes)
			AEGfxMeshFree(mesh.quad);
		meshes.clear();
	}

	void unloadSprites() {
		for (Sprite sprite : sprites)
			AEGfxTextureUnload(sprite.texture);
		sprites.clear();
	}

	void unloadFonts() {
		for (Font font : fonts)
			AEGfxDestroyFont(font.font);
		fonts.clear();
	}
}

namespace Audio {}
