#pragma once
#include "nicetea.h"
#include "utils.h"
#include "player.h"

using namespace std;

class Anchor : public LevelObject, public LevelSprite {
	public:
		float Range = 0.0f;
		Color RangeColor = WHITE;

		Anchor();
		Anchor(Texture2D texture, Vector2 position, float range = 100.0f, Color range_color = RAYWHITE, bool active = true);
		Anchor(Texture2D texture, Vector2 position, Rectangle atlas_rect, float range = 100.0f, Color range_color = RAYWHITE, bool active = true);

		void Update() override;
		void Draw(const Camera2D &camera) const override;
};

class Sign : public LevelObject, public LevelSprite{
	public:
		float Range;
		string Text;

		void Update() override;
		void Draw(const Camera2D &camera) const override;
};
