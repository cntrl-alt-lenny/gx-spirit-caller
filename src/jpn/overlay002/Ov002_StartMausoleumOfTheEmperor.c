#include "../game/ov002_chain.h"

extern int gOv002_PlayerTypes[];
extern int Ov002_AskForNumberWithStep(int text, int secondText, int minimum, int maximum, int step);
extern void Ov002_QueueLoseLifePointsAsCost(int player, int amount);
extern int Ov002_GetNormalSummonOrSetMaskByMode(int player, int copy, int mode, int option);

int Ov002_StartMausoleumOfTheEmperor(Ov002Effect *effect) {
    int side = effect->player ^ effect->swapPlayer;
    unsigned int i;
    int costUnits, mask, first, last, threshold;
    Ov002Player *player;
    Ov002CardWord *entry;
    switch (EFFECTS.startState) {
    case 0:
        threshold = 1000;
        player = &gOv002_Duel.players[side & 1];
        mask = 0;
        first = 0;
        last = 0;
        for (costUnits = 1; costUnits <= 3; costUnits++) {
            if (player->lifePoints <= threshold) {
                break;
            }
            i = 0;
            if (i < player->handCount) {
                entry = player->hand;
                do {
                    if (Ov002_GetNormalSummonOrSetMaskByMode(side, entry->player + entry->index * 2,
                            1, costUnits)) {
                        mask |= 1 << costUnits;
                        if (first == 0) {
                            first = costUnits;
                        }
                        last = costUnits;
                    }
                    i++;
                    entry++;
                } while (i < player->handCount);
            }
            threshold += 1000;
        }
        if (mask != 0) {
            if (last == first || gOv002_PlayerTypes[side] == 1) {
                gOv002_Duel.dialogResult = last;
            } else {
                Ov002_AskForNumberWithStep(0x12d, 0x12e, first, last, (mask == 10) + 1);
            }
            EFFECTS.startState++;
            return 0;
        }
        break;
    case 1:
        effect->targets[0] = gOv002_Duel.dialogResult;
        Ov002_QueueLoseLifePointsAsCost(side, effect->targets[0] * 1000);
        break;
    }
    return 1;
}
