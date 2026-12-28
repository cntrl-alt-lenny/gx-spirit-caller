/* Mb_SendGameDescriptor: sends the layout of one game to all accepted children that wait for it;
 * the games take turns. `children`, all accepted ones, is not used. */
#include "../game/download_play.h"
#include <nitro/mi.h>

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;

extern u8 gMbLastSelectedGame;    /* the game whose layout was sent last */

int Mb_SendGameDescriptor(int children) {
    s8 chosen = MB_NO_GAME;
    u16 aids = 0;
    MbCommand command;
    u8 counts[MB_GAME_COUNT];
    u16 i;
    u8 n;
    u8 game;
    MbWork *work;
    void *layout;

    MI_CpuFill8(counts, 0, sizeof(counts));
    work = gMbWork;
    for (i = 1; i <= MB_CHILD_COUNT; i++) {
        if (work->childStates[i - 1] == MB_CHILD_ACCEPTED) {
            counts[work->childGames[i - 1]]++;
        }
    }
    game = gMbLastSelectedGame;
    for (n = 0; n < MB_GAME_COUNT; n++) {
        game = (game + 1) % MB_GAME_COUNT;
        if (work->games[game].isActive != 0) {
            if (counts[game] != 0) {
                chosen = game;
                break;
            }
        }
    }
    if (chosen == MB_NO_GAME) {
        return MB_NOTHING_TO_SEND;
    }
    gMbLastSelectedGame = chosen;
    for (i = 1; i <= MB_CHILD_COUNT; i++) {
        if (work->childStates[i - 1] == MB_CHILD_ACCEPTED) {
            if (chosen == work->childGames[i - 1]) {
                aids |= 1 << i;
            }
        }
    }
    command.type = MB_COMMAND_LAYOUT;
    command.game = chosen;
    layout = Mb_WriteParentCommand(&command, work->packet);
    if (layout != 0) {
        func_02094688(&gMbWork->games[chosen].layout, layout, sizeof(MbLayout));
    }
    return Mb_SendPacket(sizeof(MbLayout) + MB_PACKET_HEADER_SIZE, aids, gMbWork->packet);
}
