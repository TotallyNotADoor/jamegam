#include "objects.h"

/******** Anchor ********/
void Anchor::Draw(const Camera2D &camera) const {
	if(IsTextureValid(Texture)) {
		AtlasSprite::Draw(camera);
	}
	if(IsRectVisibleOnScreen({Position.x - Range, Position.y - Range, Range * 2.0f, Range * 2.0f}, camera)) {
		DrawCircleLinesV(Position, Range, RangeColor);
	}
}
