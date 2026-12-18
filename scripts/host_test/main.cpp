// Plays Galaxy Fighters on this computer (not the board): an autopilot
// through the splash, the title (its shine, its high score marquee), a game
// (shooting at whatever is nearest, through the stages, the challenge stage,
// a capture if one comes, until its ships run out), the high score entry and
// the high score table, pressing the game's own buttons. It saves a frame of
// each screen and event to shots/*.ppm (run.sh) and stops on any undefined
// behaviour (UBSan), a sprite or colour out of place, or a character the font
// lacks. It reads sdcard/GALAXY.DAT as the card, and counts its reads.
#include <stdio.h>
#include <stdlib.h>
#include <string>
#include <set>
#include "CHGame.h"
#define private public                     // the harness looks at the game's state
#define protected public
#include "src/Game.h"
#undef private
#undef protected
#include "src/data/Data.h"
#include "src/utils/Palettes.h"
#include "src/utils/Layout.h"

extern long sdReads, spritesDrawn, rowsSent;
uint8_t hostPixel(int x, int y);

Game game;
GameCookie cookie;

static std::set<std::string> taken;
static void shot(const std::string &name) {
    if (!taken.insert(name).second) return;
    std::string path = "shots/" + name + ".ppm";
    FILE *f = fopen(path.c_str(), "wb"); fprintf(f, "P6 128 128 255\n");
    for (int y = 0; y < 128; y++) for (int x = 0; x < 128; x++) {
        uint16_t c = pal::current[hostPixel(x, y)];
        uint8_t rgb[3] = { (uint8_t)((c >> 8 & 15) * 17), (uint8_t)((c >> 4 & 15) * 17), (uint8_t)((c & 15) * 17) };
        fwrite(rgb, 1, 3, f);
    }
    fclose(f);
    printf("  frame %6u  %s\n", chgame.frameCount, name.c_str());
}

