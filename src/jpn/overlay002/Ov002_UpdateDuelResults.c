struct Ov002Banner;
#include "../game/ov002_rewards.h"
#include "../game/ov002_banner.h"

typedef unsigned long u32;
typedef unsigned short u16;

extern int gSharedState[];
extern u16 gKeys[];
typedef struct { u16 level; u16 pad; u32 exp; } SpiritLevel;
typedef struct {
    char pad0[0xa52];
    u16 level;
    u32 exp;
    u16 otherLevel;
    u32 otherExp;
    u32 points;
    u32 flags;
    char pada68[0x18];
    SpiritLevel spirits[16];
} Save;
extern Save gSave;
extern u16 gOv002_SpiritLevelExpThresholds[][4];
extern struct Ov002Banner gOv002_DuelBanner;
extern int gOv002_DuelScene[];
extern unsigned int Touch_IsPressed(void);
extern void PlayerTitle_Unlock(int title);
extern unsigned int Player_GetNextLevelExp(int level);
extern void Card_Give(int id, int count);
extern int Link_GetKind(void);
struct SoundEntry;
extern struct SoundEntry *Sound_PlayEffect(int sound, int slot, int value, int flags);
extern unsigned short Ov002_GetSpiritCardId(int spiritIndex);
extern int Ov002_IsDuelBannerActive(struct Ov002Banner *banner);
extern void Ov002_StartDuelBannerMode(struct Ov002Banner *banner, unsigned int mode, int index);
extern int Ov002_GetResultAmount(Ov002Rewards *p, int kind);
extern int Ov002_DrawResultRow(Ov002Rewards *rewards, int row, int line);

void Ov002_UpdateDuelResults(Ov002Rewards *p) {
    u32 *spiritExp;
    int spiritNumber;
    SpiritLevel *spirit;
    int busy;
    u32 spiritIndex;
    u16 *level;
    u32 *exp;
    int value, rowsUsed, next;

    if (p->stage <= RESULT_POINTS) {
        if (Link_GetKind() == 2 && gSharedState[0x2eb] < 0) {
            level = &gSave.otherLevel;
        } else {
            level = &gSave.level;
        }
        if (Link_GetKind() == 2 && gSharedState[0x2eb] < 0) {
            exp = &gSave.otherExp;
        } else {
            exp = &gSave.exp;
        }
        spiritNumber = (u16)((gSave.flags & 0x1f00000) >> 20);
        spiritIndex = spiritNumber - 1;
        spirit = &gSave.spirits[spiritIndex];
        spiritExp = &gSave.spirits[0].exp;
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
            if (Player_GetNextLevelExp(*level) <= * exp && *level < 99) {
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
            if (gOv002_SpiritLevelExpThresholds[spiritNumber][spirit->level] <= spiritExp[spiritIndex * 2] &&
                    spirit->level < 2) {
                spirit->level++;
                spiritExp[spiritIndex * 2] = 0;
                Ov002_StartDuelBannerMode(&gOv002_DuelBanner, BANNER_LEVEL_UP, 0);
                Card_Give(Ov002_GetSpiritCardId(spiritIndex), 1);
            }
            busy = 1;
        } else if (p->remaining != 0 && p->stage == RESULT_POINTS) {
            if (Touch_IsPressed() != 0 || (gKeys[0x2a] & 1)) {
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
        } else if (gSharedState[14] % 24 == 0) {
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
                            if (((gSave.flags & 0x1f00000) >> 20) == 0) {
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
        value = gOv002_DuelScene[0x35];
        if (value < 2) {
            value = 2;
        }
        gOv002_DuelScene[0x35] = value;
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
