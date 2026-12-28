#include "../game/ov002_chain.h"

extern int Ov002_FindInHand(u32 player, u32 copy);
extern int Ov002_CountFreeMonsterZones(int arg0);
extern int Ov002_FindFreeMonsterZone(int arg0);
extern int Ov002_CanSpecialSummon(int a);
extern void Ov002_QueueAddSlotEffect(int player, int slot, unsigned short effect, int kind,
        unsigned short value);
extern int Ov002_ReturnSlotToOpposingDeck(Ov002Effect *effect, int player, int slot);
extern int Ov002_DealEffectDamage(Ov002Effect *effect, int side, int amount);
extern void Ov002_DestroyHandCard(int player, int index, const Ov002CardWord *card, int opposing);
extern void Ov002_AddPlayerEffect(int player, int a, int b, int c);
extern void Ov002_QueueDeckShuffle(int player);
extern void Ov002_StartSpecialSummon(int player, Ov002CardWord *card, int faceUp, int position,
        u32 sourceAndFlags);

int Ov002_ResolveParasiteParacide(Ov002Effect *self) {
    if (self->category != 2) {
        int side = self->player;
        int row = self->slot;
        Ov002CardWord *entry = &gOv002_Duel.players[side & 1].slots[row].card;
        if (self->copy != entry->index * 2 + entry->player) return 0;
        if (gOv002_Duel.players[side & 1].slots[row].active == 0) return 0;
        Ov002_AddPlayerEffect(1 - side, self->id, 5, self->copy);
        Ov002_ReturnSlotToOpposingDeck(self, self->player, self->slot);
        Ov002_QueueDeckShuffle(1 - self->player);
    } else {
        int index;
        int value;
        Ov002CardWord *record;
        switch (EFFECTS.resolveResult) {
        case 0x80:
            index = Ov002_FindInHand(self->player, self->copy);
            if (index >= 0) {
                if (Ov002_CountFreeMonsterZones(self->player) == 0 ||
                        Ov002_CanSpecialSummon(self->player) == 0) {
                    Ov002_DestroyHandCard(self->player, index,
                            &gOv002_Duel.players[self->player & 1].hand[index], 0);
                    return 0;
                }
                EFFECTS.targetIndex = index;
                return 0x7f;
            }
            return 0;
        case 0x7f:
            value = Ov002_FindFreeMonsterZone(self->player);
            index = EFFECTS.targetIndex;
            record = &gOv002_Duel.players[self->player & 1].hand[index];
            EFFECTS.dieAttempt = value;     /* keeps the zone for the next step */
            Ov002_StartSpecialSummon(self->player, record, 1, 1, 1);
            return 0x7e;
        case 0x7e:
            Ov002_QueueAddSlotEffect(self->player, EFFECTS.dieAttempt, self->id, 5, self->player);
            Ov002_DealEffectDamage(self,self->player, 1000);
            return 0;
        }
    }
    return 0;
}
