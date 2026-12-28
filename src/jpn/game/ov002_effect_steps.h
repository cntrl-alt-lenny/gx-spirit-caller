#ifndef GAME_OV002_EFFECT_STEPS_H_
#define GAME_OV002_EFFECT_STEPS_H_

#include "ov002_chain.h"
#include "ov002_effect_choices.h"

/* Card IDs also select shared rules for other cards. */
enum {
    EFFECT_KEY_EQUIP_TARGET = LEGENDARY_SWORD,
    EFFECT_KEY_DECLINED = AXE_OF_DESPAIR,
    EFFECT_KEY_SET_SELF = SWARM_OF_SCARABS,
    EFFECT_KEY_EXTRA_ATTACK = BLACK_LUSTER_SOLDIER_ENVOY_OF_THE_BEGINNING,
    EFFECT_KEY_ONCE_FACE_UP = SANGA_OF_THE_THUNDER,
    EFFECT_KEY_ZERO_ATTACK = SANGA_OF_THE_THUNDER,
    EFFECT_KEY_NEGATED_BACK_ROW = BLUE_EYES_SHINING_DRAGON,
    EFFECT_KEY_SUMMON_TARGET = BOTTOMLESS_TRAP_HOLE
};

/* Ov002_FindEffectRecord redirects category 2 to the Spell/Trap table for event 35. */
enum { OFF_FIELD_TRIGGER = 2, EVENT_USE_SPELL_TRAP_TABLE = 35 };

int Ov002_GetTargetCopy(Ov002Effect *effect, int index);
u16 Ov002_GetTargetSlot(Ov002Effect *effect, int index);
int Ov002_IsTargetStillThere(Ov002Effect *effect, int index, int *location);
int Ov002_EffectFitsSlot(Ov002Effect *effect, int player, int slot);
int Ov002_CountFittingSlots(Ov002Effect *effect);
int Ov002_GetSlotType(int player, int slot);
void Ov002_StartSlotSelection(int player, int selectionCard, int filter);
void Ov002_QueueAddSlotEffect(int player, int slot, u16 effectKey, int kindAndParameter, u16 value);
int Ov002_SlotHasEffect(int player, int slot, int effectId);

/* Slot checks for immunity, targeting, destruction and equipping, respectively. */
int Ov002_IsSlotUnaffectedByEffect(Ov002Effect *effect, int player, int slot);
int Ov002_CanTargetSlot(Ov002Effect *effect, int player, int slot);
int Ov002_CanEffectDestroySlot(Ov002Effect *card, int side, int slot, int check);
int Ov002_MeetsEquipRules(Ov002Effect *self, int player, int idx);

/* Build the list filter and record an off-field target. */
int Ov002_GetCardListArgument(Ov002Effect *self);
void Ov002_AddListTarget(Ov002Effect *self, int player, int area, int copy);

#endif /* GAME_OV002_EFFECT_STEPS_H_ */
