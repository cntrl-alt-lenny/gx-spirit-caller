#include "../game/ov002_chain.h"

extern int Ov002_GetHandSendCostCount(unsigned short *p);
extern int Ov002_HasSendableHandCost(int player, int remaining, int excluded, int check, int kind);
extern int func_ov002_0220d3e0(Ov002Effect *effect, Ov002Effect *unusedContext);

/* The hand must pay the send cost without this card. func_ov002_0220d3e0 then checks that the
 * player can Special Summon and has a card in the Deck or one to list. */
int Ov002_CanActivateTranscendentWings(Ov002Effect *effect, Ov002Effect *context) {
    int count = Ov002_GetHandSendCostCount(&effect->id);
    if (Ov002_HasSendableHandCost(effect->player, count, effect->copy, 0, 0) == 0) {
        return 0;
    }
    return func_ov002_0220d3e0(effect, context);
}
