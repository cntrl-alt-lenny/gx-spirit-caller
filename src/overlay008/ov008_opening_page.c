/* The opening page: its start, the copies that were bought and their cards.
 *
 * One file because the state is defined here: the original loads its address twice in a function,
 * and mwccarm does that only in the file that defines the object. */
#include "game/ov008_core.h"

OpeningPage gOv008_OpeningPage = {0};

/* Where the packs and their cards are, in pixels. */
#define PACKS_TOP 21
#define PACKS_HEIGHT 138            /* shared by up to three rows */
#define PACK_X 38
#define CARD_STEP 26

#define NO_SIGN 4                   /* instead of an ANIMATION_... for the rarity */

/* Deals the cards of a copy and loads their pictures: for the script, unless no script runs any
 * more, and for the page if its row is near the screen. */
void Ov008_OpenPack(int number) {
    GraphicsLoadRequest load;
    u16 *cards = gOv008_OpeningPage.cards + number * CARDS_IN_PACK;
    int i;

    Ov008_DealCards(cards, number);
    for (i = 0; i < CARDS_IN_PACK; i++) {
        if (gOv008_OpeningPage.openAllTouched == 0) {
            OS_SPrintf(gOv008_OpeningPage.paths[i], gOv008_PathCardTexture, cards[i]);
            /* Passing the address through a word preserves the original loop registers. */
            Script_SetPath(i + 2, (const char *)(u32)gOv008_OpeningPage.paths[i]);
            gOv008_OpeningPage.timer = OPENING_FRAMES;
            if (gOv008_OpeningPage.rarity == RARITY_RARE) {
                gOv008_OpeningPage.timer -= OPENING_FRAMES - OPENING_FRAMES_RARE;
            }
        }
        if (number >= gOv008_OpeningPage.first - 1
                && number < gOv008_OpeningPage.first + OPENING_SLOTS - 1) {
            GraphicsLoad_Init(&load);
            load.file = Card_LoadSmallPicture(cards[i]);
            load.layer = LAYER_DB_OBJ;
            load.tileOffset = TILES(((number % OPENING_SLOTS) * CARDS_IN_PACK + i) * 8
                + TILE_CARDS);
            load.useExtendedPalette = 1;
            load.extendedSlot = 7;
            GraphicsLoad_Run(&load);
            Memory_Free(load.file);
        }
    }
    gOv008_OpeningPage.opened++;
    if (gOv008_OpeningPage.opened == gOv008_OpeningPage.count) {
        gOv008_OpeningPage.allOpen = 1;
    }
}

/* Shows the card under the cursor on the upper screen, or nothing when it is on a pack. */
void Ov008_UpdateInfoForCard(void) {
    int column = gOv008_OpeningPage.card;

    if (column == 0) {
        Ov008_ShowCardInfo(0);
        gOv008_OpeningPage.nextPage = 0;
    } else {
        int number = CHOSEN_COPY;
        u16 *next = gOv008_OpeningPage.cards + number * CARDS_IN_PACK + column;
        int card = next[-1];

        Ov008_ShowCardInfo(1);
        Ov008_SetInfoCard(card, 0);
    }
    Ov008_UpdateCardText(gOv008_OpeningPage.nextPage);
    gOv008_OpeningPage.nextPage = 0;
}

/* The cursor around a pack or a card. */
void Ov008_DrawOpeningCursor(int row) {
    u32 rows = gOv008_OpeningPage.count;
    int half;
    int y;
    int card;

    if (rows > OPENING_ROWS) {
        rows = OPENING_ROWS;
    }
    half = PACKS_HEIGHT / (int)(rows * 2);
    y = PACKS_TOP;
    card = gOv008_OpeningPage.card;
    y += row * (half * 2);
    if (card == 0) {
        Ov008_DrawSmallPackCursor(PACK_X - 2, y + half - 22);
    } else {
        Ov008_DrawCardCursor((card - 1) * CARD_STEP + 71, y + half - 14);
    }
}

