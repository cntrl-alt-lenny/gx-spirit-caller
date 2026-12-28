#include "../game/ov002_effect_steps.h"

extern int Ov002_CountFreeMonsterZones(int player);
extern int Ov002_CanSpecialSummon(int player);
extern void Ov002_RequestGraveCardChoice(int player, int effectId, int filter);
extern int Ov002_FindInGrave(int player, int copy);

int Ov002_ChooseGraveTargetsForBothPlayers(Ov002Effect *effect) {
    int player = DUEL.turnPlayer ^ EFFECTS.handlerState;

    switch (EFFECTS.choiceState) {
    case 0:
        EFFECTS.handlerState = 0;
        EFFECTS.choiceState++;
        return 0;
    case 1:
        if (Ov002_CountFreeMonsterZones(player) && Ov002_CanSpecialSummon(player) &&
                Ov002_CountListableCards(player, effect->id, effect->copy)) {
            Ov002_RequestGraveCardChoice(player, effect->id, effect->copy);
            EFFECTS.choiceState++;
        } else {
            EFFECTS.choiceState += 2;
        }
        return 0;
    case 2: {
        int idx = Ov002_FindInGrave(player, DUEL.replyValues[0]);
        Ov002CardWord *slots = DUEL.players[player & 1].grave;
        Ov002_AddListTarget(effect, slots[idx].player, GRAVE, slots[idx].index * 2 +
                slots[idx].player);
        EFFECTS.choiceState++;
        return 0;
    }
    case 3:
        if (++EFFECTS.handlerState >= 2) {
            EFFECTS.choiceState++;
        } else {
            EFFECTS.choiceState = 1;
        }
        return 0;
    default:
        return 1;
    }
}
