#include <iostream>
#include <fstream>
#include "Map.h"
#include "Assets.h"

#define WALL 'X'
#define FLOOR 'O'
#define START 'S'
#define CAMPFIRE 'C'
#define EVENT 'E'
#define CHEST 'L'
#define GOLEM 'G'
#define WATCHER 'W'
#define CHAD 'B'

GridPos Level::initialize(std::string levelFileName) {
	using namespace std;
	GridPos startPos{ 0,0 };
	this->tileMesh = Assets::createMesh({ GRID_SIZE,GRID_SIZE });
	this->tileTexture = Assets::loadSprite("tile");
	gridsRows = 0;
	gridsCols = 0;
	string readText;
	ifstream levelTxtFile("Assets\\Levels\\" + levelFileName);
	if (!levelTxtFile) {
		cout << "Level file could not be found" << endl;
		return startPos;
	}
	readText.assign((istreambuf_iterator<char>(levelTxtFile)), (istreambuf_iterator<char>()));
	levelTxtFile.close();
	int colAmt = 0;
	for (char& ch : readText) {
		if (ch == '\n') {
			gridsRows++;
			if (colAmt > gridsCols)
				gridsCols = colAmt;
			colAmt = 0;
			continue;
		}
		colAmt++;
	}
	gridsRows++;
	grid = new Tile * [gridsRows];
	int offset = 0;
	for (int row = 0; row < gridsRows; row++)
	{
		grid[row] = new Tile[gridsCols];
		for (int col = 0; col <= gridsCols; col++)
		{
			Tile& tile = grid[row][col];
			int index = col + row * gridsCols + offset;
			char ch = readText[index];
			if (ch == '\n' || ch == '\0') {
				offset += col - gridsCols + 1;
				break;
			}
			else
			{
				switch (ch) {
				case FLOOR: {
					tile.enabled = true;
					break;
				}
				case WALL: {
					tile.enabled = true;
					GameObject* wall = new GameObject({ col, row }, "wall", { GRID_SIZE,GRID_SIZE * 1.5f });
					wall->screenOffsetY += GRID_SIZE / 4.f;
					occupyTile({ col, row }, wall);
					break;
				}
				case START: {
					tile.enabled = true;
					startPos = { col , row };
					break;
				}
				case CAMPFIRE: {
					tile.enabled = true;
					GameObject* campFire = new GameObject({ col, row }, "campfire", { GRID_SIZE,GRID_SIZE });
					campFire->screenOffsetY += GRID_SIZE / 4.f;
					occupyTile({ col, row }, campFire);
					break;
				}
				case GOLEM: {
					tile.enabled = true;
					std::cerr << "Enemy GridPos: " << col << '|' << row << std::endl;
					enemyPtrs.push_back(new enemy({ col, row }, golem, "player", { GRID_SIZE,GRID_SIZE }, *this));
					break;
				}
				case WATCHER: {
					tile.enabled = true;
					std::cerr << "Enemy GridPos: " << col << '|' << row << std::endl;
					enemyPtrs.push_back(new enemy({ col, row }, watcher, "player", { GRID_SIZE,GRID_SIZE }, *this));
					break;
				}
				case CHAD: {
					tile.enabled = true;
					std::cerr << "Enemy GridPos: " << col << '|' << row << std::endl;
					enemyPtrs.push_back(new enemy({ col, row }, chad, "player", { GRID_SIZE,GRID_SIZE }, *this));
				case EVENT: {
					tile.enabled = true;
					GameObject* eventObj = new GameObject({ col, row }, "event", { GRID_SIZE,GRID_SIZE });
					eventObj->screenOffsetY += GRID_SIZE / 4.f;
					occupyTile({ col, row }, eventObj);
					break;
				}
				case CHEST: {
					tile.enabled = true;
					GameObject* chest = new GameObject({ col, row }, "chest", { GRID_SIZE,GRID_SIZE });
					chest->screenOffsetY += GRID_SIZE / 4.f;
					occupyTile({ col, row }, chest);
					break;
				}
				}
				}
			}
		}
	}
	return startPos;
}

void Level::emptyTile(GridPos gridPos)
{
	grid[gridPos.y][gridPos.x].occupiedObj = nullptr;
}

void Level::renderMap() {
	AEGfxSetRenderMode(AE_GFX_RM_TEXTURE);
	for (int col = 0; col < gridsCols; col++)
	{
		for (int row = gridsRows - 1; row >= 0; row--)
		{
			if (grid[row][col].enabled)
			{
				
				AEGfxSetPosition(col * GRID_SIZE, row * GRID_SIZE);
				// Set position for object 2
				if (grid[row][col].detection == true) {
					AEGfxSetTintColor(1.0f, 0.0f, 0.0f, 1.0f);
				}
				else {
					// No tint
					AEGfxSetTintColor(1.0f, 1.0f, 1.0f, 1.0f);
				}
				// Drawing the mesh (list of triangles)
				AEGfxTextureSet(tileTexture, 0, 0);
				AEGfxSetTransparency(1.0f);
				AEGfxMeshDraw(tileMesh, AE_GFX_MDM_TRIANGLES);
				if (grid[row][col].occupiedObj != nullptr) {
					grid[row][col].occupiedObj->render();
				}
					

			} 
		 	
		}
	}

}

bool Level::occupyTile(GridPos gridPos, GameObject* newObj) {
	if (!grid[gridPos.y][gridPos.x].occupiedObj) {
		grid[gridPos.y][gridPos.x].occupiedObj = newObj;
		return true;
	}
	return false;
}

void Level::renderObjects() {
	AEGfxSetRenderMode(AE_GFX_RM_TEXTURE);
	for (int row = gridsRows - 1; row >= 0; row--)
	{
		for (int col = 0; col < gridsCols; col++)
		{
			if (grid[row][col].occupiedObj != nullptr)
				grid[row][col].occupiedObj->render();
		}
	}
}

bool Level::isInBounds(GridPos gridPos) {
	if (gridPos.x < 0 || gridPos.x >= gridsCols)
		return false;
	else if (gridPos.y < 0 || gridPos.y >= gridsRows)
		return false;
	return true;
}

void Level::setDetection(GridPos gridPos, bool flag) {
	grid[gridPos.y][gridPos.x].detection = flag;
}

bool Level::getDetection(GridPos gridPos) {
	return grid[gridPos.y][gridPos.x].detection;
}

void Level::resetDetectionFlags() {
	for (int row = gridsRows - 1; row >= 0; row--)
	{
		for (int col = 0; col < gridsCols; col++)
		{
			if (grid[row][col].detection) {
				grid[row][col].detection = false;
			}
		}
	}

}

int Level::rows() {
	return gridsRows;
}

int Level::columns() {
	return gridsCols;
}

