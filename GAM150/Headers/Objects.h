#pragma once

#ifndef OBJECTS_HEADER
#define OBJECTS_HEADER

#include "Types.h"
#include "AEEngine.h"
#include "Map.h"
#include <utility>
#include <string>

#define GRID_SIZE 100.f
#define CHARACTER_Y_OFFSET GRID_SIZE/3.f
#define MOVE_COOLDOWN 0.3f

typedef enum {ObstacleLayer, PlayerLayer, EnemyLayer}Layer;

class GameObject{
	public:
		GameObject(GridPos gridPos, std::string spriteFileName, Size size);
		GridPos gridPos;
		Position screenPos;
		bool enabled;
		void render();
		AEGfxTexture* sprite = nullptr;

		void resetValues(GridPos gridPos);
		void changeSprite(float objx, float objy);
		float screenOffsetY = 0;
		float spriteOffsetU = 0;
		float spriteOffsetV = 0;
	protected:
		AEGfxVertexList* mesh;
};

class CharacterObject: public GameObject{
	public:
		CharacterObject(
			GridPos gridPos,
			std::string spriteFileName,
			Size size,
			const int health);
		bool alive = false;
		void takeDamage(const int damage);
		void setMove(int moveX, int moveY, Level& level);
		void interpolateMove(float percentage);

		void resetValues(
			GridPos gridPos,
			const int health
		);

		int getHealth();
		
	private:
		GridPos targetGridPos;
		int health = 0;
};
class CardObject : public GameObject {
public:
	CardObject(
		GridPos gridPos,
		std::string spriteFileName,
		Size size);

	void resetValues(
		GridPos gridPos
	);

private:
	GridPos targetGridPos;

};
#endif
