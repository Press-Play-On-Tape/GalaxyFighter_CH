#include "TitleScreenState.h"

#include "../data/Data.h"
#include "../images/Images.h"
#include "../utils/Layout.h"
#include "../utils/Palettes.h"
#include "../utils/Utils.h"


// The shine that sweeps across the title: the Pokitto drew five pictures of
// the lettering with its orange edge lit white (Title_00 - Title_04). Here the
// orange is recoloured white in the same five places, as boxes on the screen
// (from the pictures' places, at the scale).
struct Box { int8_t x, y, w, h; };

static const Box shine[5] = {
    { Layout::Title_X +  3, Layout::Title_Y +  5, 17, 26 },
    { Layout::Title_X +  6, Layout::Title_Y +  9, 32, 34 },
    { Layout::Title_X + 22, Layout::Title_Y +  6, 36, 52 },
    { Layout::Title_X + 33, Layout::Title_Y + 15, 46, 44 },
    { Layout::Title_X + 60, Layout::Title_Y + 15, 51, 43 },
};

static const uint8_t lit[16] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, Colour::White, 10, 11, 12, 13, 14, 15 };   // orange to white


// ----------------------------------------------------------------------------
//  Initialise state ..
//
void TitleScreenState::activate() {

    this->counter = 20;
    this->stateToggle = 300;
    this->viewState = ViewState::Normal;
	this->initStarField();
    
}


// ----------------------------------------------------------------------------
//  Handle state updates .. 
//
GameStateType TitleScreenState::update(GameStateType currentState, GameCookie *cookie) {

    this->updateStarField(1);
  
    if (this->counter > 0) {
        
        this->counter--;
        
    }
    else {
     
        if (viewState == ViewState::StartGame) {

            currentState = GameStateType::PlayGame_Activate; 
            
        }
        
    }
  


    // Update highlight ..
    
    if (Utils::getFrameCount(5) == 0) {

        this->titleSeq++;

        if (this->titleSeq > 16) this->titleSeq = 0;

    }


    // Update states ..
    
    switch (this->viewState) {

        case ViewState::Marquee:

            if (Utils::getFrameCount(2) == 0) {

                this->marquee++;
                if (this->marquee > 950) {
                    
                    this->marquee = 0;
                    this->stateToggle = 300;
                    this->viewState = ViewState::Normal;

                }

            }

            break;

        case ViewState::Normal:

            this->stateToggle--;

            if (this->stateToggle == 0) {
                
                this->marquee = 0;
                this->viewState = ViewState::Marquee;

            }

            break;

        default: break;

    }


    
	// Handle other input: START (the Pokitto's C) or A puts a credit in, and
	// again starts at once ..

	if (PC::buttons.pressed(BTN_C) || PC::buttons.pressed(BTN_A)) {
	    
	    if (this->viewState == ViewState::Normal || this->viewState == ViewState::Marquee) {
	        
            this->viewState = ViewState::StartGame;
            this->counter = 79;
            this->playSFX(SoundEffect::Coin);
            
	    }
	    else {

            currentState = GameStateType::PlayGame_Activate; 
            
	    }

	}

	if (PC::buttons.pressed(BTN_B) && this->viewState != ViewState::StartGame) {

        cookie->setLastScore(0);
        currentState = GameStateType::HighScore_Activate; 
        
    }

    return currentState;

}


// ----------------------------------------------------------------------------
//  Render the state .. 
//
void TitleScreenState::render(GameCookie *cookie) {

    PD::clear();

    
    // Render star field ..
    
    this->renderStarField(1, true);
    
    Data::draw(Data::Picture::Title, Layout::Title_X, Layout::Title_Y);

    if (this->titleSeq >= 1 && this->titleSeq <= 5) {

        const Box &b = shine[this->titleSeq - 1];
        remapRect(b.x, b.y, b.w, b.h, lit);

    }

    if ((this->viewState == ViewState::Normal && this->counter == 0) || (this->viewState == ViewState::StartGame && ((this->counter / 20) % 2) == 1)) {
        
        PD::printCentred(64, Layout::Title_Text_Y, "INSERT CREDITS", Colour::LightGrey);
        
    }

    if (this->viewState == ViewState::Marquee) {

        this->renderMarquee(cookie);

    }

    if (this->viewState != ViewState::StartGame) {

        PD::printCentred(64, Layout::Title_Hint_Y, "START PLAY   B SCORES", Colour::DarkGrey);

    }
    
}


// ----------------------------------------------------------------------------
//  The high scores, scrolling across under the title. The Pokitto's marquee
//  moved a character (10 pixels) every 20 frames; this one moves a character
//  of the 3 x 5 font (4 pixels) in the same time.
//
void TitleScreenState::renderMarquee(GameCookie *cookie) {

    static const char letters[] = "_ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789. ";

    Text t;
    t.add("HIGH SCORES  ");

    for (uint8_t i = 0; i < 5; i++) {

        const char initials[] = { letters[cookie->initials[i][0] % 39], letters[cookie->initials[i][1] % 39], letters[cookie->initials[i][2] % 39], ' ', 0 };
        t.add(" ").add(initials).add(cookie->score[i], 8).add(" ");

    }


    // The window: 28 characters across the middle, as the Pokitto showed 16 between two covers.

    constexpr int16_t left = 8, right = 120;

    const int16_t x = right - (int16_t)((this->marquee * 2) / 5) + 64;

    gfx_setClip(left, Layout::Title_Text_Y, right - left, 6);
    text35(x, Layout::Title_Text_Y, t, Colour::LightGrey);
    gfx_resetClip();

}
