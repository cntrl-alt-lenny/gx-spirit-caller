#include <nitro/mi.h>

#include "../game/download_play.h"

extern int Mb_CountTextUnits(const unsigned short *text);

/* Fills an MbGameInfo for one game. Without both picture files it is marked as having no picture. */
void Mb_BuildGameInfo(char *info, const MbProgram *program, void *owner) {
    MbGameInfo *gameInfo = (MbGameInfo *)info;
    int noPicture, noColours;

    MIi_CpuClear16(0, info, sizeof(MbGameInfo));
    gameInfo->hasNoPicture = 0;
    noPicture = Mb_ReadGameInfoFile((void *)program->pictureFile, info, 1) == 0;
    noColours = Mb_ReadGameInfoFile((void *)program->colourFile, info, 0) == 0;
    if (noPicture | noColours) {
        gameInfo->hasNoPicture = 1;
        MIi_CpuClearFast(0, info, sizeof(gameInfo->colours) + sizeof(gameInfo->picture));
    }
    gameInfo->gameId = program->gameId;
    if (owner) {
        MIi_CpuCopy16(owner, &gameInfo->owner, sizeof(MbPlayer));
    }
    gameInfo->maxPlayers = program->maxPlayers;
    MIi_CpuCopy16(program->title, gameInfo->title,
                  (unsigned short)(Mb_CountTextUnits(program->title) * 2));
    MIi_CpuCopy16(program->description, gameInfo->description, sizeof(gameInfo->description));
    gameInfo->playerCount = 1;
    gameInfo->players = 1;
    gameInfo->sentPlayers = 1;
}