/* Draws the five cards of an open copy beside its pack, with a sign for the rarity and one for a
 * card that the player does not have. The cursor goes to a card that is touched. */
void Ov008_DrawCards(int packX, int packY, int number) {
    int i;
    int card;
    int x = packX + 25;
    int y = packY + 4;
    int slot;
    int sign;
    Sprite sprite;

    i = 0;
    do {
        slot = (number % OPENING_SLOTS) * CARDS_IN_PACK + i;
        card = gOv008_OpeningPage.cards[number * CARDS_IN_PACK + i];
        if (Card_WasObtained(card) == 0) {
            Ov008_AddSprites(x + 7, y - 2, SPRITES_RARITY, ANIMATION_NEW_CARD, 0, RARITY_PICTURE,
                RARITY_COLOURS, 0);
        }
        sprite.attr01 = ATTR01_32X32 | ATTR01_256_COLOURS | (u8)y | ATTR01_X(x + 3);
        sprite.attr2 = ((slot << 3) + TILE_CARDS) | ATTR2_PRIORITY(1) | ATTR2_PALETTE(1);
        COPY_SPRITE(&sprite);
        sign = Card_GetRarity(card);        /* counts the other way than RARITY_... */
        if (sign > 0) {
            switch (sign) {
            case 4:
                sign = ANIMATION_RARE;
                break;
            case 3:
                sign = ANIMATION_SUPER_RARE;
                break;
            case 1:
            case 2:
                sign = ANIMATION_ULTRA_RARE;
                break;
            default:
                sign = NO_SIGN;
                break;
            }
            if (sign < NO_SIGN) {
                Ov008_AddSprites(x + 9, y + 3, SPRITES_RARITY, sign, 0, RARITY_PICTURE,
                    RARITY_COLOURS, 1);
            }
        }
        if (Touch_IsHeld() && gOv008_OpeningPage.timer == 0
                && gOv008_OpeningPage.openingAll == 0) {
            if (Ov008_IsTouched(x + 9, y + 3, x + 29, y + 29)) {
                int oldRow = gOv008_OpeningPage.row;
                int oldCard = gOv008_OpeningPage.card;

                gOv008_OpeningPage.row = number - gOv008_OpeningPage.first;
                gOv008_OpeningPage.card = i + 1;
                if (oldRow != gOv008_OpeningPage.row || oldCard != gOv008_OpeningPage.card) {
                    PLAY_SOUND(SOUND_CURSOR);
                }
            }
        }
        x += CARD_STEP;
        i++;
    } while (i < CARDS_IN_PACK);
}

/* Draws the packs on the screen and the cards of the open ones. A pack that is touched gets the
 * cursor, and opens if it is still closed. */
