#include "../game/ov002_effect.h"
#include "game/ov002_areas.h"
#include "game/ov002_command_ids.h"
#include "../game/ov002_costs.h"
#include "../game/ov002_events.h"
#include "../game/ov002_leave_field.h"
#include "../game/ov002_queue.h"
#include "../game/ov002_queue_moves.h"
#include "../game/ov002_slot_stats.h"

#include "../game/ov002_duel.h"

extern unsigned int Card_GetType(int id);
extern unsigned int Card_GetIcon(int id);
int Ov002_QueuePlaceSpellOrTrap(int player, int idx, int flag) {
    union {
        Ov002SummonEvent fields;
        u32 value;
    } out;
    Ov002Player *p;
    int r = Ov002_FindFreeSpellZone(player);
    int id;
    p = &gOv002_Duel.players[player & 1];
    id = p->hand[idx].id;
    if (Card_GetType(id) == 0x16 && Card_GetIcon(id) == 2) {
        if (p->slots[FIELD_SLOT].card.id != 0) {
            Ov002_DestroySlotBySourceId(player, FIELD_SLOT, 0, 0);
        }
        r = 10;
    }
    Ov002_PayChainEnergyCost(player);
    Ov002_QueueCommand((player ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_PLACE_SPELL_OR_TRAP, id,
                       (player & 1) | ((r & 0x1f) << 1) | ((flag & 1) << 14),
                       gOv002_Duel.players[player & 1].hand[idx].index * 2 +
                               gOv002_Duel.players[player & 1].hand[idx].player);
    if (flag == 0) {
        Ov002SummonEvent *o = &out.fields;
        o->copy = gOv002_Duel.players[player & 1].hand[idx].index * 2 +
                  gOv002_Duel.players[player & 1].hand[idx].player;
        o->player = player;
        o->slot = idx;
        o->position = 0;
        o->faceUp = 0;
        o->opposingSide = 0;
        o->flag17 = 0;
        Ov002_RecordEvent(10, out.value);
    }
    return r;
}
