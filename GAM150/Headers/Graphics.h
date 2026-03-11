#ifndef GRAPHICS_HEADER

#define GRAPHICS_HEADER

#include "AEEngine.h"

namespace Graphics {
	
	static AEGfxVertexList* CreateRectangleMesh(float width,float height) {
		AEGfxMeshStart();
		AEGfxTriAdd(
			-width / 2.f, -height / 2.f, 0x00FF00FF, 0.0f, 1.0f,
			width / 2.f, -height / 2.f, 0x00FFFF00, 1.0f, 1.0f,
			-width / 2.f, height / 2.f, 0x0000FFFF, 0.0f, 0.0f);

		AEGfxTriAdd(
			width / 2.f, -height / 2.f, 0x00FFFFFF, 1.0f, 1.0f,
			width / 2.f, height / 2.f, 0x00FFFFFF, 1.0f, 0.0f,
			-width / 2.f, height / 2.f, 0x00FFFFFF, 0.0f, 0.0f);
		return AEGfxMeshEnd();
	};
}


#endif // !GRAPHICS_HEADER
