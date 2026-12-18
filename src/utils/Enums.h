#pragma once

#include <stdint.h>

enum class GameStateType : uint8_t {
	SplashScreen_Activate,
	SplashScreen,
	TitleScreen_Activate,
	TitleScreen,
	PlayGame_Activate,
	PlayGame,
	HighScore_Activate,
	HighScore
};

enum class StageType : uint8_t {
	Normal,
	Challenge
};

enum class EnemyType : uint8_t {
	Butterfly,
    Butterfly_Boss,
	Bee,
	Purple,
	Cyan,
	Scorpion,
    Midori,
    Galaxian,
    Tonbo,
    Momiji,
    Enterprise,
    Player,
    Count,
    PlaceHolder = Count,
	None
};

enum class EnemyFormation : uint8_t {
	Single,
	Two,
	Four
};

enum class LevelType : uint8_t {
    SetFormation,
    LaunchSequence,
    LaunchSequenceTractor,
    LaunchSequence_Rand_1,
    LaunchSequence_Rand_2,
    LaunchSequence_Rand_4,
    Delay,
    DelayUntilAllFinished,
    StartPulse,
    RepeatStart,
    RepeatEnd,
    Transform,
    TransformLaunchSequence,
    DisableAll,
    End
};

enum class SequenceType : uint8_t {
    Normal,
    PosAbsolute,
    PosOffset,
    PosRelative,
    MoveToGridPos,
    RotateToUpright,
    WrapHorizontally,
    Tractor0,
    Tractor1,
    Tractor2,
    Tractor3,
    Tractor4,
    Tractor5,
    MoveCapturedAbove,
    TransformToBOSS_00,
    TransformToBOSS_01,
    TransformToBOSS_02,
    TransformToBOSS_03,
    TransformToBOSS_04,
    TransformToBOSS_05,
    TransformToBOSS_06,
    TransformToBOSS_07,
    TransformToBOSS_Cyan,
    Disable,
    End
    };

enum class PulseDirection : uint8_t {
    Inward,
    Outward,
};

enum class LevelStartType : uint8_t {
    None,
    StartOfGame_Init,
    StartOfGame,
    StartNextLevel,
    NewLife_Init,			// Delays until the explosion sound is complete.
    NewLife_Sounds,			// Starts the 'New Life'sound and waits.
    NewLife_Delay,			// Small delay until game starts.
    NewLife,
    ChallengeResults,
    EndOfGame
};

// The tunes the Pokitto streamed from its SD card (original/music/galaxy*.raw).
// On CHGame they are melodies for the buzzer (src/sounds/Sounds.h).
enum class SDStream : uint8_t {
    None,
    StageIntro,
    ScoreTop,
    ScoreOther,
    ChallengeStart,
    ChallengeFinish,
    ChallengePerfect,
    FighterCaptured,
    FighterRescued,
    FighterDestroyed,
    Explosion
};

// The sound effects, in the order of Sounds::EFFECTS (src/sounds/Sounds.h).
enum class SoundEffect : uint8_t {
    Coin,
    NewLife,
    Shoot,
    SequenceStart,
    ExtraLife,
    Explosion,
    Count
};

enum class CapturedPlayer : uint8_t {
    None,
    Initial,
    Below,
    Above,
    Joining,
    Joined,
    Dying,
    Dead,
    Complete
};

enum class Side : uint8_t {
    None,
    Left,
    Right
};

enum class BulletType : uint8_t {
    Small = 2,
    Medium = 3,
    Large = 4
};
