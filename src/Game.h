#pragma once

#include "utils/Utils.h"
#include "utils/GameCookie.h"
#include "states/SplashScreenState.h"
#include "states/TitleScreenState.h"
#include "states/PlayGameState.h"
#include "states/HighScoreState.h"

class Game {

  private:

    TitleScreenState titleScreenState;
    SplashScreenState splashScreenState;
    PlayGameState playGameState;
    HighScoreState highScoreState;
    
    GameCookie *cookie;
    GameStateType currentState;
    bool playAreaOnly = false;          // the last loop() drew only the play area

  public:

    void setup(GameCookie *cookie);
    void loop(void);

    // Sends the frame: in play, only the play area when the HUD did not
    // change (the panel still shows it).
    void flush();

    // Something else drew over the screen (the SD card problem): draw all of
    // it again.
    void invalidate()                           { this->playGameState.invalidateHUD(); }

};
