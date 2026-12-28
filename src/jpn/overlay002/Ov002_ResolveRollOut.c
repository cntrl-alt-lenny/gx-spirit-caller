#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"
#include "../game/ov002_effect.h"

struct State { char pad[0x5a8]; int state; };
struct Owner { int pad, player; };
extern struct State gOv002_Chain;

extern struct Owner gOv002_DuelInfo;

extern int Ov002_GetTargetCopy(Ov002Effect *effect, int index);
extern int Ov002_FindFreeSpellZone(int self);
extern int Ov002_FindInGrave(int player, int copy);
extern int Ov002_CountFittingSlots(Ov002Effect *effect);
extern char *Card_GetName(int id);
extern void Ov002_FormatText(char *destination, int format, const char *replacement);
extern void Ov002_ShowPrompt(int player, int text);
extern void Ov002_StartSlotSelection(int player, int selectionCard, int filter);
extern int Ov002_EffectStillFitsSlot(Ov002Effect *effect, int player, int slot);
extern int Ov002_IsTargetPicked(void);
extern void Ov002_QueueMoveCopyToSlot(int sourcePlayer, int area, int copy, int targetPlayer,
        int slot, int faceUp, int battlePosition);
extern void Ov002_QueueLinkSlots(int player, u16 source, u16 target, int kind);
extern void Ov002_AddToDuelRecord(int id, int amount);
int Ov002_ResolveRollOut(Ov002Effect *self) {
    char buf[0x100];
    int copy = Ov002_GetTargetCopy(self, 0);
    switch (gOv002_Chain.state) {
    case 0x80:
        if (Ov002_FindFreeSpellZone(self->player) < 0) return 0;
        if (Ov002_FindInGrave(self->player, copy) < 0) return 0;
        self->targets[1] = copy;
        if (Ov002_CountFittingSlots(self) != 0) return 0x7f;
        return 0;
    case 0x7f:
        Ov002_FormatText(buf, 0x45, Card_GetName(gOv002_Duel.records[copy].id));
        Ov002_ShowPrompt(self->player, (int)buf);
        Ov002_StartSlotSelection(self->player, 0x10d3, (int)Ov002_EffectStillFitsSlot);
        return 0x7e;
    case 0x7e:
        if (Ov002_IsTargetPicked() != 0) {
            int a = gOv002_Duel.selectedPlayer;
            int sum = gOv002_Duel.selectedArea + gOv002_Duel.selectedIndex;
            int slot = Ov002_FindFreeSpellZone(self->player);
            Ov002_QueueMoveCopyToSlot(self->player, GRAVE, copy, self->player, slot, 1, 0);
            Ov002_QueueLinkSlots(self->player, (u16)((u8)self->player | ((u8)slot << 8)), (u16)((u8)a | ((u8)sum << 8)), 0xb);
            if (self->player == gOv002_DuelInfo.player) Ov002_AddToDuelRecord(0x30, 1);
            return 0;
        }
        return 0x7f;
    }
    return 0;
}
