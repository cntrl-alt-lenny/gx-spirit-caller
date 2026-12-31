#include "../game/ov002_card_word.h"
#include "../game/ov002_turn_view.h"
#include "../game/ov002_chain_state.h"
#include "game/ov002_choice_ids.h"
#include "game/ov002_areas.h"
#include "../game/card_data.h"
#include "../game/ov002_dialog_text.h"
#include "../game/ov002_display_commands.h"
#include "../game/ov002_events.h"
#include "../game/ov002_list_actions.h"
#include "../game/ov002_prompt.h"
#include "../game/ov002_queue.h"
#include "../game/ov002_queue_moves.h"
#include "../game/ov002_slot_stats.h"

/* targets[0] keeps the chosen card's id, targets[1] its copy. */

struct Ov002CardWord;
int Ov002_ResolveEquipListChoiceToSelectedSlot(Ov002Effect *self, Ov002Effect *q) {
    char text[256];
    Ov002CardWord *entry;
    int a, total, slot, result;
    switch (gOv002_Chain.resolveResult) {
    case 0x80:
        result = Ov002_CanActivateEffect(self, q);
        if (result == 0) {
            return 0;
        }
        Ov002_BeginEventGroup();
        return 0x7f;
    case 0x7f:
        if (Ov002_CanActivateEffect(self, q) == 0) {
            return 0x64;
        }
        Ov002_ShowPrompt(self->player, 0x139);
        return 0x7e;
    case 0x7e:
        Ov002_OpenCardList(self->player, LIST_CHOOSE_ONE, self->id, 0);
        return 0x7d;
    case 0x7d:
        self->targets[0] = ((Ov002CardWord *)Ov002_GetChosenListCard())->id;
        entry = (Ov002CardWord *)Ov002_GetChosenListCard();
        self->targets[1] = ((Ov002CardWord *)Ov002_GetChosenListCard())->index * 2 + entry->player;
        Ov002_QueueShowTargetCopy(self->player, GRAVE, self->targets[1]);
        return 0x7c;
    case 0x7c:
        Ov002_FormatText(text, 0x45, Card_GetName(self->targets[0]));
        Ov002_ShowPrompt(self->player, (int)text);
        Ov002_StartSlotSelection(self->player, self->id, (int)Ov002_EffectStillFitsSlot);
        return 0x7b;
    case 0x7b:
        if (Ov002_IsTargetPicked() == 0) {
            return 0x7c;
        }
        total = data_ov002_022d008c.selectedArea + data_ov002_022d008c.selectedIndex;
        a = data_ov002_022d008c.selectedPlayer;
        slot = Ov002_FindFreeSpellZone(self->player);
        Ov002_QueueMoveCopyToSlot(self->player, GRAVE, self->targets[1], self->player, slot, 1, 0);
        result = (u8)self->player | ((u8)slot << 8);
        Ov002_QueueEquipLink(self->player, (u16)result, (u16)((u8)a | ((u8)total << 8)));
        return 0x7f;
    case 0x64:
        Ov002_EndEventGroup();
        return 0;
    }
    return 0;
}
