#include "UI.h"
#include "Graphics.h"
#include "Assets.h"
#include <iostream>

extern const int FONT_RESOLUTION;

InterfaceItem::InterfaceItem(
	H_Alignment hAlignment,
	V_Alignment vAlignment
) {
	this->vAlignment = vAlignment;
	this->hAlignment = hAlignment;
	pos = { 0,0 };
}

InterfaceItem::~InterfaceItem() { std::cout << "~InterfaceItem()\n"; }
void InterfaceItem::setPosition(Position pos) { this->pos = pos; std::cout << "InterfaceItem::setPosition()\n"; }
void InterfaceItem::render() { std::cout << "InterfaceItem::render()\n"; }

void InterfaceItem::AlphaPercent(float percent) { alphaPercent = percent; }
float InterfaceItem::AlphaPercent() const{ return alphaPercent; }

SpriteItem::SpriteItem(
	Position pos,
	Size size,
	std::string spriteFileName,
	H_Alignment hAlignment,
	V_Alignment vAlignment
) : InterfaceItem::InterfaceItem{hAlignment, vAlignment}{
	if (spriteFileName[0])
		this->sprite = Assets::loadSprite(spriteFileName);
	this->size = size;
	this->mesh = Assets::createMesh(size);
	setPosition(pos);
}

SpriteItem::SpriteItem(
	Position pos,
	Size size,
	std::string spriteFileName,
	V_Alignment vAlignment,
	H_Alignment hAlignment
) : SpriteItem::SpriteItem{pos,size,spriteFileName,hAlignment,vAlignment} {}

SpriteItem::~SpriteItem() {}

void SpriteItem::setPosition(Position pos) {
	std::cout << "SpriteItem::setPosition()\n";
	Position newPos = pos;
	switch (hAlignment)
	{
	case H_Alignment::left:
	{
		newPos.x += this->size.width / 2.f;
		break;
	}
	case H_Alignment::right:
	{
		newPos.x -= this->size.width/ 2.f;
		break;
	}
	default:
	{
		break;
	}
	}
	switch (vAlignment)
	{
	case V_Alignment::top:
	{
		newPos.y -= this->size.height / 2.f;
		break;
	}
	case V_Alignment::bottom:
	{
		newPos.y += this->size.height / 2.f;
		break;
	}
	default:
	{
		break;
	}
	}
	this->pos = newPos;
}

void SpriteItem::render() {
	std::cout << "SpriteItem::render()\n";
	if (sprite) {
		AEGfxSetRenderMode(AE_GFX_RM_TEXTURE);
		AEGfxTextureSet(sprite, 0.0f, 0.0f);
	}
	else {
		AEGfxSetRenderMode(AE_GFX_RM_COLOR);
	}
	AEGfxSetTransparency(alphaPercent);
	AEGfxSetTintColor(1.0f, 1.0f, 1.0f, 1.0f);
	Position camPos{};
	AEGfxGetCamPosition(&camPos.x, &camPos.y);
	AEGfxSetPosition(pos.x + camPos.x, pos.y + camPos.y);
	AEGfxMeshDraw(mesh, AE_GFX_MDM_TRIANGLES);
	AEGfxSetRenderMode(AE_GFX_RM_NONE);
}



//TextItem::TextItem(
//	Position pos,
//	float size,
//	s8 font,
//	H_Alignment hAlignment,
//	V_Alignment vAlignment
//) : InterfaceItem::InterfaceItem(hAlignment,vAlignment){
//	this->font = font;
//	this->size = size;
//	setPosition(pos);
//}
//
//TextItem::TextItem(
//	Position pos,
//	float size,
//	s8 font,
//	V_Alignment vAlignment,
//	H_Alignment hAlignment
//) : TextItem::TextItem(pos, size, font, hAlignment, vAlignment){}
//
//void TextItem::setPosition(Position pos) {
//	std::cout << "TextItem::setPosition()\n";
//	Position newPos = pos;
//	std::cout << pos.x << std::endl;
//	newPos.x = pos.x / (AEGetWindowWidth() / 2.f);
//	newPos.y = pos.y / (AEGetWindowHeight() / 2.f);
//	switch (vAlignment)
//	{
//		case V_Alignment::center:
//		{
//			newPos.y -=  size * FONT_RESOLUTION / AEGetWindowHeight() * 0.75f;
//			break;
//		}
//		case V_Alignment::top:
//		{
//			newPos.y -= size * FONT_RESOLUTION / AEGetWindowHeight() * 1.5f;
//			break;
//		}
//		default:
//		{
//			break;
//		}
//	}
//	this->pos = newPos;
//}
//
//void TextItem::setContent(const std::string& content) {
//	this->content = content;
//}
//
//TextItem::~TextItem() { std::cout << "~TextItem()\n"; }
//
//void TextItem::render() {
//	std::cout << "TextItem::render()\n";
//	float posX = pos.x;
//	switch (hAlignment)
//	{
//		case H_Alignment::center:
//		{
//			posX -= size * FONT_RESOLUTION * content.size() * 0.8f / AEGetWindowWidth() * 0.75f;
//			break;
//		}
//		case H_Alignment::right:
//		{
//			posX -= size * FONT_RESOLUTION * content.size() * 0.8f / AEGetWindowWidth() * 1.5f;
//			break;
//		}
//		default:
//		{
//			break;
//		}
//	}
//	AEGfxSetRenderMode(AE_GFX_RM_TEXTURE);
//	std::cout << alphaPercent << std::endl;
//	AEGfxPrint(font, content.c_str(), posX, pos.y, size, alphaPercent, alphaPercent, alphaPercent);
//	AEGfxSetRenderMode(AE_GFX_RM_NONE);
//}