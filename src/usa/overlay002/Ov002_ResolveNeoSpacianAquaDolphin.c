#include "game/ov002_choice_ids.h"
#include "../game/ov002_duel.h"
#include "../game/ov002_effect.h"

struct State { char pad[0x5a8]; int state; };
extern struct State gOv002_Chain;

extern int Card_GetAttackOrUnknown(int id);
extern void Ov002_ShowPrompt(int player, int text);
extern int Ov002_CountMonstersInHand(int player);
extern int Ov002_GetSlotAttack(int player, int slot);
extern int Ov002_DealEffectDamage(Ov002Effect *effect, int side, int amount);
extern void Ov002_DestroyHandCard(int player, int index, const Ov002CardWord *card, int opposing);
extern void Ov002_QueueSetHandOpen(int player, int open);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);
extern void Ov002_RequestChooseOtherHandCard(int player, int effectId, int reveal);
int Ov002_ResolveNeoSpacianAquaDolphin(Ov002Effect *p) {
    int i, slot, value;
    switch (gOv002_Chain.state) {
    case 0x80:
        if (gOv002_Duel.players[(1-p->player)&1].handCount == 0) return 0;
        if (Ov002_CountMonstersInHand(1-p->player) == 0) {
            Ov002_QueueSetHandOpen(1-p->player, 1);
            return 0x6e;
        }
        Ov002_RequestChooseOtherHandCard(p->player, p->id, 1);
        return 0x7f;
    case 0x7f:
        slot = gOv002_Duel.replyValues[0];
        value = Card_GetAttackOrUnknown(gOv002_Duel.players[(1-p->player)&1].hand[slot].id);
        if (value != 0xffff) {
            for (i=0; i<=4; i++) {
                if (gOv002_Duel.players[p->player&1].slots[i].card.id != 0 && gOv002_Duel.players[p->player&1].slots[i].active != 0) {
                    if (Ov002_GetSlotAttack(p->player, i) >= value) {
                        Ov002_BeginEventGroup();
                        Ov002_DestroyHandCard(1-p->player, slot, &gOv002_Duel.players[(1-p->player)&1].hand[slot], 1);
                        Ov002_DealEffectDamage(p, 1-p->player, 0x1f4);
                        Ov002_EndEventGroup();
                        return 0;
                    }
                }
            }
        }
        Ov002_DealEffectDamage(p, p->player, 0x1f4);
        return 0;
    case 0x6e:
        Ov002_ShowPrompt(p->player, MSG_NO_HAND_TARGET);
        return 0x64;
    case 0x64:
        Ov002_QueueSetHandOpen(1-p->player, 0);
        return 0;
    }
    return 0;
}
