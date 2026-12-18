#pragma once

#include <stdint.h>

// -----------------------------------------------------------------------------
//  Where things go on CHGame's 128 x 128 screen.
//
//  In play, the Pokitto's 200 x 176 play area is drawn through the scale (src/
//  platform/CHGamePlatform.h) into the top 113 rows, and the HUD, which the
//  Pokitto stood up along the right of its screen, lies across the bottom 15.
//  The title and high score screens are laid out again for 128 x 128.
// -----------------------------------------------------------------------------

namespace Layout {

    // In play.
    constexpr int16_t Play_H = 113;             // the play area's rows (176 at the scale)

    constexpr int16_t HUD_Y = 113;              // its two edge lines, then the HUD
    constexpr int16_t HUD_Score_X = 3;          // eight digits
    constexpr int16_t HUD_Score_Y = 118;
    constexpr int16_t HUD_Lives_X = 41;         // the spare ships, 8 apart
    constexpr int16_t HUD_Lives_Y = 118;
    constexpr int16_t HUD_Health_X = 83;        // ten bars, 3 wide and 4 apart: red, yellow, then green
    constexpr int16_t HUD_Health_Y = 117;
    constexpr int16_t HUD_Health_H = 7;

    // The title.
    constexpr int16_t Title_X = 6;              // Title_Full
    constexpr int16_t Title_Y = 14;
    constexpr int16_t Title_Text_Y = 90;        // INSERT CREDITS, and the high score marquee
    constexpr int16_t Title_Hint_Y = 117;

    // The high scores.
    constexpr int16_t HS_Banner_X = 7;          // HighScore
    constexpr int16_t HS_Banner_Y = 4;
    constexpr int16_t HS_Heading_Y = 40;        // ENTER YOUR INITIALS / TOP FIVE SCORES
    constexpr int16_t HS_Columns_Y = 54;        // SCORE, NAME
    constexpr int16_t HS_Rows_Y = 64;           // the five scores, 10 apart
    constexpr int16_t HS_Row_H = 10;
    constexpr int16_t HS_Score_X = 30;
    constexpr int16_t HS_Name_X = 82;           // three letters, 6 apart
    constexpr int16_t HS_Letter_W = 6;

}
