#include "Assets.h"
#include "Easing.h"
#include "Objects.h"
#include "Utilities.h"
#include <iostream>


//CLASS GameObject

GameObject::GameObject(GridPos gridPos, std::string spriteFileName, Size size)
{
	this->mesh = Assets::createMesh(size);
	this->sprite = Assets::loadSprite(spriteFileName);
	resetValues(gridPos);
}

void GameObject::resetValues(GridPos gridPos) {
	this->gridPos = gridPos;
	this->screenPos = { gridPos.x * GRID_SIZE,gridPos.y * GRID_SIZE };
}

void GameObject::render() {
	AEGfxSetRenderMode(AE_GFX_RM_TEXTURE);
	AEGfxSetPosition(screenPos.x, screenPos.y + screenOffsetY);
	// No tint
	AEGfxSetTintColor(1.0f, 1.0f, 1.0f, 1.0f);
	// Set texture
	if (sprite != nullptr) {
		AEGfxTextureSet(sprite, 0.0f, 0.0f);	
		// Drawing the mesh (list of triangles)
		AEGfxSetTransparency(1.0f);
		AEGfxMeshDraw(mesh, AE_GFX_MDM_TRIANGLES);
	}
	else {
		std::cerr << "no sprite detected\n";
	}

}

void GameObject::changeSprite(float objU, float objV) {
	this->spriteOffsetU=objU;
	this->spriteOffsetV = objV;
}

//CLASS CharacterObject : GameObject
CharacterObject::CharacterObject(
	GridPos gridPos,
	std::string spriteFileName,
	Size size,
	const int health
) : GameObject(gridPos, spriteFileName, size)
{
	targetGridPos.x = gridPos.x;
	targetGridPos.y = gridPos.y;
	this->health = health;
}

void CharacterObject::resetValues(
	GridPos gridPos, 
	const int health
)
{
	GameObject::resetValues(gridPos);
	targetGridPos.x = gridPos.x;
	targetGridPos.y = gridPos.y;
	this->health = health;
}


void CharacterObject::takeDamage(const int damage) {
	health -= damage;
	if (health <= 0) {
		alive = false;
	}
}

void CharacterObject::setMove(int moveX, int moveY, Level& level)
{
	GridPos newTarget{ gridPos.x + moveX , gridPos.y + moveY };
	if (level.isInBounds(newTarget) && level.occupyTile(newTarget,this)) {
		level.emptyTile(gridPos);
		targetGridPos = newTarget;
	}
}

void CharacterObject::interpolateMove(float percentage) {
	if (gridPos.x == targetGridPos.x && gridPos.y == targetGridPos.y)
		return;

	if (isWithinFloatPrecision(screenPos.x, targetGridPos.x * GRID_SIZE, GRID_SIZE * 0.01f))
		screenPos.x = (gridPos.x = targetGridPos.x) * GRID_SIZE;
	else
		screenPos.x = EaseOutQuint(gridPos.x * GRID_SIZE, targetGridPos.x * GRID_SIZE, percentage);

	if (isWithinFloatPrecision(screenPos.y, targetGridPos.y * GRID_SIZE, GRID_SIZE * 0.01f))
		screenPos.y = (gridPos.y = targetGridPos.y) * GRID_SIZE;
	else
		screenPos.y = EaseOutQuint(gridPos.y * GRID_SIZE, targetGridPos.y * GRID_SIZE, percentage);
}


//CLASS CardObject : GameObject

CardObject::CardObject(
	GridPos gridPos,
	std::string spriteFileName,
	Size size
) : GameObject(gridPos, spriteFileName, size)
{
	targetGridPos.x = gridPos.x;
	targetGridPos.y = gridPos.y;

}

void CardObject::resetValues(
	GridPos gridPos
)
{
	GameObject::resetValues(gridPos);
	targetGridPos.x = gridPos.x;
	targetGridPos.y = gridPos.y;
	
}
int CharacterObject::getHealth() {
	return health;
}
