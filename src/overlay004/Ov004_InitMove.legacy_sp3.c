#include "ov004_wifi.h"
#include <nitro/os_time.h>

extern int DWCi_BACKUPlRead(void *settings);

/* The memory given holds the ShareWork and, 0xb00 bytes in, the DownloadHost. */
void Ov004_InitMove(ShareWork *work, const MoveOptions *params) {
    gOv004_MoveWork = work;
    Ov004_InitMbWork((DownloadHost *)((u8 *)work + 0xb00));
    gOv004_MoveWork->groupId = 0;
    gOv004_MoveWork->channel = 0;
    gOv004_MoveWork->state = LINK_START;
    gOv004_MoveWork->prevState = LINK_START;
    gOv004_MoveWork->timer = 0;
    Ov004_ClearMoveBuffers();
    gOv004_MoveWork->game.filePath = params->filePath;
    gOv004_MoveWork->game.title = params->title;
    gOv004_MoveWork->game.description = params->description;
    gOv004_MoveWork->game.pictureFile = params->pictureFile;
    gOv004_MoveWork->game.colourFile = params->colourFile;
    gOv004_MoveWork->game.gameId = params->gameId;
    gOv004_MoveWork->id = params->languageDigit;
    gOv004_MoveWork->game.consoleLimit = 2;
    OS_GetTick();
    DWCi_BACKUPlRead(gOv004_MoveWork->savedSettings);
    OS_GetTick();
    gOv004_MoveWork->packets = (LinkPacket *)Ov004_GetSettings();
}
