#pragma once
#include "nicetea.h"

using namespace std;

class PlayableCharacter : public PhysicsObject {
	public:
		bool CanGrapple;
		Vector2 GrapplePos;
};

inline PlayableCharacter Player;
