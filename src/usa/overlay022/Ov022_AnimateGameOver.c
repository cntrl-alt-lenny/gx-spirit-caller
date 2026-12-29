#include "../game/sprite_cell.h"
#include "../game/ov022_core.h"

/* The first label holds 13 shorts. The rest follows at gOv022_MessageLengths.
 * Only this reader needs the contiguous view to keep the first letter load
 * ahead of the width load. See ov022_message_table.h for the split. */
extern const Message gOv022_Messages[LANGUAGES];

#define LETTER_Y 96
#define GROW_TIME FRAMES(30)

/* When things happen, in frames from the end of the fade-in. The letters arrive between 140 and
 * 180; see Ov022_InitGameOver. */
#define PALE_START FRAMES(60)
#define PALE_END FRAMES(120)
#define FLASH_START FRAMES(180)
#define FLASH_END FRAMES(200)
#define SKIP_START FRAMES(380)
#define SCENE_END FRAMES(900)

#define ATTR01_AFFINE_MASK 0x3e000300
#define ATTR01_AFFINE_DOUBLE 0x300          /* bits 25 to 29: the number of the matrix */

static inline void setSpriteLists(Sprite **out, GameOver *game) {
    Sprite *lower = game->screens[LOWER].sprites;
    Sprite *upper = game->screens[UPPER].sprites;
    out[0] = upper;
    out[1] = lower;
}

static inline void checkEnd(const GameOver *game, int *done) {
    if (game->timer >= SKIP_START && (gKeys.pressed & KEY_B)) {
        *done = 1;
    }
    if (game->timer >= SCENE_END) {
        *done = 1;
    }
}

/* Fourth step: the backgrounds lose colour, the letters grow in, then a white flash. */
int Ov022_AnimateGameOver(void) {
    int timer = gOv022_Allocator.gameOver.timer;
    int done = 0;
    Sprite *out[2];
    int counts[2] = {0, 0};
    SpriteMatrix matrix;
    u16 flashColours[16];
    GameOver *game = &gOv022_GameOver;
    int i, timeLeft, advance, x;
    short letter;
    Sprite *sprites;
    int count, affine, j;

    gOv022_Allocator.gameOver.timer = timer + ONE_FRAME;
    if (gOv022_Allocator.gameOver.timer > PALE_START && game->timer <= PALE_END) {
        Ov022_SetBackgroundSaturation(
            0x100 - ((game->timer - PALE_START) * 224) / (PALE_END - PALE_START));
    }

    /* x is the middle of a letter; the message is centred. */
    letter = gOv022_Messages[gSave.language].letters[0];
    x = 256 - game->messageWidth;
    setSpriteLists(out, game);
    x = (x + gOv022_LetterWidths[letter]) << 11;

    for (i = 0; i < MESSAGE_LETTERS; i++) {
        timeLeft = game->arrivals[i] - game->timer;
        letter = gOv022_Messages[gSave.language].letters[i];
        advance = letter == SPACE ? FX(4) : gOv022_LetterWidths[letter] << 11;
        if (i < MESSAGE_LETTERS - 1) {
            int next = gOv022_Messages[gSave.language].letters[i + 1];
            int half = next == SPACE ? FX(4) : gOv022_LetterWidths[next] << 11;
            advance += half;
        }
        /* Keep the array offset last so the compiler uses the same address calculation. */
        int *growLength = (int *)((char *)game + (u32)i * sizeof(int) + (u32)&((GameOver *)0)->growLengths);
        if (game->growLengths[(u32)i] == 0) {
            x += advance;
            continue;
        }
        if (timeLeft >= GROW_TIME) {
            x += advance;
            continue;
        }
        if (letter != SPACE) {
            sprites = out[0];
            /* The matrix goes from the screen to the picture, so a large value makes the letter
             * small: it grows from nothing to its width, and shrinks from twice its height. */
            if (timeLeft < 0) {
                matrix.a = FX(1);
                matrix.b = 0;
                matrix.c = 0;
                matrix.d = FX(1);
            } else {
                matrix.a = (GROW_TIME << 12) / (GROW_TIME - timeLeft);
                matrix.b = 0;
                matrix.c = 0;
                matrix.d = FX(1) - (timeLeft << 11) / *growLength;
                matrix.a = matrix.a < -0x80000 ? -0x80000 : matrix.a;
                matrix.a = matrix.a >= 0x7ffff ? 0x7ffff : matrix.a;
            }
            affine = NNS_G2dEntryOamManagerAffine(&game->screens[UPPER].manager, (int *)&matrix);
            count = Ov022_AddCellSprites(&game->screens[UPPER].manager, out, game->cells[i],
                x >> 12, LETTER_Y, affine);
            counts[0] += count;
            for (j = 0; j < count; j++) {
                sprites[j].attr01 = (sprites[j].attr01 & ~ATTR01_AFFINE_MASK)
                    | ATTR01_AFFINE_DOUBLE | (affine << 25);
            }
            if (timeLeft >= 0) {
                /* While it grows it has its own palette, which goes from red to its colours. */
                u16 *src = game->letterColours;
                u16 *dest = OBJ_PALETTE(0) + (i + 1) * 16;
                for (j = 0; j < 16; j++) {
                    int colour = *src++;
                    int result = colour & 31;
                    int blue = ((colour >> 10) & 31) * (GROW_TIME - timeLeft) / GROW_TIME;
                    int green = ((colour >> 5) & 31) * (GROW_TIME - timeLeft) / GROW_TIME;
                    result |= (u16)((blue & 31) << 10) | ((green & 31) << 5);
                    *dest++ = result;
                }
                for (j = 0; j < count; j++) {
                    sprites[j].attr01 &= ~ATTR01_MODE_MASK;
                    sprites[j].attr2 = (sprites[j].attr2 & ~ATTR2_PALETTE_MASK)
                        | ATTR2_PALETTE(i + 1);
                }
            }
        }
        x += advance;
    }

    if (game->timer >= FLASH_START) {
        if (game->timer < FLASH_END) {
            int amount = FLASH_END - game->timer;       /* becomes 0 to 255 and back to 0 */
            if (amount >= FRAMES(10)) {
                amount = ((FRAMES(20) - amount) * 255) / FRAMES(10);
            } else {
                amount = (amount * 255) / FRAMES(10);
            }
            Ov022_AdjustSaturation(game->letterColours, flashColours,
                ((u32)(u16)(0x100 - amount) << 16) | 16);
            Ov022_AdjustBrightness(flashColours, OBJ_PALETTE(0),
                ((u32)(u16)(amount + 0x100) << 16) | 16);
        } else {
            Copy32(game->letterColours, OBJ_PALETTE(0), PALETTE_SIZE);
        }
    }

    {
        Sprite *listSprites = game->screens[UPPER].sprites;
        SpriteManager *manager = &game->screens[UPPER].manager;
        for (i = 0; i < 2; i++) {
            if (counts[i] > 0) {
                NNS_G2dEntryOamManagerOam(manager, listSprites, (u16)counts[i]);
            }
            listSprites = (Sprite *)((char *)listSprites + sizeof(SpriteList));
            manager = (SpriteManager *)((char *)manager + sizeof(SpriteList));
        }
    }

    checkEnd(game, &done);
    if (done == 1) {
        Sound_FadeOut(SOUND_GROUP(0), 20);
        Sound_FadeOut(SOUND_GROUP(3), 20);
        gOv022_Allocator.gameOver.fadeLength = FRAMES(20);
        gOv022_Allocator.gameOver.timer = FRAMES(20);
    }
    return done;
}
