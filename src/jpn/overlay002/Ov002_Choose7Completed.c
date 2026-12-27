#include "game/ov002_choice_ids.h"
#include "../game/ov002_duel.h"

struct Self { u16 id; u16 side:1; u16 rest:15; };
struct S0223dad0;
struct State { char pad[0x5b8]; int state; };
extern struct State data_ov002_022ce1a8;

extern int data_ov002_022cd664[];
extern int Ov002_AiChooseEffectTarget(struct Self *effect, int previous, int policy);
extern void Ov002_AppendEffectChoice(struct S0223dad0 *self, unsigned short val);
extern void Ov002_ShowPrompt(int player, int text);
extern int Ov002_FitsSlotEquipTarget(void *effect, int player, int slot);
extern void Ov002_StartSlotSelection(int player, int selectionCard, int filter);
extern int Ov002_IsTargetPicked(void);
extern void Ov002_AddTarget(struct Self *effect, int player, int slot);
extern int Ov002_AskFromFourOptions(int text, int first, int second, int third, int fourth,
        u32 flags);
extern void Ov002_RequestShowSelection(int player, int effectId, int selection);
int Ov002_Choose7Completed(struct Self *self, int arg1) {
    if (data_ov002_022cd664[self->side] == 1) {
        Ov002_AiChooseEffectTarget(self, arg1, 0x10d3);
        Ov002_AppendEffectChoice((struct S0223dad0 *)self, 1);
        return 1;
    }
    switch (data_ov002_022ce1a8.state) {
    case 0:
        Ov002_ShowPrompt(self->side, MSG_EQUIP_TARGET);
        Ov002_StartSlotSelection(self->side, self->id, (int)Ov002_FitsSlotEquipTarget);
        data_ov002_022ce1a8.state++;
        return 0;
    case 1:
        if (Ov002_IsTargetPicked()) {
            Ov002_AddTarget(self, data_ov002_022cf08c.selectedPlayer, data_ov002_022cf08c.selectedArea + data_ov002_022cf08c.selectedIndex);
            data_ov002_022ce1a8.state++;
            return 0;
        }
        data_ov002_022ce1a8.state--;
        return 0;
    case 2:
        Ov002_AskFromFourOptions(0x7f, 0x198, 0x199, 0, 0, 0xf);
        data_ov002_022ce1a8.state++;
        return 0;
    case 3:
        Ov002_AppendEffectChoice((struct S0223dad0 *)self, (u16)(data_ov002_022cf08c.dialogResult + 1));
        Ov002_RequestShowSelection(1 - self->side, self->id, data_ov002_022cf08c.dialogResult);
        return 1;
    }
    return 0;
}
