#include "../game/ov002_effect.h"
#include "game/ov002_areas.h"
#include "game/ov002_command_ids.h"
#include "../game/ov002_display_commands.h"
#include "../game/ov002_leave_field.h"
#include "../game/ov002_piles.h"
#include "../game/ov002_queue.h"
#include "../game/ov002_queue_moves.h"
#include "../game/ov002_slot_effects.h"
#include "../game/ov002_slot_stats.h"

#include "../game/ov002_duel.h"

extern unsigned int Card_GetType(int id);
extern unsigned int Card_GetIcon(int id);
int Ov002_ResolveDestinyHeroDiamondDude(Ov002Effect *p) {
    int id, n;
    if (gOv002_Duel.players[p->player & 1].deckCount) {
        Ov002CardWord *v = gOv002_Duel.players[p->player & 1].deck;
        id = v->id;
        n = v->index * 2 + v->player;
        if (Ov002_IsCardVisible(p->player, DECK, 0) == 0) {
            Ov002_QueueFlipDeckTopDisplay(p->player);
        }
        Ov002_QueueShowTargetAtDeckTop(p->player);
        if (Card_GetType(id) == 22 && Card_GetIcon(id) == 0) {
            Ov002_SendDeckTopToGrave(p->player, 1, 1);
            if (Ov002_GoesToGrave(n)) {
                Ov002_QueueAddPlayerEffect(p->player, p->id, 0x21, (u16)n);
            }
        } else {
            Ov002_QueueCommand((u16)((p->player ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_REORDER_DECK_CARD),
                    DECK, (u16)n, 1);
        }
    }
    return 0;
}
