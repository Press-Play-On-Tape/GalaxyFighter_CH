// The sequence tables, compiled once (src/data/Formations.h), and the levels'
// types. The levels and formations themselves are on the SD card.

#define FORMATIONS_DATA
#include "Formations.h"

#include "SequencesData.h"
#include "FormationsData.h"
#include "LevelsData.h"
#include "DataIndex.h"

namespace Formations {

    static_assert(SEQ_RETURN_TO_FORMATION == 27 && SEQ_CHALLENGE_END == 27, "Formations.h has SEQ_RETURN_TO_FORMATION as 27");
    static_assert(sizeof(sequences) / sizeof(sequences[0]) == SEQ_RETURN_TO_FORMATION + 1, "sequences[]");
    static_assert(sizeof(DataIndex::levels) / sizeof(DataIndex::levels[0]) == NUMBER_OF_LEVELS, "levels[]");
    static_assert(sizeof(levels_Type) / sizeof(levels_Type[0]) == NUMBER_OF_LEVELS, "levels_Type[]");
    static_assert(sizeof(DataIndex::formations) / sizeof(DataIndex::formations[0]) == FORMATION_CHALLENGE_END + 1, "formations[]");

}
