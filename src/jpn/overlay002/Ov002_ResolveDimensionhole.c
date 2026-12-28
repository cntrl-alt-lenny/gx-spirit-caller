#include "../game/ov002_effect_steps.h"

enum { REMOVED_FOR_RETURN = 0x40 };     /* low byte of the removed card's value */

extern int Ov002_EffectStillFitsSlot(Ov002Effect *effect, int player, int slot);
extern int Ov002_RemoveSlotAndKeepEffects(Ov002Effect *effect, int player, int slot, int flags);
extern int Card_IsToken(int id);
extern int Ov002_GetSlotController(int player, int slot, int keptOnly);
extern void Ov002_AddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);
extern u32 Ov002_FindCard(u32 copy);
extern void Ov002_QueueMoveCopyToSlotWithEffects(int sourcePlayer, int area, int copy,
        int targetPlayer, int slot, int faceUp, int battlePosition);
extern int Card_IsMonster(int id);
extern int Ov002_DestroySlotByCardId(int player, int slot, int opposing, int cardId);
extern void Ov002_QueueSetSlotFlag(int player, int slot, int bit, int enabled);

/* When played, removes the target and notes its copy and controller in a player effect. Later that
 * note comes back in effect->value, and the card returns to the slot saved with it. */
int Ov002_ResolveDimensionhole(Ov002Effect *effect) {
    int player, area;
    u32 location;
    int copy, side;                     /* side: the controller, later also the face-up bit */

    if (effect->category == 0) {
        if (Ov002_IsTargetStillThere(effect, 0, 0)) {
            location = Ov002_GetTargetSlot(effect, 0);
            player = (u8)location;
            area = (u8)((u16)location >> 8);
            if (Ov002_EffectStillFitsSlot(effect, player, area)) {
                Ov002Slot *slots = DUEL.players[player & 1].slots;
                int removed = COPY(slots[area].card);

                if (!Ov002_RemoveSlotAndKeepEffects(effect, player, area, REMOVED_FOR_RETURN)) {
                    return 0;
                }
                if (!Card_IsToken(slots[area].card.id)) {
                    Ov002_AddPlayerEffect(effect->player, effect->id, 0x21,
                            (u16)(Ov002_GetSlotController(player, area, 1) * 4 + removed * 8));
                }
            }
        }
        return 0;
    }
    copy = effect->value >> 3;
    side = (effect->value >> 2) & 1;
    location = Ov002_FindCard(copy);
    player = (u8)location;
    area = (u8)((u16)location >> 8);
    {
        u16 index = location >> 16;

        switch (EFFECTS.resolveResult) {
        case RESOLVE_BEGIN:
            if (area == REMOVED) {
                u16 value = DUEL.players[player & 1].removedValues[index];

                if ((u8)value == REMOVED_FOR_RETURN) {
                    u8 saved = value >> 8;
                    u8 slot = (saved & 0xf0) >> 4;
                    u8 bits = saved & 15;

                    side = (saved >> 1) & 1;
                    {
                        int position = (saved >> 2) & 1;

                        Ov002_QueueMoveCopyToSlotWithEffects(
                                player, REMOVED, copy, bits & 1, slot, side, position);
                    }
                    return 0x7f;
                }
            }
            return 0;
        case 0x7f:
            if (!Card_IsMonster(DUEL.records[copy].id)) {
                Ov002_DestroySlotByCardId(player, area, 0, 0);
                return 0;
            }
            if (player != side) {
                Ov002_QueueSetSlotFlag(player, area, 0,
                        !(DUEL.players[player & 1].slots[area].flags & 1));
            }
            Ov002_QueueSetSlotFlag(player, area, 21, 0);
            return 0;
        }
    }
    return 0;
}
