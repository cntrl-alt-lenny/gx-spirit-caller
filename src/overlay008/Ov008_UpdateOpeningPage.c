#include "game/ov008_core.h"

enum { SOUND_CARD_MOVE = 0x33, SOUND_CARD_OPEN = 0x35, SOUND_FUSION2 = 0x3e, SOUND_SHINE2 = 0x4a,
    SOUND_LEVEL_UP = 0x57 };
#define MAX_JUMP 3                  /* rows, with L and R */

/* Is it one of the five frames in which the script turns a card? */
#define IS_CARD_FRAME_RARE(timer) \
    ((timer) == 351 || (timer) == 300 || (timer) == 248 || (timer) == 196 || (timer) == 144)
#define IS_CARD_FRAME(timer) \
    ((timer) == 411 || (timer) == 360 || (timer) == 308 || (timer) == 256 || (timer) == 204)
/* After the last card: the sound for the rarity, and the pack counts as open. */
#define RARITY_SOUND_FRAME_RARE 114
#define RARITY_SOUND_FRAME 174
#define OPENED_FRAME 45

/* One frame of the page. While no script runs it reads the pen and the keys: up, down, L and R move
 * between the packs, left and right between the cards, A opens a pack, X opens all, Y turns the
 * page of the card's text, and B leaves when all are open. While a script runs this plays its
 * sounds and marks the pack as open near the end; B skips it. Returns 1 when the player leaves. */
