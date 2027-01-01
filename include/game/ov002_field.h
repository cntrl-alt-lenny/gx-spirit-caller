#ifndef GAME_OV002_FIELD_H_
#define GAME_OV002_FIELD_H_

#include "ov002_areas.h"
#include "ov002_duel.h"
#include "ov002_effect.h"

enum { DRAW_PHASE = 0, STANDBY_PHASE, MAIN_PHASE_1, BATTLE_PHASE, MAIN_PHASE_2, END_PHASE };

/* The names of the slot and player flags are in ov002_player.h. */
#define DUEL gOv002_Duel
#define SLOT(p, s) (DUEL.players[(p) & 1].slots[s])
#define COPY(word) ((word).index * 2 + (word).player)
#define COPY_AT(entry) COPY(*(entry))
#define SLOT_EFFECT_ACTIVE(p, s) EFFECT_ACTIVE(SLOT(p, s).faceUp, SLOT(p, s).flags)

int Ov002_CanDestroyOtherFaceUpSpellTrap(Ov002Effect *effect, int player, int slot);
int Ov002_CheckSlotActivationProhibition(int player, int slot, int index);
int Ov002_CompareFieldSpellIds(const void *left, const void *right);
char *Ov002_FindFieldSpellEntry(int cardId);
int Ov002_GetFieldSpellSound(int cardId);
int Ov002_GetSpellTrapThreatClass(Ov002Effect *effect);
int Ov002_HasChosenSlot(Ov002Effect *effect, u32 player, u32 slot);
int Ov002_IsActivationProhibited(Ov002Effect *effect);
int Ov002_IsLockedByYataGarasu(int a);
int Ov002_IsSpellTrapSetBlocked(int cardId);

#endif /* GAME_OV002_FIELD_H_ */
