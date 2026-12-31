#include "../game/ov002_rewards.h"
#include <nnsys/g2d.h>

typedef unsigned int u32;
typedef unsigned short u16;
typedef struct { u16 from, to, current; } Area;
typedef struct { int index; Area slots, extra; u16 id; int active; } State;
typedef struct { u32 attr; u16 tile; } Sprite;

/* The part of SharedState that is read here. */
typedef struct { char pad0[0xbac]; int opponentFriend; } Work;     /* negative: not a friend */
typedef struct {
    int unk0;
    u32 language : 3; u32 : 29;
    char pad8[0xa58];
    int points;
    u32 spirit;            /* its number is bits 20 to 24; 0 for none */
} Save;
typedef struct { u16 level, unk2; int points; } Spirit;

extern Work gSharedState;
extern Save gSave[];                /* one object; only the array form matches */
extern u16 gSave_Level, gSave_WifiLevel;
extern int gSave_Experience, gSave_WifiExperience;    /* the second belongs to the Wi-Fi level */
extern Spirit gSave_SpiritStates[];
extern struct { int points, next; } gSave_SpiritStates_Points[];  /* the .points of each spirit */
extern u16 gOv002_SpiritLevelExpThresholds[][4];        /* points needed, by spirit and level */
extern State gOv002_BoardOamManager;
extern unsigned int Player_GetNextLevelExp(int level);
extern int Link_GetKind(void);
extern void Ov002_DrawResultLabel(int x, int y, int tileOffset, int palette);

#define LINK_WIFI 2
#define USES_WIFI_LEVEL (Link_GetKind() == LINK_WIFI && gSharedState.opponentFriend < 0)
#define SPIRIT ((gSave->spirit & 0x1f00000) >> 20)
#define DRAW NNS_G2dEntryOamManagerOam(&gOv002_BoardOamManager, &sprite, 1)

static inline void setPos(Sprite *p, int x, int y) {
    p->attr = (p->attr & 0xfe00ff00) | (y & 0xff) | ((x & 0x1ff) << 16);
}

static inline void setTile(Sprite *p, int offset) {
    p->tile = (p->tile & ~0x3ff) | (offset / 128);
}

/* Draws the sprites over the duel results: levels, the points missing for the next one, the
 * player's points, the scroll bar and the labels. Numbers are drawn from the last digit on. */
void Ov002_DrawDuelResults(Ov002Rewards *self) {
    Sprite sprite;
    u16 *level;
    int *experience;
    u16 index;
    int x, n;
    int shift;

    if (self->fade < 8) {
        return;
    }
    sprite.attr = 0x40000000;
    sprite.tile = 0x8000;
    level = USES_WIFI_LEVEL ? &gSave_WifiLevel : &gSave_Level;
    experience = USES_WIFI_LEVEL ? &gSave_WifiExperience : &gSave_Experience;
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
        /* The rows are reached by byte offset; indexing them does not match. */
        u32 rank;
        int *points;
        index = SPIRIT;
        rank = *(u16 *)((char *)gSave_SpiritStates + (index - 1) * 8);
        if (rank > 2) {
            rank = 2;
        }
        points = (int *)((char *)gSave_SpiritStates_Points + (index - 1) * 8);
        n = rank + 1;
        x = 0x62;
        do {
            setPos(&sprite, x, 0x8b);
            setTile(&sprite, 0x10900 + (n % 10) * 128);
            DRAW;
            x -= 10;
            n /= 10;
        } while (n != 0);
        rank = *(u16 *)((char *)gSave_SpiritStates + (index - 1) * 8);
        n = *points;
        {
            int cursor, value;
            value = *(u16 *)((char *)gOv002_SpiritLevelExpThresholds + index * 8 + rank * 2) - n;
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
    n = gSave->points;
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
    if (gSave->language > 1) {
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
    Ov002_DrawResultLabel(0x1e, (gSave->language != 0) + 0x7c, 0x10e00, 8);
    Ov002_DrawResultLabel(0x1e, 0x9b, 0x11200, 9);
    if (SPIRIT) {
        Ov002_DrawResultLabel(0x1e, (gSave->language != 0) + 0x8c, 0x11600, 8);
    }
}
