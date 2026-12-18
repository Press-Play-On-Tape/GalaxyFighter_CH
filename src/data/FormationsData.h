#pragma once

#include "Formations.h"

namespace Formations {


    /* Formations ------------------------------------------------------------------
       
       The standard formation is set out in 5 rows:

       Row1 -   00 to 09
       Row2 -   10 to 19
       Row3 -   20 to 29
       Row4 -   30 to 39
       Row5 -   40 to 49

       Row data.

       GridPostion  - Position in grid, either at start or during play.
       X Position   - Leave as 0 if the enemy is positioned in grid initially.
       Y Position   - Leave as 0 if the enemy is positioned in grid initially.
       EnemyType    - The enemy type to display.
       Repeat       - Number of times to repeat the specification, starting from
                      the enemy nominated in the 'GridPosition'.
   
    ----------------------------------------------------------------------------- */

    #include "formations/Normal.h"
    #include "formations/Challenge.h"




    #ifdef DATA_DUMP        // the formations are on the SD card (scripts/make_data.py reads this table)
    const FormationData * const formations[] = {
        formation_00, formation_01, formation_02, formation_03, formation_04, formation_05, formation_06, formation_07, formation_08, formation_09, formation_10, formation_11, formation_12,
        challenge_00, challenge_01, challenge_02, challenge_03, challenge_04, challenge_05, challenge_06, challenge_07,
    };
    #endif

};