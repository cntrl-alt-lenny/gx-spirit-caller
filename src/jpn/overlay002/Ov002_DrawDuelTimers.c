#include "../game/scene2d.h"
#include "../game/ov002_view.h"
#include "../game/ov002_turn.h"

/* Bits of gSave that the whole duel board uses: bit 0 of the shift moves it to the left, bit 1 up. */
typedef struct {
    u32 playTime;
    u32 language : 3;
    u32 shift : 2;
} BoardSettings;
#define BOARD_SETTINGS (*(BoardSettings *)&gSave)

#define ATTR01_POSITION_MASK (ATTR01_X(-1) | ATTR01_Y(-1))
#define ATTR01_SIZE_MASK 0xc000c000
#define ATTR2_TILE_MASK 0x3ff

enum { NO_DIGIT = -1, DIGIT_PICTURES = 0x8980, FIRST_DIGIT_PALETTE = 13 };

extern char gOv002_BoardOamManager[];
extern int Ov002_IsWaitingForPlayer(int player);

/* In a timed duel, shows the time left for the duel and under it gOv002_DuelScene.clock. The first
 * one is empty without a limit and for duelType 2, and blinks in its last minute. The second one
 * blinks while Ov002_IsWaitingForPlayer is true for the local player, faster in its last minute. */
void Ov002_DrawDuelTimers(void *unusedBoard) {
    int digits[4];
    Sprite sprite;
    int left, top;
    int shift, margin, frames, seconds, minutes, blink;
    int i, x, y;

    if (gSharedState.timedDuel == 0) {
        return;
    }
    shift = BOARD_SETTINGS.shift;
    sprite.attr01 = ATTR01_32X32;
    sprite.attr2 = 0xc10f;
    if (shift % 2 != 0) {
        left = 0;
        margin = 2;
    } else {
        left = 224;
        margin = 9;
    }
    top = 40 - (shift / 2) * 16;
    frames = gSharedState.timeLimit;
    seconds = frames / 60;
    if (frames <= 0 || gSharedState.duelType == 2) {
        digits[0] = digits[1] = digits[2] = digits[3] = NO_DIGIT;
    } else {
        minutes = seconds / 60;
        digits[0] = minutes / 10;
        if (digits[0] == 0) {
            digits[0] = NO_DIGIT;
        }
        digits[1] = minutes % 10;
        digits[2] = (seconds % 60) / 10;
        digits[3] = (seconds % 60) % 10;
        if (seconds < 60 && (gSharedState.frame & 8)) {
            blink = 1;
        } else {
            blink = 0;
        }
    }
    sprite.attr01 &= ~ATTR01_SIZE_MASK;
    sprite.mode = 0;
    sprite.attr2 = (sprite.attr2 & ~ATTR2_PALETTE_MASK) | ATTR2_PALETTE(blink + FIRST_DIGIT_PALETTE);
    x = left + margin;
    y = top + 11;
    for (i = 0; i < 4; i++) {
        if (digits[i] >= 0) {
            sprite.attr2 = (sprite.attr2 & ~ATTR2_TILE_MASK) |
                    ((digits[i] * 128 + DIGIT_PICTURES) / 128);
            sprite.attr01 = ((unsigned)((x + ((i >= 2 ? 1 : 0) << 1)) << 23) >> 7) |
                    ((sprite.attr01 & ~ATTR01_POSITION_MASK) | ATTR01_Y(y));
            NNS_G2dEntryOamManagerOam(gOv002_BoardOamManager, &sprite, 1);
        }
        x += 5;
    }
    frames = gOv002_DuelScene.clock;
    if (frames < 0) {
        frames = 0;
    }
    seconds = frames / 60;
    digits[0] = NO_DIGIT;
    digits[1] = (seconds / 60) % 10;
    digits[2] = (seconds % 60) / 10;
    digits[3] = (seconds % 60) % 10;
    blink = 0;
    if (Ov002_IsWaitingForPlayer(DUEL_INFO.localPlayer) != 0) {
        int mask;
        if (seconds < 60) {
            mask = 8;
        } else {
            mask = 0x20;
        }
        blink = (gSharedState.frame & mask) > 0;
    }
    sprite.attr01 &= ~ATTR01_SIZE_MASK;
    sprite.mode = 0;
    sprite.attr2 = (sprite.attr2 & ~ATTR2_PALETTE_MASK) | ATTR2_PALETTE(blink + FIRST_DIGIT_PALETTE);
    x = left + margin;
    y = top + 22;
    for (i = 0; i < 4; i++) {
        if (digits[i] >= 0) {
            sprite.attr2 = (sprite.attr2 & ~ATTR2_TILE_MASK) |
                    ((digits[i] * 128 + DIGIT_PICTURES) / 128);
            sprite.attr01 = ((unsigned)((x + ((i >= 2 ? 1 : 0) << 1)) << 23) >> 7) |
                    ((sprite.attr01 & ~ATTR01_POSITION_MASK) | ATTR01_Y(y));
            NNS_G2dEntryOamManagerOam(gOv002_BoardOamManager, &sprite, 1);
        }
        x += 5;
    }
    /* The panel behind the digits. */
    sprite.attr2 = (sprite.attr2 & ~ATTR2_TILE_MASK) | 0x10f;
    sprite.attr01 = (sprite.attr01 & ~ATTR01_POSITION_MASK) | ATTR01_Y(top) |
            ((unsigned)(left << 23) >> 7);
    sprite.attr01 = ((sprite.attr01 & ~ATTR01_SIZE_MASK) | ATTR01_32X32) & ~ATTR01_MODE_MASK;
    sprite.attr2 = (sprite.attr2 & ~ATTR2_PALETTE_MASK) | ATTR2_PALETTE(12);
    NNS_G2dEntryOamManagerOam(gOv002_BoardOamManager, &sprite, 1);
}
