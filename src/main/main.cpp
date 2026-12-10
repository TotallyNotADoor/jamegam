#include "nicetea.h"

#if defined(__EMSCRIPTEN__)
#include <emscripten/emscripten.h>
#endif

int main() {
	InitWindow(1280, 720, "game ig");
	SetExitKey(KEY_NULL);

	const float FIXED_DT = 1.0f / 60.0f;
	float accumulator = 0.0f;

	//Variables

	auto MainLoop = [&]() {

	};
	auto MainLoopWithDT = [&]() {
		float frameTime = GetFrameTime();
		if (frameTime > 0.25f) frameTime = 0.25f;
		accumulator += frameTime;

		while (accumulator >= FIXED_DT) {
			MainLoop();
			accumulator -= FIXED_DT;
		}

		//Math

		//Draw calls
		BeginDrawing();
		ClearBackground({ 24, 24, 37, 255 });
		DrawText("game ig", 540, 340, 50, RAYWHITE);
		EndDrawing();
	};

	#if defined(__EMSCRIPTEN__)

	auto trampoline = [](void* arg) {
		auto* fn = static_cast<decltype(MainLoopWithDT)*>(arg);
		(*fn)();
	};
	emscripten_set_main_loop_arg(trampoline, &MainLoopWithDT, 60, true);

	#else

	SetTargetFPS(60);
	while (!WindowShouldClose()) {
		MainLoopWithDT();
	}

	#endif

	CloseWindow();
	return 0;
}