int main(int argc, char **argv) {
    long frames = argc > 1 ? atol(argv[1]) : 40000;

    pal::init(Palettes::Splash);
    cookie.load();
    if (Data::begin() != Data::Status::OK) { printf("Data::begin: %d %d\n", (int)Data::status(), Data::detail()); return 1; }
    game.setup(&cookie);

    GameStateType last = GameStateType::SplashScreen_Activate;
    long since = 0, held = 0, lastTap = -10;
    int games = 0, hsVisits = 0, pauses = 0;
    long maxReads = 0, playFrames = 0, noneFrames = 0, partialFrames = 0;
    uint32_t hsIndexSeen = NO_SCORE;
    uint32_t bestLevel = 0, finalScore = 0;
    bool sawTable = false, done = false;

    for (long f = 0; f < frames && !done; f++) {
        GameStateType s = game.currentState;
        if (s != last) { since = 0; last = s; } else since++;
        uint8_t tap = 0, hold = 0;
        auto press = [&](uint8_t b) { if (f - lastTap >= 3) { tap = b; lastTap = f; } };

        switch (s) {

            case GameStateType::SplashScreen:
                if (since == 30) shot("01_Splash");
                if (since >= 45) press(A_BUTTON);
                break;

            case GameStateType::TitleScreen: {
                TitleScreenState &t = game.titleScreenState;      // viewState: 0 normal, 1 starting, 2 the marquee
                if (since == 30) shot("02_Title");
                if (t.titleSeq == 3) shot("03_Title_Shine");
                if ((int)t.viewState == 2 && t.marquee == 200) shot("04_Title_Marquee");
                if (games == 0 && since > 700 && (int)t.viewState != 1) press(START_BUTTON);
                if ((int)t.viewState == 1 && t.counter == 50) shot("05_Title_Credit");
                if (games == 1 && !sawTable && since > 40) press(B_BUTTON);
                if (games == 1 && sawTable) done = true;
                break;
            }

            case GameStateType::PlayGame: {
                PlayGameState &p = game.playGameState;
                playFrames++;
                if (p.level > bestLevel) bestLevel = p.level;
                finalScore = p.score;
                const char *n = nullptr;

                switch (p.levelStartType) {
                    case LevelStartType::StartOfGame:      if (p.counter == 150) n = "10_Stage_1"; if (p.counter == 60) n = "11_Ready"; break;
                    case LevelStartType::StartNextLevel:
                        if (p.counter == 150) n = p.stageType == StageType::Challenge ? "21_Challenge_Intro" : (p.level == 1 ? "20_Stage_2" : nullptr);
                        if (p.counter == 120 && p.level == 1) n = "20_Stage_2_Stars";
                        break;
                    case LevelStartType::NewLife:          if (p.counter == 100) n = "18_Lives_Left"; break;
                    case LevelStartType::ChallengeResults: if (p.counter == 10) n = "23_Challenge_Results"; break;
                    case LevelStartType::EndOfGame:        if (p.counter == 100) n = "25_Game_Over"; break;
                    case LevelStartType::None:
                        noneFrames++;
                        if (noneFrames == 600) n = "12_Play_Formation";
                        if (p.stageType == StageType::Challenge && p.counter == 0 && since % 50 == 0) n = "22_Challenge_Play";
                        break;
                    default: break;
                }
                if (n) shot(n);

                CapturedPlayer cp = p.captureController.getCapturedPlayer();
                if (cp == CapturedPlayer::Initial) shot("15_Captured");
                if (cp == CapturedPlayer::Joined) shot("16_Twin_Fighters");
                if (p.player.isExploding()) shot("17_Player_Explodes");
                if (p.transform.rewardImageCounter == 60) shot("24_Transform_Bonus");
                if (p.challenge.rewardImageCounter == 60) shot("24_Challenge_Wave_Bonus");

                Enemy *diving = nullptr, *tractor = nullptr;
                for (uint32_t i = 0; i < ENEMY_COUNT; i++) {
                    Enemy *e = p.enemies.getEnemy(i);
                    if (e->isEnabled() && e->inSequence() && e->getY() > 40 && !e->isExploding()) diving = e;
                    if (e->isEnabled() && e->isTractorEnabled() && e->getTractorImage() >= 3) tractor = e;
                }
                if (diving && p.levelStartType == LevelStartType::None) shot("13_Play_Dive");
                if (tractor) shot("14_Tractor_Beam");

                // Pause once, mid-stage.
                if (p.levelStartType == LevelStartType::None && pauses == 0 && noneFrames == 900) { press(START_BUTTON); pauses = 1; }
                if (p.gamePaused) { shot("19_Paused"); if (pauses == 1 && f - lastTap >= 30) { pauses = 2; press(START_BUTTON); } break; }

                // Results and the game over wait for A.
                if ((p.levelStartType == LevelStartType::ChallengeResults && p.counter == 0 && p.challenge.getScore() == 0) ||
                    (p.levelStartType == LevelStartType::EndOfGame && p.counter < 60)) { press(A_BUTTON); break; }

                // Steer under the nearest enemy and shoot; after a while, stop
                // shooting, so the game ends.
                bool shooting = playFrames < 30000;

                // A shield, for the harness only, so that the run sees the later
                // stages: the ship is mended each frame until then (a capture
                // still takes it).
                if (playFrames < 24000 && p.player.isEnabled() && !p.player.isExploding() && p.player.getHealth() > 0) p.player.setHealth(PLAYER_MAX_HEALTH);
                int target = -1, best = 1 << 30;
                int px = p.player.getX() + 8;
                for (uint32_t i = 0; i < ENEMY_COUNT; i++) {
                    Enemy *e = p.enemies.getEnemy(i);
                    if (!e->isEnabled() || e->isExploding() || !e->isVisible()) continue;
                    int ex = (e->inSequence() ? e->getX() : e->getX_Formation()) + 5;
                    int ey = e->inSequence() ? e->getY() : e->getY_Formation();
                    if (ey < 0 || ex < 0 || ex > 200) continue;
                    int d = abs(ex - px) + (176 - ey) / 4;
                    if (d < best) { best = d; target = ex; }
                }
                if (target >= 0 && shooting) {
                    if (target < px - 2) hold = LEFT_BUTTON;
                    else if (target > px + 2) hold = RIGHT_BUTTON;
                    if (abs(target - px) < 10 && (f % 6) == 0) tap = A_BUTTON;
                }
                break;
            }

            case GameStateType::HighScore: {
                uint32_t index = cookie.getScoreIndex();
                if (index != NO_SCORE) hsIndexSeen = index;
                if (index != NO_SCORE) {
                    if (since == 20) shot("30_HighScore_Entry");
                    // G, F, O: up 7, right, up 6, right, down 24 (round from the end), then A.
                    static const uint8_t keys[] = { UP_BUTTON, UP_BUTTON, UP_BUTTON, UP_BUTTON, UP_BUTTON, UP_BUTTON, UP_BUTTON, RIGHT_BUTTON,
                                                    UP_BUTTON, UP_BUTTON, UP_BUTTON, UP_BUTTON, UP_BUTTON, UP_BUTTON, RIGHT_BUTTON,
                                                    DOWN_BUTTON, DOWN_BUTTON, DOWN_BUTTON, DOWN_BUTTON, DOWN_BUTTON, DOWN_BUTTON, DOWN_BUTTON, DOWN_BUTTON,
                                                    DOWN_BUTTON, DOWN_BUTTON, DOWN_BUTTON, DOWN_BUTTON, DOWN_BUTTON, DOWN_BUTTON, DOWN_BUTTON, DOWN_BUTTON,
                                                    DOWN_BUTTON, DOWN_BUTTON, DOWN_BUTTON, DOWN_BUTTON, DOWN_BUTTON, DOWN_BUTTON, DOWN_BUTTON, DOWN_BUTTON, A_BUTTON };
                    long k = (since - 30) / 4;
                    if (since >= 30 && (since - 30) % 4 == 0 && k < (long)sizeof keys) { tap = keys[k]; lastTap = f; }
                    if (k == (long)sizeof keys - 1 && (since - 30) % 4 == 2) shot("31_HighScore_Named");
                }
                else {
                    if (hsIndexSeen != NO_SCORE) { shot("32_HighScore_Saved"); hsIndexSeen = NO_SCORE; since = 0; }
                    if (since == 20 && games == 1) shot("33_HighScore_Table_From_Title");
                    if (since == 20) hsVisits++;
                    if (since > 40) {
                        press(A_BUTTON);
                        if (tap) { if (games == 0) games = 1; else sawTable = true; }
                    }
                }
                break;
            }

            default: break;
        }

        long before = sdReads;
        chgame.now = tap | hold;
        chgame.frameCount++;
        Data::newFrame();
        game.loop();
        cookie.flush();
        game.flush();

        // A frame that sent only the play area left the panel's HUD as it
        // was: it must be what a HUD drawn afresh now would show.
        if (game.playAreaOnly) {
            partialFrames++;
            game.playGameState.invalidateHUD();
            game.playGameState.renderHUD();
            for (int y = Layout::HUD_Y; y < 128; y++) for (int x = 0; x < 128; x++) {
                uint8_t b = gfx_fb[y * GFX_FB_STRIDE + x / 2];
                if (hostPixel(x, y) != ((x & 1) ? b >> 4 : b & 15)) { printf("frame %u: the HUD on the panel is stale at %d, %d\n", chgame.frameCount, x, y); return 1; }
            }
        }
        if (Data::status() != Data::Status::OK) { printf("the card failed: %d %d\n", (int)Data::status(), Data::detail()); return 1; }
        if (sdReads - before > maxReads) maxReads = sdReads - before;
        (void)held;
    }

    printf("frames %u, stages reached %u, last score %u, high score table visits %d, sfx %d, melodies %d, saves %d, card reads %ld (at most %ld in a frame)\n",
           chgame.frameCount, bestLevel + 1, finalScore, hsVisits, audio::sfxCount, audio::melodies, save::stores, sdReads, maxReads);
    printf("frames that sent only the play area %ld; rows sent a frame %.1f\n", partialFrames, (double)rowsSent / chgame.frameCount);
    printf("high scores:");
    for (int i = 0; i < 5; i++) printf(" %c%c%c %u", "_ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789. "[cookie.initials[i][0]],
                                       "_ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789. "[cookie.initials[i][1]],
                                       "_ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789. "[cookie.initials[i][2]], cookie.score[i]);
    printf("\n");
    return done ? 0 : 2;
}
