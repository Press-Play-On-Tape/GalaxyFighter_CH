#include "SplashScreenState.h"
#include "../images/Images.h"
#include "../utils/Palettes.h"
#include "../utils/Utils.h"


// ----------------------------------------------------------------------------
//  The Press Play On Tape splash: Regicide's (the CHGame ports' splash), its
//  pictures and animation in the screen's pixels and its own palette
//  (Palettes::Splash, loaded in setup()). The game's palette comes in when
//  it is left.
//


// ----------------------------------------------------------------------------
//  Initialise state ..
//
void SplashScreenState::activate() {

    this->buttonCounter = 16;           // so a button still held from the menu does not skip it

}


// ----------------------------------------------------------------------------
//  Handle state updates .. 
//
GameStateType SplashScreenState::update(GameStateType currentState) { 

    if (this->buttonCounter > 0) this->buttonCounter--;

    bool justPressed = this->buttonCounter == 0 && (PC::buttons.pressed(BTN_A) || PC::buttons.pressed(BTN_B) || PC::buttons.pressed(BTN_C));

    if (justPressed) {

        rndSeed(micros() ^ PC::frameCount);
        pal::init(Palettes::Game);
        pal::setCycling(false);
        currentState = GameStateType::TitleScreen_Activate; 

    }
    
    return currentState;

}


// ----------------------------------------------------------------------------
//  Render the state .. 
//
void SplashScreenState::render() {

    constexpr int16_t CentreY = 32;

    PD::clear();
    PD::drawImage(32, CentreY + 17, Images::Splash_PPOT);

    uint8_t y = 17;

    switch (PC::frameCount % 48) {

        case 12 ... 23:
            y = 30;
            /*-fallthrough*/

        case 0 ... 11:
            PD::drawImage(91, CentreY + 25, Images::Splash_Arrow);
            break;

        case 24 ... 35:
            y = 31;
            break;

        default: // 36 ... 47:
            y = 32;
            break;

    }

    // At y = 17 the dot sits on the tape's border, so it is not drawn.

    if (y != 17) gfx_pixel(52, CentreY + y, Palettes::SplashColour::White);

    if (y % 2 == 0) {
        PD::drawImage(45, CentreY + 28, Images::Splash_Spindle);
    }

}
