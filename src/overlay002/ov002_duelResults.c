#include "game/ov002_duel_tables.h"
struct Ov002Banner;
#include "game/ov002_rewards.h"
#include "game/ov002_banner.h"

#include "game/scene2d.h"
#include "game/oam_manager.h"
#include "game/ov002_view.h"

extern struct Ov002Banner gOv002_DuelBanner;
extern void PlayerTitle_Unlock(int title);
extern unsigned int Player_GetNextLevelExp(int level);
extern void Card_Give(int id, int count);
extern int Link_GetKind(void);
extern unsigned short Ov002_GetSpiritCardId(int spiritIndex);
extern int Ov002_IsDuelBannerActive(Ov002Banner *banner);
extern void Ov002_StartDuelBannerMode(Ov002Banner *banner, unsigned int mode, int index);
extern int Ov002_GetResultAmount(Ov002Rewards *p, int kind);
extern int Ov002_DrawResultRow(Ov002Rewards *rewards, int row, int line);

typedef struct { u32 attr; u16 tile; } ResultSprite;

extern u16 gSave_Level, gSave_WifiLevel;
extern u32 gSave_Experience, gSave_WifiExperience;    /* the second belongs to the Wi-Fi level */
extern SavedSpirit gSave_SpiritStates[];
/* Label on spiritStates[0].points. Successive points are one SavedSpirit apart. */
extern int gSave_SpiritStates_Points;
extern OamManager gOv002_BoardOamManager;

/* The first real thresholds are indexed by spirit number 1. */
Ov002PhaseAndLevels gOv002_PhaseBarTouchedPath = {
    "/Duel2D/Phase_tuch.LZ5bg",
    {
        { 0, { 0, 0, 0 } },
        { 4, { 110, 240, 0 } },
        { 1, { 40, 90, 0 } },
        { 1, { 40, 90, 0 } },
        { 3, { 80, 180, 0 } },
        { 2, { 60, 130, 0 } },
        { 3, { 80, 180, 0 } },
        { 4, { 110, 240, 0 } },
        { 3, { 80, 180, 0 } },
        { 2, { 60, 130, 0 } },
        { 4, { 110, 240, 0 } },
        { 2, { 60, 130, 0 } },
        { 3, { 80, 180, 0 } },
        { 4, { 110, 240, 0 } },
        { 4, { 110, 240, 0 } },
        { 3, { 80, 180, 0 } },
        { 3, { 80, 180, 0 } },
    }
};

void Ov002_UpdateDuelResults(Ov002Rewards *p) {
    u32 *spiritExp;
    int spiritNumber;
    SavedSpirit *spirit;
    int busy;
    unsigned long spiritIndex;
    u16 *level;
    u32 *exp;
    int value, rowsUsed, next;

    if (p->stage <= RESULT_POINTS) {
        if (Link_GetKind() == 2 && gSharedState.opponentFriend < 0) {
            level = &gSave.wifiLevel;
        } else {
            level = &gSave.level;
        }
        if (Link_GetKind() == 2 && gSharedState.opponentFriend < 0) {
            exp = &gSave.wifiExperience;
        } else {
            exp = &gSave.experience;
        }
        spiritNumber = (u16)((gSave.looks & 0x1f00000) >> 20);
        spiritIndex = spiritNumber - 1;
        /* Matching needs both bases here. With spirit number zero the row is never read. */
        spirit = &gSave.spiritStates[spiritIndex];
        spiritExp = (u32 *)&gSave.spiritStates[0].points;
        busy = 0;
        if (p->scroll + RESULT_WINDOW_HEIGHT < p->rowCount * 16) {
            p->scroll += 2;
            busy = 1;
        }
        if (p->delay != 0) {
            p->delay--;
            busy = 1;
        } else if (Ov002_IsDuelBannerActive(&gOv002_DuelBanner) != 0) {
            busy = 1;
        } else if (p->remaining != 0 && p->stage == RESULT_PLAYER_EXP) {
            p->remaining--;
            (*exp)++;
            if (p->remaining % 8 == 0) {
                Sound_PlayEffect(64, -1, 0, 1);
            }
            if (Player_GetNextLevelExp(*level) <= *exp && *level < 99) {
                (*level)++;
                *exp = 0;
                p->levelsGained++;
                Ov002_StartDuelBannerMode(&gOv002_DuelBanner, BANNER_LEVEL_UP, 0);
            }
            busy = 1;
        } else if (p->remaining != 0 && p->stage == RESULT_SPIRIT_EXP) {
            p->remaining--;
            spiritExp[spiritIndex * 2]++;
            if (p->remaining % 8 == 0) {
                Sound_PlayEffect(64, -1, 0, 1);
            }
            u16 *levels = gOv002_PhaseBarTouchedPath.levels[spiritNumber].exp;
            if (levels[spirit->level] <= spiritExp[spiritIndex * 2] &&
                    spirit->level < 2) {
                spirit->level++;
                spiritExp[spiritIndex * 2] = 0;
                Ov002_StartDuelBannerMode(&gOv002_DuelBanner, BANNER_LEVEL_UP, 0);
                Card_Give(Ov002_GetSpiritCardId(spiritIndex), 1);
            }
            busy = 1;
        } else if (p->remaining != 0 && p->stage == RESULT_POINTS) {
            if (Touch_IsPressed() != 0 || (gKeys.pressed & KEY_A)) {
                gSave.points += p->remaining;
                p->remaining = 0;
            } else {
                p->remaining--;
                gSave.points++;
            }
            if (gSave.points >= 100000) {
                PlayerTitle_Unlock(8);
            }
            if (p->remaining % 8 == 0) {
                Sound_PlayEffect(64, -1, 0, 1);
            }
            busy = 1;
        }
        if (busy) {
            p->held = 0;
        } else if (p->stage == RESULT_POINTS) {
            p->stage++;
        } else if (gSharedState.frame % 24 == 0) {
            for (; p->stage < RESULT_POINTS; p->stage++) {
                value = Ov002_GetResultAmount(p, p->stage + 1);
                if (p->stage < 3 || p->stage + 1 == RESULT_POINTS || value != 0) {
                    rowsUsed = Ov002_DrawResultRow(p, p->rowCount, p->stage + 1);
                    if (p->stage == 0) {
                        if (*level < 99) {
                            p->remaining = value;
                            p->delay = 60;
                        } else {
                            p->remaining = 0;
                            p->delay = 0;
                        }
                    } else {
                        next = p->stage + 1;
                        if (next == RESULT_SPIRIT_EXP) {
                            if (((gSave.looks & 0x1f00000) >> 20) == 0) {
                                p->stage = next;
                                break;
                            }
                            if (spirit->level < 2) {
                                p->remaining = value;
                                p->delay = 60;
                            } else {
                                p->remaining = 0;
                                p->delay = 0;
                            }
                        } else if (next == RESULT_POINTS) {
                            p->remaining = value;
                            p->delay = 30;
                        } else {
                            p->total += value;
                        }
                    }
                    p->rows[p->rowCount++] = p->stage + 1;
                    if (rowsUsed > 1) {
                        p->rows[p->rowCount++] = (p->stage + 1) | RESULT_CONTINUATION;
                    }
                    p->stage++;
                    if (p->stage + 1 < RESULT_POINTS && p->rowCount >= 91) {
                        p->stage = 116;
                    }
                    Sound_PlayEffect(70, -1, 0, 1);
                    break;
                }
            }
        }
        value = gOv002_DuelScene.inputDelay;
        if (value < 2) {
            value = 2;
        }
        gOv002_DuelScene.inputDelay = value;
        if (busy == 0) {
            p->held = 2;
        }
    } else {
        if (p->scroll > 0 && p->held == 1) {
            p->scroll -= 2;
        }
        if (p->scroll + RESULT_WINDOW_HEIGHT < p->rowCount * 16 && p->held == 2) {
            p->scroll += 2;
        }
        if (p->scroll < p->previousScroll) {
            int i = p->scroll / 16;
            int end = p->previousScroll / 16;
            if (end >= i + 16) {
                end = i + 16;
            }
            for (; i < end; i++) {
                Ov002_DrawResultRow(p, i, p->rows[i]);
            }
        } else if (p->scroll > p->previousScroll) {
            int i = (p->scroll + (RESULT_WINDOW_HEIGHT - 1)) / 16;
            int end = i - 16;
            if (end <= (p->previousScroll + (RESULT_WINDOW_HEIGHT - 1)) / 16) {
                end = (p->previousScroll + (RESULT_WINDOW_HEIGHT - 1)) / 16;
            }
            for (; i > end; i--) {
                Ov002_DrawResultRow(p, i, p->rows[i]);
            }
        }
    }
    p->previousScroll = p->scroll;
}

