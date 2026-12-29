#include "../game/ov002_chain_state.h"
#include "../game/ov002_duel.h"
#include "../game/card_text.h"
#include "../game/ov002_events.h"
#include "../game/ov002_queue_moves.h"

struct Self { unsigned short f0; unsigned short bit:1; unsigned short rest:15; };

int Ov002_ResolveBigBurn(struct Self *self) {
    int current;
    int player;
    Ov002Player *list;
    int state = gOv002_Chain.resolveResult;
    player = gOv002_Duel.turnPlayer;
    { int count = gOv002_Chain.resolveValue;
    player ^= count;
    switch (state) {
    case 0x80:
        gOv002_Chain.resolveValue = 0;
        Ov002_BeginEventGroup();
        return 0x7f;
    case 0x7f: {
        current = gOv002_Duel.players[player & 1].graveCount - 1;
        if (current >= 0) {
        list = &gOv002_Duel.players[player & 1];
        do {
            if (Card_IsMonster(list->grave[current].id) != 0) {
                Ov002_QueueRemoveFromPlayByGraveCopy(player, &list->grave[current], player != self->bit);
                return 0x7f;
            }
        } while (--current >= 0);
        }
        return 0x78;
    }
    case 0x78:
        gOv002_Chain.resolveValue = count + 1;
        if (count + 1 < 2) return 0x7f;
        Ov002_EndEventGroup();
        return 0;
    }
    return 0;
    }
}
