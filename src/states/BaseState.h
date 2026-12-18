#pragma once

#include "../platform/CHGamePlatform.h"
#include "../utils/Enums.h"
#include "../utils/Structs.h"
#include "../utils/Constants.h"

class BaseState {

    protected:

		void updateStarField(uint8_t speed);
		void initStarField();

		// The stars, in the play area (the scale: rows 0 - 112), or down the
		// whole screen for the title and high scores.
		void renderStarField(uint8_t speed, bool wholeScreen = false);

		void playSFX(SoundEffect effect);
		
	protected:
   
		int16_t stars[STAR_COUNT];
		
};
