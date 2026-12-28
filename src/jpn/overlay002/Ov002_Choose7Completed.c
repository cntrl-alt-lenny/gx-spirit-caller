#include "game/ov002_choice_ids.h"
#include "../game/ov002_duel.h"
#include "../game/ov002_effect.h"

struct Self { u16 id; u16 side:1; u16 rest:15; };
struct State { char pad[0x5b8]; int state; };
extern struct State gOv002_Chain;

extern int gOv002_PlayerTypes[];
extern int Ov002_AiChooseEffectTarget(struct Self *effect, void *previous, int policy);
extern void Ov002_ShowPrompt(int player, int text);
extern int Ov002_FitsSlotEquipTarget(Ov002Effect *effect, int player, int slot);
extern void Ov002_StartSlotSelection(int player, int selectionCard, int filter);
extern int Ov002_IsTargetPicked(void);
extern int Ov002_AskFromFourOptions(int text, int first, int second, int third, int fourth,
        u32 flags);
extern void Ov002_RequestShowSelection(int player, int effectId, int selection);
int Ov002_Choose7Completed(struct Self *self, Ov002Effect *arg1) {
    if (gOv002_PlayerTypes[self->side] == 1) {
        Ov002_AiChooseEffectTarget(self, arg1, 0x10d3);
        Ov002_AppendEffectChoice((Ov002Effect *)self, 1);
        return 1;
    }
    switch (gOv002_Chain.state) {
    case 0:
        Ov002_ShowPrompt(self->side, MSG_EQUIP_TARGET);
        Ov002_StartSlotSelection(self->side, self->id, (int)Ov002_FitsSlotEquipTarget);
        gOv002_Chain.state++;
        return 0;
    case 1:
        if (Ov002_IsTargetPicked()) {
            Ov002_AddTarget((Ov002Effect *)self, gOv002_Duel.selectedPlayer, gOv002_Duel.selectedArea + gOv002_Duel.selectedIndex);
            gOv002_Chain.state++;
            return 0;
        }
        gOv002_Chain.state--;
        return 0;
    case 2:
        Ov002_AskFromFourOptions(0x7f, 0x198, 0x199, 0, 0, 0xf);
        gOv002_Chain.state++;
        return 0;
    case 3:
        Ov002_AppendEffectChoice((Ov002Effect *)self, (u16)(gOv002_Duel.dialogResult + 1));
        Ov002_RequestShowSelection(1 - self->side, self->id, gOv002_Duel.dialogResult);
        return 1;
    }
    return 0;
}
