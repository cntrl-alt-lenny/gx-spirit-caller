#include "../game/ov002_chain_state.h"
#include "../game/ov002_duel_info.h"
#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"
#include "../game/card_data.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_dialog_text.h"
#include "../game/ov002_prompt.h"
#include "../game/ov002_queue_moves.h"
#include "../game/ov002_records.h"
#include "../game/ov002_slot_stats.h"

extern void Ov002_QueueLinkSlots(int player, u16 source, u16 target, int kind);
int Ov002_ResolveRollOut(Ov002Effect *self) {
    char buf[0x100];
    int copy = Ov002_GetTargetCopy(self, 0);
    switch (gOv002_Chain.resolveResult) {
    case 0x80:
        if (Ov002_FindFreeSpellZone(self->player) < 0) {
            return 0;
        }
        if (Ov002_FindInGrave(self->player, copy) < 0) {
            return 0;
        }
        self->targets[1] = copy;
        if (Ov002_CountFittingSlots(self) != 0) {
            return 0x7f;
        }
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
            if (self->player == gOv002_DuelInfo.localPlayer) {
                Ov002_AddToDuelRecord(0x30, 1);
            }
            return 0;
        }
        return 0x7f;
    }
    return 0;
}
