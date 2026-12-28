#include "../game/ov002_summon.h"
#include "../game/ov002_chain.h"

extern int Ov002_FindInHand(int player, u32 copy);
extern int Ov002_CountFreeMonsterZones(int player);
extern int Ov002_FindFreeMonsterZone(int player);
extern int Ov002_CanSpecialSummon(int player);
extern void Ov002_QueueAddSlotEffect(int player, int slot, unsigned short effectKey,
        int kindAndParameter,
        unsigned short value);
extern int Ov002_ReturnSlotToOpposingDeck(Ov002Effect *effect, int player, int slot);
extern int Ov002_DealEffectDamage(Ov002Effect *effect, int side, int amount);
extern void Ov002_DestroyHandCard(int player, int index, const Ov002CardWord *card, int opposing);
extern void Ov002_AddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);
extern void Ov002_QueueDeckShuffle(int player);
extern void Ov002_StartSpecialSummon(int player, Ov002CardWord *card, int faceUp, int position,
        u32 sourceAndFlags);

int Ov002_ResolveParasiteParacide(Ov002Effect *self) {
    if (self->category != 2) {
        int side = self->player;
        int slot = self->slot;
        Ov002CardWord *entry = &gOv002_Duel.players[side & 1].slots[slot].card;
        if (self->copy != COPY_AT(entry)) {
            return 0;
        }
        if (gOv002_Duel.players[side & 1].slots[slot].faceUp == 0) {
            return 0;
        }
        Ov002_AddPlayerEffect(1 - side, self->id, 5, self->copy);
        Ov002_ReturnSlotToOpposingDeck(self, self->player, self->slot);
        Ov002_QueueDeckShuffle(1 - self->player);
    } else {
        int handIndex;
        int freeSlot;
        Ov002CardWord *record;
        switch (EFFECTS.resolveResult) {
        case 0x80:
            handIndex = Ov002_FindInHand(self->player, self->copy);
            if (handIndex >= 0) {
                if (Ov002_CountFreeMonsterZones(self->player) == 0 ||
                        Ov002_CanSpecialSummon(self->player) == 0) {
                    Ov002_DestroyHandCard(self->player, handIndex,
                            &gOv002_Duel.players[self->player & 1].hand[handIndex], 0);
                    return 0;
                }
                EFFECTS.targetIndex = handIndex;
                return 0x7f;
            }
            return 0;
        case 0x7f:
            freeSlot = Ov002_FindFreeMonsterZone(self->player);
            handIndex = EFFECTS.targetIndex;
            record = &gOv002_Duel.players[self->player & 1].hand[handIndex];
            EFFECTS.dieAttempt = freeSlot;     /* keeps the zone for the next step */
            Ov002_StartSpecialSummon(self->player, record, 1, SUMMON_DEFENCE, 1);
            return 0x7e;
        case 0x7e:
            Ov002_QueueAddSlotEffect(self->player, EFFECTS.dieAttempt, self->id, 5, self->player);
            Ov002_DealEffectDamage(self, self->player, 1000);
            return 0;
        }
    }
    return 0;
}
