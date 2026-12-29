#include "game/ov002_ai_cards.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_effects.h"
#include "../game/ov002_events.h"

int Ov002_TryTriggerLinkedNitroUnit(Ov002Node *p, void *context)
{
    SlotDepartureEvent *ctx = context;
    if (p->kind == 10) {
        int player = (unsigned char)p->source;
        u32 row = (unsigned char)(p->source >> 8);
        u32 flags = ctx->raw;
        if (player != ctx->controller) {
            if (gOv002_Duel.players[player & 1].slots[row].card.id == NITRO_UNIT) {
                Ov002_TryTriggerEffect(((u32)player << 31 & 0x80000000) | 0x2c4e18d1, (u16)(gOv002_Duel.players[player & 1].slots[row].card.index * 2 + gOv002_Duel.players[player & 1].slots[row].card.player), flags);
            }
        }
    }
    return 0;
}
