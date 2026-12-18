#pragma once

// -----------------------------------------------------------------------------
//  The levels, formations and attack sequences: the original's tables, as it
//  wrote them (SequencesData.h, FormationsData.h, LevelsData.h and the folders
//  they include), packed at compile time (src/utils/Structs.h).
//
//  The sequences are compiled in, once, in Tables.cpp; the rest of the game sees
//  only these arrays. The levels and formations do not fit in the flash: they
//  are on the SD card (scripts/make_data.py), and Data::level() and
//  Data::formation() (src/data/Data.h) read them.
// -----------------------------------------------------------------------------

#include "../utils/Constants.h"
#include "../utils/Enums.h"
#include "../utils/Structs.h"

namespace Formations {

    extern const SequenceData * const sequences[];
    extern const StageType levels_Type[];

    constexpr uint8_t NUMBER_OF_LEVELS = 16;            // levels[] and levels_Type[] (LevelsData.h)
    #ifndef FORMATIONS_DATA                             // (Tables.cpp has the tables' own)
    constexpr uint8_t SEQ_RETURN_TO_FORMATION = 27;     // sequences[] (SequencesData.h)
    #endif

}
