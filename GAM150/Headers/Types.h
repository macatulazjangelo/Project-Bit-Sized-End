#ifndef TYPES_HEADER

#define TYPES_HEADER

const int FONT_RESOLUTION = 128;

enum class H_Alignment {
	left,
	center,
	right
};

enum class V_Alignment {
	top,
	center,
	bottom
};

struct Size {
	float width;
	float height;
};

struct GridPos {
	int x;
	int y;
};

struct Position {
	float x;
	float y;
};

class GameObject;
class Level;
class Tile;

struct enemy;


#endif // !TYPES_HEADER

