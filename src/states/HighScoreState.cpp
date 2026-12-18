#include "HighScoreState.h"

#include "../data/Data.h"
#include "../images/Images.h"
#include "../utils/Layout.h"
#include "../utils/Palettes.h"
#include "../utils/Utils.h"


// The high score font's letters (GameCookie.h): 0 = '_', A - Z, 0 - 9, '.', ' '.
static const char letters[] = "_ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789. ";
static constexpr uint8_t LETTER_COUNT = 39;


// ----------------------------------------------------------------------------
//  Initialise state ..
//
void HighScoreState::activate() {
	
	this->cursor = 0;
    this->initStarField();

}


// ----------------------------------------------------------------------------
//  Handle state updates .. 
//
GameStateType HighScoreState::update(GameStateType currentState, GameCookie *cookie) {
	
    uint32_t index = cookie->getScoreIndex();
    
    this->updateStarField(1);

    if (index != NO_SCORE) {

        uint8_t *initial = &cookie->initials[index][this->cursor];

        if (PC::buttons.pressed(BTN_LEFT) && this->cursor > 0) {
            this->cursor--;
        }

        if (PC::buttons.pressed(BTN_RIGHT) && this->cursor < 2) {
            this->cursor++;
        }


        // Up and down step through all 39 letters, round and round (the
        // original's down, going round from '_', missed the last, ' ').

        if (PC::buttons.pressed(BTN_UP) || PC::buttons.repeat(BTN_UP, 16)) {

            *initial = (*initial + 1) % LETTER_COUNT;
            
        }

        if (PC::buttons.pressed(BTN_DOWN) || PC::buttons.repeat(BTN_DOWN, 16)) {

            *initial = (*initial + LETTER_COUNT - 1) % LETTER_COUNT;
            
        }

        if (PC::buttons.pressed(BTN_A) && cookie->initials[index][0] != 0 && cookie->initials[index][1] != 0 && cookie->initials[index][2] != 0) {

            cookie->saveCookie();
            cookie->setLastScore(0);
            
        }

    }
    else {
     
        if (PC::buttons.pressed(BTN_A) || PC::buttons.pressed(BTN_B) || PC::buttons.pressed(BTN_C)) {
        	currentState = GameStateType::TitleScreen_Activate; 
        }
   
    }

    return currentState;

}


// ----------------------------------------------------------------------------
//  Render the state .. 
//
void HighScoreState::render(GameCookie *cookie) {
	
    const bool flash = Utils::getFrameCountHalf(48);
    const uint32_t index = cookie->getScoreIndex();

    PD::clear();
    
    this->renderStarField(1, true);
    Data::draw(Data::Picture::HighScore, Layout::HS_Banner_X, Layout::HS_Banner_Y);


    // Has a new high score been set ?

    PD::printCentred(64, Layout::HS_Heading_Y, index != NO_SCORE ? "ENTER YOUR INITIALS" : "TOP FIVE SCORES", Colour::Yellow);

    PD::print(Layout::HS_Score_X + 6, Layout::HS_Columns_Y, "SCORE", Colour::Lavender);
    PD::print(Layout::HS_Name_X, Layout::HS_Columns_Y, "NAME", Colour::Lavender);

    for (uint32_t y = 0; y < 5; y++) {

        const int16_t top = Layout::HS_Rows_Y + y * Layout::HS_Row_H;
        const bool entry = (index == y);
        const uint8_t colour = entry ? Colour::White : Colour::LightGrey;

        if (entry) {

            // The highlights either side of the row being entered.

            PD::print(Layout::HS_Score_X - 10, top, ">", Colour::Red);
            PD::print(Layout::HS_Name_X + 3 * Layout::HS_Letter_W + 4, top, "<", Colour::Red);

        }

        PD::printDigits(Layout::HS_Score_X, top, entry ? cookie->lastScore : cookie->score[y], 8, colour);

        for (uint8_t x = 0; x < 3; x++) {

            if (entry && this->cursor == x && !flash) continue;

            const char letter[2] = { letters[cookie->initials[y][x] % LETTER_COUNT], 0 };
            PD::print(Layout::HS_Name_X + x * Layout::HS_Letter_W, top, letter, colour);

        }

    }

}
