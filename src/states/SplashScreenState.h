#pragma once

#include "../platform/CHGamePlatform.h"
#include "../utils/Enums.h"

class SplashScreenState {

	private:
		uint8_t buttonCounter = 0;

	public:
		void activate();
		GameStateType update(GameStateType currentState);
		void render();

};
