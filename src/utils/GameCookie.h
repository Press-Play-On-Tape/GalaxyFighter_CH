#pragma once

#include "../platform/CHGamePlatform.h"
#include "Constants.h"


// The original kept its high scores in a Pokitto cookie. On CHGame they are a
// save:: record in flash. saveCookie() only marks it changed: flush() writes
// it, between gfx_wait() and the flush (GalaxyFighter_CH.ino), so the game can
// call saveCookie() wherever the original did.
//
// The initials are letters of the high score font: 0 = '_' (not yet set),
// 1 - 26 = A - Z, 27 - 36 = 0 - 9, 37 = '.', 38 = ' '.

class GameCookie {

	public:

		static constexpr uint32_t Magic = save::magic("GlxF");
		static constexpr uint8_t Version = 1;

		uint8_t initialised;
		uint8_t initials[5][3] = { 1, 1, 1, 2, 2, 2, 3, 3, 3, 4, 4, 4, 5, 5, 5 };
		uint32_t score[5] = { 500, 400, 300, 200, 100 };
		uint32_t lastScore = 0;
		uint32_t lastScoreIndex = 0;

	private:

		static bool dirty;

	public:

		void initialise() {

			this->initialised = COOKIE_INITIALISED;

			this->score[0] = 500;
			this->score[1] = 400;
			this->score[2] = 300;
			this->score[3] = 200;
			this->score[4] = 100;

			for (uint8_t x = 0; x < 5; x++) {
				for (uint8_t y = 0; y < 3; y++) {
					this->initials[x][y] = x + 1;
				}
			}

			this->lastScore = 0;
			this->lastScoreIndex = NO_SCORE;
			this->saveCookie();

		}

		void load() {

			if (!save::load(Magic, Version, *this) || this->initialised != COOKIE_INITIALISED) {
				this->initialise();
			}
			else {
				dirty = false;
			}

			this->lastScoreIndex = NO_SCORE;		// a name left half entered is not asked for again

		}

		void saveCookie() {

			dirty = true;

		}

		void flush() {

			if (dirty) {
				save::store(Magic, Version, *this);
				dirty = false;
			}

		}

		uint32_t getScoreIndex() {

			return lastScoreIndex;

		}

		// Where score goes in the table (NO_SCORE: not in it). It is put there,
		// with no initials yet, and the scores under it move down.
		uint32_t setLastScore(uint32_t score) {

            uint32_t index = NO_SCORE;

			for (uint32_t x = 0; x < 5; x++) {

				if (score >= this->score[x]) {

				    index = x;
				    break;

				}

			}

			if (index != NO_SCORE) {

				// (The original's loop counted below zero, writing outside the table.)

			    for (int32_t x = 3; x >= (int32_t)index; x--) {

			        this->score[x + 1] = this->score[x];
			        this->initials[x + 1][0] = this->initials[x][0];
			        this->initials[x + 1][1] = this->initials[x][1];
			        this->initials[x + 1][2] = this->initials[x][2];

			    }

				this->score[index] = score;
				this->initials[index][0] = 0;
				this->initials[index][1] = 0;
				this->initials[index][2] = 0;

			}

			this->lastScore = score;
			this->lastScoreIndex = index;

			return index;

		}

};
