/* The two level numbers stand 4 pixels further left than in the European version. */
#include "../game/ov002_status.h"
#include "../game/ov002_oam.h"
#include "../game/ov002_duel_tables.h"
#include "../game/ov002_rewards.h"
#include "../game/scene2d.h"

extern unsigned int Player_GetNextLevelExp(int level);
extern void Ov002_DrawResultLabel(int x, int y, int tileOffset, int palette);

#define LINK_WIFI 2
#define USES_WIFI_LEVEL (Link_GetKind() == LINK_WIFI && gSharedState.opponentFriend < 0)
#define SPIRIT ((gSave.looks & 0x1f00000) >> 20)
#define DRAW NNS_G2dEntryOamManagerOam(&gOv002_BoardOamManager, &sprite, 1)

static inline void setPos(Ov002StatusSprite *p, int x, int y) {
    p->attr = (p->attr & 0xfe00ff00) | (y & 0xff) | ((x & 0x1ff) << 16);
}

static inline void setTile(Ov002StatusSprite *p, int offset) {
    p->tile = (p->tile & ~0x3ff) | (offset / 128);
}

/* Draws the sprites over the duel results: levels, the points missing for the next one, the
 * player's points, the scroll bar and the labels. Numbers are drawn from the last digit on. */
void Ov002_DrawDuelResults(Ov002Rewards *self) {
    Ov002StatusSprite sprite;
    u16 *level;
    u32 *experience;
    u16 index;
    int x, n;
    int shift;

    if (self->fade < 8) {
        return;
    }
    sprite.attr = 0x40000000;
    sprite.tile = 0x8000;
    level = USES_WIFI_LEVEL ? &gSave.wifiLevel : &gSave.level;
    experience = USES_WIFI_LEVEL ? &gSave.wifiExperience : &gSave.experience;
    n = *level;
    if ((u32)n > 99) {
        n = 99;
    }
    x = 0x62;
    do {
        setPos(&sprite, x, 0x7b);
        setTile(&sprite, 0x10900 + (n % 10) * 128);
        DRAW;
        x -= 10;
        n /= 10;
    } while (n != 0);
    {
        int cursor, value;
        value = Player_GetNextLevelExp(*level) - *experience;
        if (value < 0) {
            value = 0;
        }
        cursor = 0xc0;
        do {
            setPos(&sprite, cursor, 0x7b);
            setTile(&sprite, 0x10900 + (value % 10) * 128);
            DRAW;
            value /= 10;
            cursor -= 10;
        } while (value != 0);
    }
    if (SPIRIT) {
        u32 rank;
        int offset;
        int *points;
        index = SPIRIT;
        /* The original loads level and points from separate bases, one stride per spirit. */
        offset = (index - 1) * (int)sizeof(SavedSpirit);
        rank = ((SavedSpirit *)(&gSave.bytes[SAVE_OFFSET(spiritStates)] + offset))->level;
        if (rank > 2) {
            rank = 2;
        }
        points = (int *)(&gSave.bytes[SAVE_OFFSET(spiritStates[0].points)] + offset);
        n = rank + 1;
        x = 0x62;
        do {
            setPos(&sprite, x, 0x8b);
            setTile(&sprite, 0x10900 + (n % 10) * 128);
            DRAW;
            x -= 10;
            n /= 10;
        } while (n != 0);
        rank = ((SavedSpirit *)(&gSave.bytes[SAVE_OFFSET(spiritStates)] + offset))->level;
        n = *points;
        {
            int cursor, value;
            value = *(u16 *)((char *)gOv002_PhaseBarTouchedPath.levels[0].exp
                + index * 8 + rank * 2) - n;
            if (value < 0) {
                value = 0;
            }
            cursor = 0xc0;
            do {
                setPos(&sprite, cursor, 0x8b);
                setTile(&sprite, 0x10900 + (value % 10) * 128);
                DRAW;
                value /= 10;
                cursor -= 10;
            } while (value != 0);
        }
    }
    sprite.attr &= ~0xc00;
    sprite.tile = (sprite.tile & ~0xf000) | 0x9000;
    n = gSave.points;
    x = 0xc0;
    do {
        setPos(&sprite, x, 0x9b);
        setTile(&sprite, 0x10900 + (n % 10) * 128);
        DRAW;
        n /= 10;
        x -= 10;
    } while (n != 0);
    sprite.attr &= ~0xc00;
    sprite.tile = (sprite.tile & ~0xf000) | 0xb000;
    if (self->scroll > 0 || self->scrollable) {
        setPos(&sprite, 0xe0, 0x10);
        setTile(&sprite, 0x10300 + (self->held == 1) * 128);
        DRAW;
    }
    if (self->scroll + RESULT_WINDOW_HEIGHT < (self->rowCount << 4) || self->scrollable) {
        setPos(&sprite, 0xe0, 0x69);
        setTile(&sprite, 0x10300 + (self->held == 2) * 128);
        sprite.attr = (sprite.attr & 0xc1fffcff) | 0x20000000;
        DRAW;
    }
    if (self->scrollable) {
        setPos(&sprite, 0xe0, 0x39 * self->scroll / ((self->rowCount << 4) - RESULT_WINDOW_HEIGHT) +
                0x20);
        setTile(&sprite, 0x10300 + ((self->held == 3) + 2) * 128);
        DRAW;
    }
    self->held = 0;
    sprite.attr = 0x40004000;
    shift = 0;
    sprite.tile = 0xa000;
    if (gSave.language > 1) {
        shift = 1;
    }
    setPos(&sprite, 0x7a, shift + 0x78);
    setTile(&sprite, 0xf980);
    DRAW;
    setPos(&sprite, 0x7a, shift + 0x80);
    setTile(&sprite, 0xfa00);
    DRAW;
    setPos(&sprite, 0xcc, 0x80);
    setTile(&sprite, 0xfa80);
    DRAW;
    if (SPIRIT) {
        setPos(&sprite, 0x7a, shift + 0x88);
        setTile(&sprite, 0xf980);
        DRAW;
        setPos(&sprite, 0x7a, shift + 0x90);
        setTile(&sprite, 0xfa00);
        DRAW;
        setPos(&sprite, 0xcc, 0x90);
        setTile(&sprite, 0xfa80);
        DRAW;
    }
    Ov002_DrawResultLabel(0x80 - self->headingWidth / 2, 0, 0x10500, 7);
    Ov002_DrawResultLabel(0x1e, (gSave.language != 0) + 0x7c, 0x10e00, 8);
    Ov002_DrawResultLabel(0x1e, 0x9b, 0x11200, 9);
    if (SPIRIT) {
        Ov002_DrawResultLabel(0x1e, (gSave.language != 0) + 0x8c, 0x11600, 8);
    }
}