void Ov008_DrawBoughtPacks(void) {
    u32 rows = gOv008_OpeningPage.count;
    int i;
    int top = PACKS_TOP;
    int half;
    Sprite sprite;

    if (rows > OPENING_ROWS) {
        rows = OPENING_ROWS;
    }
    half = PACKS_HEIGHT / (int)(rows * 2);
    for (i = 0; i < (int)rows; i++) {
        int slot = gOv008_OpeningPage.first % OPENING_SLOTS + i;
        int picture;
        int packY;
        int y = top + half;

        if (slot > OPENING_SLOTS - 1) {
            slot -= OPENING_SLOTS;
        }
        picture = slot * 12;
        packY = y - 20;
        sprite.attr01 = ATTR01_32X32 | ATTR01_256_COLOURS | ATTR01_X(PACK_X) | (u8)packY;
        sprite.attr2 = (picture + TILE_SMALL_PACKS) | ATTR2_PRIORITY(1);
        COPY_SPRITE(&sprite);
        sprite.attr2 = (picture + TILE_SMALL_PACKS + 8) | ATTR2_PRIORITY(1);
        sprite.attr01 = ATTR01_32X16 | ATTR01_256_COLOURS | ATTR01_X(PACK_X) | (u8)(y + 12);
        COPY_SPRITE(&sprite);
        if (Touch_IsHeld() && gOv008_OpeningPage.timer == 0
                && gOv008_OpeningPage.openingAll == 0) {
            if (Ov008_IsTouched(PACK_X, packY, PACK_X + 20, y + 20)) {
                int oldRow = gOv008_OpeningPage.row;
                int oldCard = gOv008_OpeningPage.card;

                gOv008_OpeningPage.row = i;
                gOv008_OpeningPage.card = 0;
                if (!IS_OPENED(CHOSEN_COPY) && gOv008_OpeningPage.openingAll == 0
                        && Touch_IsPressed()) {
                    Ov008_StartOpeningScript();
                    Ov008_OpenPack(CHOSEN_COPY);
                    PLAY_SOUND(SOUND_DECIDE);
                } else {
                    if (oldRow != gOv008_OpeningPage.row || oldCard != gOv008_OpeningPage.card) {
                        PLAY_SOUND(SOUND_CURSOR);
                    }
                }
            }
        }
        if (IS_OPENED(gOv008_OpeningPage.first + i)) {
            Ov008_DrawCards(PACK_X, packY, gOv008_OpeningPage.first + i);
        }
        top += half * 2;
    }
    for (i = 0; i < ANIMATION_NEW_CARD + 1; i++) {
        NNS_G2dTickCellAnimation(gOv008_Shop.spriteSets[SPRITES_RARITY].sprites[i], ONE_FRAME);
    }
}

/* Pays for everything that is ordered and sets the page up. */
int Ov008_InitOpeningPage(void) {
    GraphicsLoadRequest load;
    int i, slot;
    u32 total, planes;

    MIi_CpuClearFast(0, &gOv008_OpeningPage, sizeof(OpeningPage));
    planes = (REG_DB_DISPCNT & PLANES_MASK) >> 8;
    planes &= ~PLANE_BG3;
    planes |= PLANE_BG1;
    REG_DB_DISPCNT = (REG_DB_DISPCNT & ~PLANES_MASK) | PLANES(planes);

    gOv008_OpeningPage.next = 0;
    for (i = 0; i < PACKS; i++) {
        gOv008_OpeningPage.count += Ov008_GetOrderedCount(i);
    }
    for (slot = 0; slot < (gOv008_OpeningPage.count > OPENING_ROWS
            ? OPENING_ROWS + 1 : gOv008_OpeningPage.count); slot++) {
        Ov008_LoadSmallPackPicture(Ov008_GetBoughtPack(slot), slot);
    }

    GraphicsLoad_Init(&load);
    load.file = File_Load(gOv008_PathObjAnime, 4, 0);
    load.layer = LAYER_DB_OBJ;
    load.tileOffset = TILES(TILE_OPENING);
    load.useExtendedPalette = 1;
    load.paletteOffset = EXTENDED_PALETTE_SIZE * 3;
    GraphicsLoad_Run(&load);
    Memory_Free(load.file);

    total = gOv008_CopiesPage.total;
    gSave.points -= total;
    if (gOv008_Shop.fromTome) {
        if (0xffffffff - gSave.spentAtTome > total) {
            gSave.spentAtTome += total;
        } else {
            gSave.spentAtTome = 0xffffffff;
        }
    } else {
        if (0xffffffff - gSave.spentElsewhere > total) {
            gSave.spentElsewhere += total;
        } else {
            gSave.spentElsewhere = 0xffffffff;
        }
    }

    gOv008_OpeningPage.cards = Memory_AllocForGroup(
        gOv008_OpeningPage.count * (CARDS_IN_PACK * sizeof(u16)), 4, 0);
    G2x_SetPlaneBrightness(&REG_DB_BLDCNT, PLANE_BG0 | PLANE_BG1 | PLANE_BG2 | PLANE_BG3 | PLANE_OBJ, 0);
    REG_DB_DISPCNT &= ~WINDOWS_MASK;
    return 1;
}
