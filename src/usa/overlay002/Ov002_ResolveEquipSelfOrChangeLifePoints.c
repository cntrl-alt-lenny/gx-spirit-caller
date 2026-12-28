#include "../game/ov002_battle.h"
#include "../game/ov002_effect_steps.h"
#include "../game/ov002_turn.h"

extern int Ov002_ResolveLifePointChanges(Ov002Effect *effect, Ov002Effect *unusedPrevious);
extern int Ov002_FindFreeSpellZone(int player);
extern void Ov002_QueueMoveSlot(u16 source, u16 destination);
extern void Ov002_QueueEquipLink(int player, int packedSource, int packedTarget);
extern int Ov002_DestroySlotByCardId(int player, int slot, int opposing, int cardId);
extern void Ov002_QueueCommand(u16 command, u16 a, u16 b, u16 c);

/* In the Standby Phase it changes life points. Otherwise it moves to a Spell & Trap zone of the
 * battle's other side and equips itself to the attacker, or is destroyed if no zone is free. */
int Ov002_ResolveEquipSelfOrChangeLifePoints(Ov002Effect *effect, Ov002Effect *previous) {
    int zone;
    Ov002CardWord *card;

    if (effect->event == EVENT_STANDBY) {
        card = &DUEL.players[effect->player & 1].slots[effect->slot].card;
        if (effect->copy != card->index * 2 + card->player) {
            return 0;
        }
        return Ov002_ResolveLifePointChanges(effect, previous);
    }
    zone = Ov002_FindFreeSpellZone(effect->player);
    if (zone >= 0) {
        Ov002_QueueMoveSlot((u16)((u8)effect->player | ((u8)effect->slot << 8)),
                (u16)((u8)BATTLE.other | ((u8)zone << 8)));
        Ov002_QueueEquipLink(effect->player, (u16)((u8)BATTLE.other | ((u8)zone << 8)),
                (u16)((u8)BATTLE.player | ((u8)BATTLE.slot << 8)));
        Ov002_QueueAddSlotEffect(BATTLE.other, zone, effect->id, 0x21, 0);
    } else {
        Ov002_DestroySlotByCardId(effect->player, effect->slot, 0, effect->id);
    }
    Ov002_QueueCommand(DUEL_CMD_RESUME_BATTLE_AT_STEP_NINE, 0, 0, 0);
    return 0;
}
