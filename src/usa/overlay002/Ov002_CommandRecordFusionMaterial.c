#include "../game/ov002_card_copies.h"
#include "../game/ov002_list_entries.h"
#include "../game/ov002_command.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_piles.h"
#include "../game/ov002_screen.h"

#include "../game/ov002_screen_command.h"
static inline int pack(u16 hi, u16 lo) {
    return lo | (hi << 16);
}

/* Area 16 marks copies in the grave or removed pile without displaying a move. */
void Ov002_CommandRecordFusionMaterial(void) {
    int player = COMMAND_PLAYER;
    int state = COMMAND_QUEUE.step;
    int area = COMMAND.a;
    int materialIndex = COMMAND.b;
    int copy = COMMAND.c;

    switch (state) {
    case 0: {
        Ov002CardWord *p = Ov002_GetCardWordByCopy(copy);
        if (p) {
            gOv002_CardListCards[materialIndex] = *p;
        } else {
            Ov002CardWord v = {0};
            v.id = gOv002_DuelCardRecords[copy].id;
            v.player = copy;
            v.index = copy >> 1;
            gOv002_CardListCards[materialIndex] = v;
        }
    }
        if (area == 0x10) {
            int pos = ((int)(u16)Ov002_FindCard(copy) >> 8) & 0xff;
            if ((unsigned int)(pos - GRAVE) <= 1) {
                Ov002CardWord *p = Ov002_GetCardWordByCopy(copy);
                p->moveMarks = 1;
            }
            COMMAND_QUEUE.active = 0;
            return;
        }
        COMMAND_QUEUE.step++;
        if (area == GRAVE) {
            if ((int)gOv002_Duel.players[player & 1].graveCount - 1 !=
                    Ov002_FindInGrave(player, copy)) {
                Ov002_MoveGraveCopyToEnd(player, (u16)copy);
                Ov002_StartScreenCommand(0x16, player, area, copy);
                return;
            }
        }
    case 1:
        if (Ov002_IsScreenCommandBusy(0x16) != 0) {
            return;
        }
        Ov002_StartScreenCommand(0x2d, player, area, pack(materialIndex, copy));
        COMMAND_QUEUE.step++;
        return;
    case 2:
        if (Ov002_IsScreenCommandBusy(0x2d) == 0) {
            COMMAND_QUEUE.active = 0;
        }
        break;
    }
}
