#include "game/ov002_command.h"
#include "game/ov002_card_search.h"
#include "game/ov002_display_commands.h"
#include "game/ov002_screen.h"

#include "game/ov002_screen_command.h"

void Ov002_CommandShowHandCard(void) {
    int player;
    int handIndex;
    u16 copy;

    player = COMMAND_PLAYER;
    copy = COMMAND.a;
    handIndex = Ov002_FindInHand(player, copy);

    switch (COMMAND_QUEUE.step) {
    case 0:
        COMMAND_QUEUE.step++;
        break;
    case 1:
        if (handIndex >= 0) {
            Ov002_StartScreenCommand(0x11, player, handIndex, 0);
            SLOT(player, PLAYER_EFFECTS).flags |= PLAYER_HAND_SHOWN;
        }
        COMMAND_QUEUE.step++;
        break;
    case 2:
        if (Ov002_IsScreenCommandBusy(0x11) == 0) {
            COMMAND_QUEUE.active = 0;
        }
        break;
    }
}
