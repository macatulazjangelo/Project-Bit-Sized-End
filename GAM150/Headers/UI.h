#ifndef UI_HEADER

#define UI_HEADER

#include "Types.h"
#include "AEEngine.h"
#include <string>

class InterfaceItem {
public:
	InterfaceItem() = delete;
	virtual void render();
	virtual void setPosition(Position pos);
	virtual ~InterfaceItem();

	void AlphaPercent(float percent);
	float AlphaPercent () const;
protected:
	InterfaceItem(
		H_Alignment hAlignment = H_Alignment::left,
		V_Alignment vAlignment = V_Alignment::top
	);
	Position pos;
	H_Alignment hAlignment;
	V_Alignment vAlignment;
	float alphaPercent = 1;
};

class SpriteItem : public InterfaceItem {
public:
	SpriteItem(
		Position pos,
		Size size,
		std::string spriteFileName,
		H_Alignment hAlignment = H_Alignment::left,
		V_Alignment vAlignment = V_Alignment::top
	);

	SpriteItem(
		Position pos,
		Size size,
		std::string spriteFileName,
		V_Alignment vAlignment,
		H_Alignment hAlignment = H_Alignment::left
	);

	~SpriteItem();

	void setPosition(Position pos);

	void render();
private:
	Size size;
	AEGfxTexture* sprite = nullptr;
	AEGfxVertexList* mesh = nullptr;
};


//class TextItem : public InterfaceItem {
//public:
//	TextItem(
//		Position pos,
//		float size,
//		s8 font,
//		H_Alignment hAlignment = H_Alignment::left,
//		V_Alignment vAlignment = V_Alignment::top
//	);
//
//	TextItem(
//		Position pos,
//		float size,
//		s8 font,
//		V_Alignment vAlignment,
//		H_Alignment hAlignment = H_Alignment::left
//	);
//
//	~TextItem();
//
//
//	void setPosition(Position pos);
//
//	void setContent(const std::string& content);
//
//	void render();
//
//private:
//	float size;
//	std::string content;
//	s8 font = 0;
//};

#endif // !UI_HEADER