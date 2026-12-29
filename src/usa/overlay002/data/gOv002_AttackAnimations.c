#include "../../game/ov002_animation.h"

extern short gOv002_AttackSoundTicksAt0And9[];
extern short gOv002_AttackSoundTicksAt0And9And17[];
extern short gOv002_AttackSoundTicksAt0And7And16And24[];
extern short gOv002_AttackSoundTicksAt0And16[];
extern short gOv002_AttackSoundTicksAt0And16And32[];
extern short gOv002_AttackSoundTicksAt0And13And26And39[];
extern short gOv002_AttackSoundTicksAt0And6[];
extern short gOv002_AttackSoundTicksAt0And10[];

Ov002AttackAnimation gOv002_AttackAnimations[BATTLE_SOUND_ROWS] = {
    { 0, 30, { 97, 97, 97 }, 0,
      { gOv002_AttackSoundTicksAtStart, gOv002_AttackSoundTicksAtStart,
        gOv002_AttackSoundTicksAtStart } },
    { 1, 31, { 100, 99, 98 }, 0,
      { gOv002_AttackSoundTicksAtStart, gOv002_AttackSoundTicksAtStart,
        gOv002_AttackSoundTicksAtStart } },
    { 2, 32, { 103, 102, 101 }, 0,
      { gOv002_AttackSoundTicksAt0And9, gOv002_AttackSoundTicksAt0And9And17, gOv002_AttackSoundTicksAt0And7And16And24 } },
    { 3, 33, { 104, 104, 104 }, 0,
      { gOv002_AttackSoundTicksAtStart, gOv002_AttackSoundTicksAtStart,
        gOv002_AttackSoundTicksAtStart } },
    { 4, 34, { 105, 105, 105 }, 0,
      { gOv002_AttackSoundTicksAtStart, gOv002_AttackSoundTicksAtStart,
        gOv002_AttackSoundTicksAtStart } },
    { 5, 35, { 106, 106, 106 }, 0,
      { gOv002_AttackSoundTicksAtStart, gOv002_AttackSoundTicksAtStart,
        gOv002_AttackSoundTicksAtStart } },
    { 6, 36, { 107, 107, 107 }, 0,
      { gOv002_AttackSoundTicksAtStart, gOv002_AttackSoundTicksAtStart,
        gOv002_AttackSoundTicksAtStart } },
    { 7, 37, { 108, 108, 108 }, 0,
      { gOv002_AttackSoundTicksAtStart, gOv002_AttackSoundTicksAtStart,
        gOv002_AttackSoundTicksAtStart } },
    { 8, 38, { 111, 110, 109 }, 0,
      { gOv002_AttackSoundTicksAt0And16, gOv002_AttackSoundTicksAt0And16And32, gOv002_AttackSoundTicksAt0And13And26And39 } },
    { 9, 39, { 114, 113, 112 }, 0,
      { gOv002_AttackSoundTicksAtStart, gOv002_AttackSoundTicksAtStart,
        gOv002_AttackSoundTicksAtStart } },
    { 10, 40, { 117, 116, 115 }, 0,
      { gOv002_AttackSoundTicksAtStart, gOv002_AttackSoundTicksAtStart,
        gOv002_AttackSoundTicksAtStart } },
    { 11, 41, { 120, 119, 118 }, 0,
      { gOv002_AttackSoundTicksAtStart, gOv002_AttackSoundTicksAtStart,
        gOv002_AttackSoundTicksAtStart } },
    { 12, 42, { 123, 122, 121 }, 0,
      { gOv002_AttackSoundTicksAtStart, gOv002_AttackSoundTicksAtStart,
        gOv002_AttackSoundTicksAtStart } },
    { 13, 43, { 126, 125, 124 }, 0,
      { gOv002_AttackSoundTicksAtStart, gOv002_AttackSoundTicksAtStart,
        gOv002_AttackSoundTicksAtStart } },
    { 14, 44, { 127, 127, 127 }, 0,
      { gOv002_AttackSoundTicksAtStart, gOv002_AttackSoundTicksAtStart,
        gOv002_AttackSoundTicksAtStart } },
    { 15, 45, { 128, 128, 128 }, 0,
      { gOv002_AttackSoundTicksAtStart, gOv002_AttackSoundTicksAtStart,
        gOv002_AttackSoundTicksAtStart } },
    { 16, 46, { 129, 129, 129 }, 0,
      { gOv002_AttackSoundTicksAtStart, gOv002_AttackSoundTicksAtStart,
        gOv002_AttackSoundTicksAtStart } },
    { 17, 47, { 130, 130, 130 }, 0,
      { gOv002_AttackSoundTicksAtStart, gOv002_AttackSoundTicksAt0And6, gOv002_AttackSoundTicksAt0And10 } },
};
