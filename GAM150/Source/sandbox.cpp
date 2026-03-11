#include "sandbox.h"

//void renderDetectionTiles(AEGfxVertexList* mesh, AEGfxTexture *tileTexture, Level* currentLevel) {
//	AEGfxSetRenderMode(AE_GFX_RM_TEXTURE);
//	for (gridIndex col = 0; col < currentLevel->gridsCols; col++)
//	{
//		for (gridIndex row = 0; row < currentLevel->gridsRows; row++)
//		{
//			if (currentLevel->grid[row][col].detection)
//			{
//				// Set position for object 2
//				AEGfxSetPosition(col * GRID_SIZE, ((int)(currentLevel->gridsRows - row)) * GRID_SIZE);
//				// No tint
//				AEGfxSetTintColor(1.0f, 0.0f, 0.0f, 1.0f);
//				// Drawing the mesh (list of triangles)
//				AEGfxTextureSet(tileTexture, 0, 0);
//				AEGfxSetTransparency(1.0f);
//				AEGfxMeshDraw(mesh, AE_GFX_MDM_TRIANGLES);
//				if (currentLevel->grid[row][col].occupiedObj != nullptr)
//					currentLevel->grid[row][col].occupiedObj->render();
//			}
//		}
//	}
//}

