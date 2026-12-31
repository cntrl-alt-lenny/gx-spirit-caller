/* This function is the same in all regions. It has its own file because its neighbour,
 * Ov002_DrawDuelResults, puts two numbers elsewhere than the European version. */
#include "../game/ov002_duel_tables.h"
#include "../game/card_text.h"
#include "../game/ov002_rewards.h"
#include "../game/ov002_banner.h"
#include "../game/scene2d.h"
#include "../game/ov002_view.h"

extern unsigned int Player_GetNextLevelExp(int level);
extern void Card_Give(int id, int count);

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
