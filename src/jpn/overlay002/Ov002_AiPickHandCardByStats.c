#include "../game/ov002_ai.h"

extern int Card_GetAttack(int id);
extern int Card_GetDefence(int id);
extern char data_ov002_022cf098[];

/* The unsigned hand index keeps the compiler from moving the best score to another register. */
int Ov002_AiPickHandCardByStats(int player, int (*filter)(int, int, unsigned int),
        int attackOrder, int defenceOrder) {
    unsigned int offset = (player & 1) * (int)sizeof(Ov002Player);
    unsigned int index;
    int id;
    Ov002CardWord *entry;
    int bestStat = -1;
    int bestIndex = -1;
    char *base;

    index = 0;
    if (index < *(unsigned int *)(data_ov002_022cf098 + offset)) {
        base = (char *)&DUEL + offset;
        entry = (Ov002CardWord *)(base + 0x120);
        do {
            if (filter(player, HAND, index)) {
                id = entry->id;
                int value = 0;
                if (attackOrder && defenceOrder) {
                    int attack = Card_GetAttack(id);
                    if (attack > Card_GetDefence(id)) {
                        value = Card_GetAttack(id);
                    } else {
                        value = Card_GetDefence(id);
                    }
                } else if (attackOrder) {
                    value = Card_GetAttack(id);
                } else if (defenceOrder) {
                    value = Card_GetDefence(id);
                }
                if (bestStat < 0) {
                    bestStat = value;
                    bestIndex = index;
                } else {
                    int update = 0;
                    if (attackOrder > 0 && value > bestStat) {
                        update = 1;
                    }
                    if (attackOrder < 0 && value < bestStat) {
                        update = 1;
                    }
                    if (defenceOrder > 0 && value > bestStat) {
                        update = 1;
                    }
                    if (defenceOrder < 0 && value < bestStat) {
                        update = 1;
                    }
                    if (update) {
                        if (attackOrder > 0 && value > bestStat) {
                            bestStat = value;
                        }
                        if (attackOrder < 0 && value < bestStat) {
                            bestStat = value;
                        }
                        bestIndex = index;
                        if (defenceOrder > 0 && value > bestStat) {
                            bestStat = value;
                        }
                        if (defenceOrder < 0) {
                            bestStat = value < bestStat ? value : bestStat;
                        }
                    }
                }
            }
            entry++;
            index++;
        } while (index < *(unsigned int *)(base + 0xc));
    }
    return bestIndex;
}
