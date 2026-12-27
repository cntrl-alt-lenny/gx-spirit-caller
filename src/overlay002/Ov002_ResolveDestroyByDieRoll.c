#include "game/ov002_choice_ids.h"

typedef unsigned short u16;
struct Ov002Self;
struct Self { u16 f0; u16 bit0:1; u16 bits1:5; u16 rest:10; };
extern char data_ov002_022ce288[];
extern char data_ov002_022d0e6c[];
extern char data_ov002_022d016c[];
extern void Ov002_ShowPrompt(int player, int text);
extern int Ov002_DestroySlots(int a, int b);
extern int Ov002_DestroySlot(int arg0, int arg1, int arg2);
extern int Ov002_FitsSlotDestroyOpposingMonsters(struct Ov002Self *effect, int player,
        int targetSlot);
extern int Ov002_FitsSlotOwnAffectedMonster(struct Ov002Self *effect, int player, int targetSlot);
extern unsigned int Ov002_GetSlotMaskWhere(void *effect, int (*test)(void *, int, int));
extern int Ov002_CountSlotsWhere(void *effect, int (*test)());
extern void Ov002_StartSlotSelection(int player, int selectionCard, int filter);
extern int Ov002_IsTargetPicked(void);
extern void Ov002_RequestDieRoll(int player, int slot);
int Ov002_ResolveDestroyByDieRoll(struct Self *self) {
    switch (*(int *)(data_ov002_022ce288 + 0x5a8)) {
    case 0x80:
        Ov002_RequestDieRoll(self->bit0, self->bits1);
        return 0x7f;
    case 0x7f:
        switch (*(u16 *)(data_ov002_022d0e6c + 0xb0)) {
        case 1: case 2:
            Ov002_DestroySlots((int)self, Ov002_GetSlotMaskWhere(self, (int (*)(void *, int, int))Ov002_FitsSlotDestroyOpposingMonsters));
            break;
        case 3: case 4: case 5:
            if (Ov002_CountSlotsWhere(self, Ov002_FitsSlotDestroyOpposingMonsters)) return 0x7e;
            break;
        case 6:
            Ov002_DestroySlots((int)self, Ov002_GetSlotMaskWhere(self, (int (*)(void *, int, int))Ov002_FitsSlotOwnAffectedMonster));
            break;
        }
        return 0;
    case 0x7e:
        Ov002_ShowPrompt(self->bit0, MSG_DESTROY_OPPOSING_MONSTER);
        Ov002_StartSlotSelection(self->bit0, self->f0, (int)Ov002_FitsSlotDestroyOpposingMonsters);
        return 0x7d;
    case 0x7d:
        if (Ov002_IsTargetPicked() == 0) return 0x7e;
        Ov002_DestroySlot((int)self, *(int *)(data_ov002_022d016c + 0xd70), *(int *)(data_ov002_022d016c + 0xd74) + *(int *)(data_ov002_022d016c + 0xd78));
        return 0;
    }
    return 0;
}

