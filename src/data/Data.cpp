#include "Data.h"
#include "DataIndex.h"

#include <CHGame.h>
#include <CHGfx.h>
#include <Fat.h>
#include <SdSpi.h>
#include <string.h>

namespace Data {

    static fat::Run runs[4];
    static uint8_t nRuns = 0;
    static Status state = Status::NoCard;
    static int8_t why = 0;                                      // CHSd's error behind the state (fat::Err)


    // -------------------------------------------------------------------------
    //  The block buffer: two blocks in CHGfx's flush buffer, for this frame only.

    constexpr uint16_t NONE = 0xFFFF;
    static uint16_t blockTag[2] = { NONE, NONE };
    static uint8_t blockNext = 0;                               // the slot the next read goes in

    void newFrame() {

        blockTag[0] = blockTag[1] = NONE;

    }

    static bool readBlock(uint16_t b, uint8_t *dst) {

        if (fat::read(runs, nRuns, b, dst)) return true;

        // The card may have been knocked: start it again and try once more.

        return sd::init() && fat::read(runs, nRuns, b, dst);

    }

    // A block of the file, or nullptr if it cannot be read.
    static const uint8_t *block(uint16_t b) {

        uint8_t *buf = gfx_chunkScratch();

        if (blockTag[0] == b) return buf;
        if (blockTag[1] == b) return buf + 512;

        if (state != Status::OK) return nullptr;

        const uint8_t slot = blockNext;
        uint8_t *dst = buf + slot * 512;
        blockNext = slot ^ 1;

        if (!readBlock(b, dst)) {
            state = Status::ReadError;
            why = fat::E_READ;
            blockTag[slot] = NONE;
            return nullptr;
        }

        blockTag[slot] = b;
        return dst;

    }

    // Bytes of the file into RAM; false if they cannot be read.
    static bool fetch(const DataIndex::At &at, void *dst, uint16_t room) {

        const uint8_t *src = block(at.block);
        if (src == nullptr || at.length > room) return false;

        memcpy(dst, src + at.offset, at.length);
        return true;

    }


    // -------------------------------------------------------------------------
    //  Levels and formations.

    // (The records are bytes, as the file has them: src/utils/Structs.h.)

    static uint8_t levelBuf[DataIndex::LevelBytes];
    static uint8_t formationBuf[DataIndex::FormationBytes];

    static_assert(sizeof(LevelData) == 3 && sizeof(FormationData) == 5 && alignof(LevelData) == 1 && alignof(FormationData) == 1, "packed records");

    const LevelData *level(uint8_t index) {

        if (!fetch(DataIndex::levels[index], levelBuf, sizeof(levelBuf))) {
            static constexpr LevelData end(LevelType::End, 0, 0, false);
            memcpy(levelBuf, &end, sizeof(end));
        }

        return reinterpret_cast<const LevelData *>(levelBuf);

    }

    const FormationData *formation(uint8_t index) {

        if (!fetch(DataIndex::formations[index], formationBuf, sizeof(formationBuf))) {
            static constexpr FormationData none(0, 0, 0, EnemyType::None, 0);
            memcpy(formationBuf, &none, sizeof(none));
        }

        return reinterpret_cast<const FormationData *>(formationBuf);

    }


    // -------------------------------------------------------------------------
    //  Pictures, a strip at a time.

    void draw(Picture picture, int16_t x, int16_t y) {

        const DataIndex::Picture &p = DataIndex::pictures[(uint8_t)picture];

        for (uint8_t i = 0; i < p.count; i++) {

            const DataIndex::Strip &s = DataIndex::strips[p.first + i];
            const uint8_t *data = block(s.block);

            if (data == nullptr) return;
            sprite4(data, x, y + s.y);

        }

    }


    // -------------------------------------------------------------------------

    Status begin() {

        blockTag[0] = blockTag[1] = NONE;

        uint8_t *buf = gfx_chunkScratch();

        why = sd::init() ? fat::mount(buf) : fat::E_READ;

        if (why != fat::OK) {
            state = Status::NoCard;
            return state;
        }


        // In the top folder; or, if the game's sdcard folder was copied whole, in that.

        fat::File dir, f;
        int8_t n = fat::find("GALAXY  DAT", f, buf);

        if (n == fat::E_NOTFOUND && fat::folder("SDCARD     ", dir, buf) == fat::OK) {
            n = fat::match(dir, "GALAXY  DAT", 0, f, nullptr, buf);
        }

        if (n == fat::OK) n = fat::runs(f, runs, 4, buf);

        if (n <= 0) {
            why = (n == 0 ? fat::E_CHAIN : n);                  // (0 runs: an empty file)
            nRuns = 0;
            state = Status::NoFile;
            return state;
        }

        nRuns = n;


        // Block 0: "GLXF", then the signature scripts/make_data.py gave this build.

        if (!fat::read(runs, nRuns, 0, buf)) {
            state = Status::ReadError;
            why = fat::E_READ;
            return state;
        }

        uint32_t sig;
        memcpy(&sig, buf + 4, 4);

        // WrongFile's detail: 1 if block 0 isn't this game's at all (so the card's
        // reads are wrong), 2 if it is but from another build of the game.

        why = memcmp(buf, "GLXF", 4) != 0 ? 1 : (sig != DataIndex::Signature ? 2 : 0);
        state = why ? Status::WrongFile : Status::OK;
        return state;

    }

    Status status() {

        return state;

    }

    int8_t detail() {

        return why;

    }

}
