#pragma once

#ifndef MAP_HEADER
#define MAP_HEADER
#include <vector>
#include <string>
#include "Types.h"
#include "Enemy.h"
#include "Objects.h"
#include "AEEngine.h"

class Tile {
	public:
		GameObject* occupiedObj = nullptr;
		bool enabled = false;
		bool detection = false;
};

class Level {
	public:
		std::vector<enemy*> enemyPtrs;
		GridPos initialize(std::string levelFileName);

		/*!*****************************************************************************
		Assigns a new object at the tile of given coordinate.
		@param gridPos with x and y to assign a new object to.
		@param newObj GameObject that will be assigned to the tile.
		@return true if there is no existing object on the tile of given coords 
		and the new object was able to be assigned. If not, false.
		*******************************************************************************/
		bool occupyTile(GridPos gridPos, GameObject* newObj);

		/*!*****************************************************************************
		Removes any assigned object at the tile of given coordinate by assigning a
		nullptr to it.
		@param gridPos with x and y to remove the occupied object from.
		@return nothing.
		*******************************************************************************/
		void emptyTile(GridPos gridPos);

		/*!*****************************************************************************
		Renders all the tiles that are enabled and with objects on them like walls,
		players,etc.
		@param gridMesh that each tile will use to be rendered.
		@return nothing.
		*******************************************************************************/
		void renderMap();

		/*!*****************************************************************************
		Renders all the objects on the grid, should be called after renderMap for
		floor tiles to be rendered underneath.
		@return nothing
		*******************************************************************************/
		void renderObjects();

		/*!*****************************************************************************
		Checks if a coordinate is within the bounds of the grid.
		@param gridPos
			The GridPos with x and y to check with bounds of the grid.
		@return true if the coordinates given are within the bounds of the 2D array
			grids. False if coordinates are out of bounds.
		*******************************************************************************/
		bool isInBounds(GridPos gridPos);
		
		/*!*****************************************************************************
		Set a the detection flag of a specified tile
		@param gridPos
			The GridPos of the tile
		@param flag
			Value of the flag to set
		@return void
		*******************************************************************************/
		void setDetection(GridPos gridPos, bool flag);

		/*!*****************************************************************************
		Gets the value of the detection flag of a specified tile
		@param gridPos
			The GridPos of the tile to get from
		@return the bool value of the detection flag
		*******************************************************************************/
		bool getDetection(GridPos gridPos);

		/*!*****************************************************************************
		Reset a Level's tile flags
		@return void
		*******************************************************************************/
		void resetDetectionFlags();

		int rows();
		int columns();


	private:
		int gridsRows = 0;
		int gridsCols = 0;
		Tile** grid = nullptr;
		AEGfxTexture* tileTexture;
		AEGfxVertexList* tileMesh;
};

//Not used for anything yet
class Arena : public Level {
	public:
		std::vector<GridPos> dangerTiles;
};
#endif // !MAP_HEADER