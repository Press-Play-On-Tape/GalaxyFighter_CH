#pragma once

#include "../platform/CHGamePlatform.h"
#include "BaseState.h"
#include "../entities/Entities.h"
#include "../data/Formations.h"
#include "../images/Images.h"
#include "../utils/Constants.h"
#include "../utils/Utils.h"
#include "../utils/Enums.h"
#include "../utils/GameCookie.h"

class PlayGameState : public BaseState {

	private:

		void renderHUD();	
		void renderPlayer();
		void renderEnemies();
		void renderOverlays();
		void loadLevel(uint32_t level);
		void handlePlayerDead(bool suppressExplosionFX);
		void handlePlayerButtons(bool allowShoot);
		void handleStartOfPlay();
		void renderStageDetails();
		void renderChallengeStageDetails();
		void incLevel();
		void challengeRecordDeath(Enemy * enemy);
		void checkExtraLife();
		void moveAll();
		GameStateType endOfGame(GameCookie *cookie);
		
		BulletType getEnemyBulletType();
		uint8_t getBulletsInPlay();
		void handleLevelActions();


	public:

		void activate();
		GameStateType update(GameStateType currentState, GameCookie *cookie);
		void render();

		// The HUD is drawn only when what it shows changes. Whether the last
		// render() drew it (if not, only the play area needs sending), and a
		// way to have it drawn again after something else covered the screen.
		bool hudDrawn() const                       { return this->hudWasDrawn; }
		void invalidateHUD()                        { this->hud.valid = false; }

	private:

		Bullets bullets;
		EnemyBullets enemyBullets;
		Enemies enemies;
		Player player;

		const LevelData *levelData = nullptr;
		const FormationData *formation = nullptr;

		uint16_t levelData_Counter = 0;
		uint16_t repeatStart = 0;
		uint16_t levelData_Delay = 0;
		uint16_t levelData_Delay_All = 0;
		uint16_t levelData_Delay_AfterCompletion = 0;
		uint32_t score = 0;
		uint32_t level = 0;

		// What the HUD shows now (health 0xFF: hidden).
		struct HUD {
			uint32_t score;
			uint8_t lives;
			uint8_t health;
			bool flashOff;
			bool valid = false;
		} hud;
		bool hudWasDrawn = false;

		uint8_t enemyBulletCountdown = 0;
		uint8_t enemyBulletCountdown_Delay = ENEMY_BULLET_COUNTDOWN_DELAY_MAX;
		uint8_t bulletsInPlay = 0;

		uint32_t counter = 0;
		LevelStartType levelStartType = LevelStartType::StartOfGame_Init;
		StageType stageType = StageType::Normal;

		bool startPulse = false;
		bool gamePaused = false;

		Transform transform;
		Challenge challenge;
		CaptureController captureController;

		bool extraLife1 = false;
		bool extraLife2 = false;
		uint8_t extraLifeCounter = 0;
		uint8_t starFieldSpeed = 1;

};