int Ov008_UpdateOpeningPage(void) {
    if (gOv008_OpeningPage.timer == 0 && gOv008_Shop.busy == 0) {
        if (Touch_IsReleased()) {
            if (gOv008_Shop.backTouched && gOv008_OpeningPage.openingAll == 0) {
                gOv008_Shop.backTouched = 0;
                PLAY_SOUND(SOUND_RETURN);
                return 1;
            }
            if (gOv008_OpeningPage.openAllTouched && gOv008_OpeningPage.allOpen == 0
                    && gOv008_OpeningPage.openingAll == 0) {
                gOv008_OpeningPage.openingAll = 1;
                PLAY_SOUND(SOUND_DECIDE);
            }
        } else if (Touch_IsHeld()) {
            Ov008_TouchOpeningPage();
        } else if (gKeys.repeated & KEY_DOWN) {
            if (gOv008_OpeningPage.row < (gOv008_OpeningPage.count > OPENING_ROWS
                    ? OPENING_ROWS - 1 : gOv008_OpeningPage.count - 1)) {
                gOv008_OpeningPage.row++;
                PLAY_SOUND(SOUND_CURSOR);
            } else if (gOv008_OpeningPage.first < gOv008_OpeningPage.count - OPENING_ROWS) {
                gOv008_OpeningPage.first++;
                Ov008_LoadScrolledPacksAndCards(1, 1);
                PLAY_SOUND(SOUND_CURSOR);
            }
            if (!IS_OPENED(CHOSEN_COPY)) {
                gOv008_OpeningPage.card = 0;
            }
        } else if (gKeys.repeated & KEY_UP) {
            if (gOv008_OpeningPage.row != 0) {
                gOv008_OpeningPage.row--;
                PLAY_SOUND(SOUND_CURSOR);
            } else if (gOv008_OpeningPage.first != 0) {
                gOv008_OpeningPage.first--;
                Ov008_LoadScrolledPacksAndCards(1, 0);
                PLAY_SOUND(SOUND_CURSOR);
            }
            if (!IS_OPENED(CHOSEN_COPY)) {
                gOv008_OpeningPage.card = 0;
            }
        } else if (gKeys.repeated & KEY_RIGHT) {
            if (IS_OPENED(CHOSEN_COPY)) {
                if (gOv008_OpeningPage.card == CARDS_IN_PACK) {
                    gOv008_OpeningPage.card = 0;
                } else {
                    gOv008_OpeningPage.card++;
                }
                PLAY_SOUND(SOUND_CURSOR);
            }
        } else if (gKeys.repeated & KEY_LEFT) {
            if (IS_OPENED(CHOSEN_COPY)) {
                if (gOv008_OpeningPage.card == 0) {
                    gOv008_OpeningPage.card = CARDS_IN_PACK;
                } else {
                    gOv008_OpeningPage.card--;
                }
                PLAY_SOUND(SOUND_CURSOR);
            }
        } else if (gKeys.repeated & KEY_A) {
            if (gOv008_OpeningPage.card == 0) {
                if (!IS_OPENED(CHOSEN_COPY) && gOv008_OpeningPage.openingAll == 0) {
                    Ov008_StartOpeningScript();
                    Ov008_OpenPack(CHOSEN_COPY);
                    PLAY_SOUND(SOUND_DECIDE);
                }
            }
        } else if (gKeys.repeated & KEY_B) {
            if (gOv008_OpeningPage.allOpen) {
                PLAY_SOUND(SOUND_RETURN);
                return 1;
            }
        } else if (gKeys.repeated & KEY_X) {
            if (gOv008_OpeningPage.allOpen == 0 && gOv008_OpeningPage.openingAll == 0) {
                gOv008_OpeningPage.openAllTouched = 1;
                gOv008_OpeningPage.openingAll = 1;
                PLAY_SOUND(SOUND_DECIDE);
            }
        } else if (gKeys.repeated & KEY_R) {
            if (gOv008_OpeningPage.first < gOv008_OpeningPage.count - OPENING_ROWS) {
                int rows = gOv008_OpeningPage.count - OPENING_ROWS - gOv008_OpeningPage.first;

                if (rows > MAX_JUMP) {
                    rows = MAX_JUMP;
                }
                gOv008_OpeningPage.first += rows;
                Ov008_LoadScrolledPacksAndCards(rows, 1);
                PLAY_SOUND(SOUND_CURSOR);
            }
            if (!IS_OPENED(CHOSEN_COPY)) {
                gOv008_OpeningPage.card = 0;
            }
        } else if (gKeys.repeated & KEY_L) {
            if (gOv008_OpeningPage.first != 0) {
                int rows = gOv008_OpeningPage.first;

                if (rows > MAX_JUMP) {
                    rows = MAX_JUMP;
                }
                gOv008_OpeningPage.first -= rows;
                Ov008_LoadScrolledPacksAndCards(rows, 0);
                PLAY_SOUND(SOUND_CURSOR);
            }
            if (!IS_OPENED(CHOSEN_COPY)) {
                gOv008_OpeningPage.card = 0;
            }
        } else if (gKeys.pressed & KEY_Y) {
            gOv008_OpeningPage.nextPage = 1;
        }
    }

    if (gOv008_OpeningPage.openingAll) {
        int number = gOv008_OpeningPage.next;

        if (number >= gOv008_OpeningPage.count) {
            gOv008_OpeningPage.openingAll = 0;
        } else {
            int copy = Ov008_GetBoughtCopy(number);
            int row = Ov008_GetBoughtPack(gOv008_OpeningPage.next);

            if (!(gOv008_Shop.packs[row].opened[Ov008_GetBoughtCopy(number) / 32]
                    & (1 << (copy % 32)))) {
                Ov008_OpenPack(gOv008_OpeningPage.next);
                MARK_OPENED(gOv008_OpeningPage.next);
            }
            gOv008_OpeningPage.next++;
        }
    }

    if (gOv008_OpeningPage.timer != 0) {
        gOv008_OpeningPage.timer--;
        switch (gOv008_OpeningPage.rarity) {
        case RARITY_RARE:
            if (IS_CARD_FRAME_RARE(gOv008_OpeningPage.timer)) {
                PLAY_SOUND(SOUND_CARD_OPEN);
            }
            if (gOv008_OpeningPage.timer == RARITY_SOUND_FRAME_RARE) {
                PLAY_SOUND(SOUND_SHINE2);
            }
            break;
        case RARITY_SUPER_RARE:
            if (IS_CARD_FRAME(gOv008_OpeningPage.timer)) {
                PLAY_SOUND(SOUND_CARD_OPEN);
            }
            if (gOv008_OpeningPage.timer == RARITY_SOUND_FRAME) {
                PLAY_SOUND(SOUND_FUSION2);
            }
            break;
        case RARITY_ULTRA_RARE:
            if (IS_CARD_FRAME(gOv008_OpeningPage.timer)) {
                PLAY_SOUND(SOUND_CARD_OPEN);
            }
            if (gOv008_OpeningPage.timer == RARITY_SOUND_FRAME) {
                PLAY_SOUND(SOUND_LEVEL_UP);
            }
            break;
        default:
            if (IS_CARD_FRAME(gOv008_OpeningPage.timer)) {
                PLAY_SOUND(SOUND_CARD_OPEN);
            }
            break;
        }

        switch (gOv008_OpeningPage.timer) {
        case OPENING_FRAMES - 1:
            Script_SetSharedValue(SHARED_FLAGS, Script_GetSharedValue(SHARED_FLAGS) | SHARED_FLAG_OPENING);
            PLAY_SOUND(SOUND_CARD_MOVE);
            break;
        case OPENING_FRAMES_RARE - 1:
            if (gOv008_OpeningPage.rarity == RARITY_RARE) {
                Script_SetSharedValue(SHARED_FLAGS, Script_GetSharedValue(SHARED_FLAGS) | SHARED_FLAG_OPENING);
                PLAY_SOUND(SOUND_CARD_MOVE);
            }
            break;
        case OPENED_FRAME:
            MARK_OPENED(CHOSEN_COPY);
            PLAY_SOUND(SOUND_CARD_MOVE);
            gOv008_OpeningPage.card = 1;
            break;
        case 0:
            Ov008_EndOpeningScript();
            break;
        }
        if (gKeys.pressed & KEY_B) {
            Ov008_EndOpeningScript();
            PLAY_SOUND(SOUND_UNABLE);
        }
    }
    Ov008_UpdateInfoForCard();
    return 0;
}
