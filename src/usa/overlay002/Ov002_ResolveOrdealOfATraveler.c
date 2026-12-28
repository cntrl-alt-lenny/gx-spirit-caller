#include "../game/ov002_chain.h"
#include "../game/ov002_battle.h"

extern unsigned int Card_GetType(int id);
extern int Card_IsMonster(int id);
extern void Ov002_ShowOpponentSelection(int player, int selection);
extern int Ov002_ReturnSlotToHand(Ov002Effect *effect, int player, int slot);
extern void Ov002_QueueShowHandCard(int player, int copy);
extern int Ov002_GetEffectOptionMessage(int id, int index);
extern void Ov002_RequestRandomHandChoice(int player, int removeCount);
extern void Ov002_RequestCardPromptWithValue(int player, int effectId, int value);

int Ov002_ResolveOrdealOfATraveler(Ov002Effect *effect) {
    switch (EFFECTS.resolveResult) {
    case 0x80:
        if (DUEL.players[effect->player & 1].handCount == 0) return 0;
        Ov002_RequestRandomHandChoice(effect->player, 0);
        return 0x7f;
    case 0x7f:
        EFFECTS.targetIndex = DUEL.replyValues[0];
        Ov002_RequestCardPromptWithValue(1 - effect->player, effect->id, DUEL.replyValues[0]);
        return 0x7e;
    case 0x7e:
        Ov002_ShowOpponentSelection(effect->player,
                Ov002_GetEffectOptionMessage(effect->id, DUEL.replyValues[0]));
        return 0x7d;
    case 0x7d: {
        int id, ok;
        Ov002_QueueShowHandCard(effect->player,
                COPY(DUEL.players[effect->player & 1].hand[EFFECTS.targetIndex]));
        id = DUEL.players[effect->player & 1].hand[EFFECTS.targetIndex].id;
        ok = 0;
        switch (DUEL.replyValues[0]) {
        case 0: ok = Card_IsMonster(id); break;
        case 1: ok = Card_GetType(id) == CARD_TYPE_SPELL; break;
        case 2: ok = Card_GetType(id) == CARD_TYPE_TRAP; break;
        }
        if (!ok) Ov002_ReturnSlotToHand(effect, BATTLE.player, BATTLE.slot);
        return 0;
    }
    }
    return 0;
}
