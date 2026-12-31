#include "../game/ov002_list_entries.h"
#include "../game/ov002_turn.h"
#include "../game/ov002_turn_view.h"
#include "../game/ov002_chain_state.h"
#include "../game/ov002_duel.h"
#include "../game/card_text.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_display_commands.h"
#include "../game/ov002_events.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_list_actions.h"
#include "../game/ov002_piles.h"
#include "../game/ov002_queue.h"
#include "../game/ov002_queue_moves.h"
#include "../game/ov002_request.h"
#include "../game/ov002_slot_stats.h"
#include "../game/ov002_summon_materials.h"
#include "../game/ov002_summon_rules.h"

struct Ov002CardWord;

/* Here target 1 of the effect holds a card id, 2 and 3 one card id for each side, 4 a count. */
typedef unsigned char u8;
extern int Card_GetDeckLimit(int id);
extern int Card_IsSpecialSummonOnly(int card);
extern int Card_CanSpecialSummonByEffect(int a);

extern void Ov002_StartSpecialSummon(int player, struct Ov002CardWord *card, int faceUp,
                                     int position, unsigned int sourceAndFlags);
int Ov002_ResolveInfernoRecklessSummon(Ov002Effect *self) {
    int n = gOv002_Chain.resolveValue;
    int player = n ^ self->player;
    switch (gOv002_Chain.resolveResult) {
    case 0x80:
        self->targets[2] = 0;
        self->targets[3] = 0;
        if (Ov002_CanSpecialSummon(1 - self->player) &&
            Ov002_CountFreeMonsterZones(1 - self->player)) {
            int i;
            data_ov002_022d008c.requestPlayer = 1 - self->player;
            for (i = 0; i <= 4; i++) {
                if (Ov002_FilterInfernoRecklessSummonMonster(1 - self->player, i, 0)) {
                    Ov002_RequestChooseEffectTarget(1 - self->player, self->id, 0);
                    return 0x7f;
                }
            }
        }
        return 0x7e;
    case 0x7f:
        Ov002_QueueShowTargetSlot((u8)gOv002_DuelRequestAndReply.reply[0],
                                  (u8)(gOv002_DuelRequestAndReply.reply[0] >> 8));
        self->targets[3] = Ov002_GetSlotCardId((u8)gOv002_DuelRequestAndReply.reply[0],
                                               (u8)(gOv002_DuelRequestAndReply.reply[0] >> 8));
        return 0x7e;
    case 0x7e:
        if (Ov002_CanSpecialSummon(self->player) && Ov002_CountFreeMonsterZones(self->player) &&
            Ov002_IsTargetStillThere(self, 0, 0)) {
            int target = Ov002_GetTargetSlot(self, 0);
            int player = (u8)target;
            int slot = (u8)((u16)target >> 8);
            int id = Ov002_GetSlotCardId(player, slot);
            if (gOv002_Duel.players[player & 1].slots[(short)slot].faceUp && Card_IsMonster(id) &&
                Card_CanSpecialSummonByEffect(id)) {
                self->targets[2] = Ov002_GetSlotCardId(player, slot);
            }
        }
        Ov002_BeginEventGroup();
        gOv002_Chain.resolveValue = 0;
        return 0x7d;
    case 0x7d:
        self->targets[1] = (&self->targets[2])[n];
        if (!self->targets[1]) {
            return 0x64;
        }
        self->targets[4] = Ov002_ListCards(player, self->id, self->targets[1]);
        gOv002_Chain.resolveValue2 = 0;
        if (!self->targets[4]) {
            Ov002_RequestCardPromptWithValue(player, self->id, 0);
            return 0x78;
        }
        if (Ov002_CountFreeMonsterZones(player) >= self->targets[4]) {
            return 0x7c;
        }
        Ov002_RequestCardPromptWithValue(player, self->id, 1);
        return 0x7a;
    case 0x7c:
        if (gOv002_Chain.resolveValue2 < self->targets[4]) {
            Ov002CardWord *p = &gOv002_CardListCards[gOv002_Chain.resolveValue2];
            int mode = player != self->player ? 2 : 0;
            Ov002_StartSpecialSummon(player, p, 1, mode, 0);
            gOv002_Chain.resolveValue2++;
            return 0x7c;
        }
        return 0x78;
    case 0x7a:
        if (gOv002_Chain.resolveValue2 < self->targets[4]) {
            Ov002CardWord *p = &gOv002_CardListCards[gOv002_Chain.resolveValue2];
            if ((u8)((u16)Ov002_FindCard(p->index * 2 + p->player) >> 8) == 11) {
                Ov002_SendHandCardToGrave(player, p, 0);
            }
            gOv002_Chain.resolveValue2++;
            return 0x7a;
        }
        Ov002_SendDeckCardsToGraveOrRemoveByName(player, self->targets[1], 1,
                                                 player != self->player ? 1 : 0);
        return 0x78;
    case 0x78: {
        int num = Ov002_CountOwnedOnFieldAndInGrave(player, self->targets[1]);
        if (num >= Card_GetDeckLimit(self->targets[1])) {
            return 0x75;
        }
        if (Card_IsSpecialSummonOnly(self->targets[1])) {
            return 0x75;
        }
        Ov002_QueueSetHandOpen(player, 1);
        return 0x77;
    }
    case 0x77:
        Ov002_RequestShowOtherDeck(1 - player);
        return 0x76;
    case 0x76:
        Ov002_QueueSetHandOpen(player, 0);
        return 0x75;
    case 0x75:
        Ov002_QueueDeckShuffle(player);
        return 0x64;
    case 0x64:
        if (++gOv002_Chain.resolveValue < 2) {
            return 0x7d;
        }
        Ov002_EndEventGroup();
        return 0;
    }
    return 0;
}
