#include "../game/download_play.h"

extern int Mb_SendPacket(int size, int aids, void *packet);

int Mb_SendControlPacket(int type, int aids) {
    MbCommand command;

    command.type = type;
    Mb_WriteParentCommand(&command, gMbWork->packet);
    return Mb_SendPacket(6, aids, gMbWork->packet);
}