void Ov002_DrawResultLabel(int x, int y, int tileOffset, int palette) {
    ResultSprite sprite;
    int i;
    int init = 0x80004000;

    sprite.attr = init;
    sprite.tile = palette << 12;
    for (i = 0; i < 4; i++) {
        sprite.attr = (sprite.attr & 0xfe00ff00) | (y & 0xff) | ((x & 0x1ff) << 16);
        sprite.tile = (sprite.tile & (init >> 21)) | ((tileOffset + i * 0x100) / 128);
        NNS_G2dEntryOamManagerOam(&gOv002_BoardOamManager, &sprite, 1);
        x += 0x20;
    }
}

#define LINK_WIFI 2
#define USES_WIFI_LEVEL (Link_GetKind() == LINK_WIFI && gSharedState.opponentFriend < 0)
#define SPIRIT ((gSave.looks & 0x1f00000) >> 20)
#define DRAW NNS_G2dEntryOamManagerOam(&gOv002_BoardOamManager, &sprite, 1)

static inline void setPos(ResultSprite *p, int x, int y) {
    p->attr = (p->attr & 0xfe00ff00) | (y & 0xff) | ((x & 0x1ff) << 16);
}

static inline void setTile(ResultSprite *p, int offset) {
    p->tile = (p->tile & ~0x3ff) | (offset / 128);
}

/* Draws the sprites over the duel results: levels, the points missing for the next one, the
 * player's points, the scroll bar and the labels. Numbers are drawn from the last digit on. */
void Ov002_DrawDuelResults(Ov002Rewards *self) {
    ResultSprite sprite;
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
    level = USES_WIFI_LEVEL ? &gSave_WifiLevel : &gSave_Level;
    experience = USES_WIFI_LEVEL ? &gSave_WifiExperience : &gSave_Experience;
    n = *level;
    if ((u32)n > 99) {
        n = 99;
    }
    x = 0x66;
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
        /* The state and points labels refer to the same SavedSpirit rows. */
        u32 rank;
        int *points;
        index = SPIRIT;
        rank = *(u16 *)((char *)gSave_SpiritStates + (index - 1) * (int)sizeof(SavedSpirit));
        if (rank > 2) {
            rank = 2;
        }
        points = (int *)((char *)&gSave_SpiritStates_Points
                + (index - 1) * (int)sizeof(SavedSpirit));
        n = rank + 1;
        x = 0x66;
        do {
            setPos(&sprite, x, 0x8b);
            setTile(&sprite, 0x10900 + (n % 10) * 128);
            DRAW;
            x -= 10;
            n /= 10;
        } while (n != 0);
        rank = *(u16 *)((char *)gSave_SpiritStates + (index - 1) * (int)sizeof(SavedSpirit));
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
