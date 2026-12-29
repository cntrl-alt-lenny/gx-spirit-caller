/* Mb_StartGameInfoFragments: a game without pictures is sent from `owner` on. */
#include "../game/download_play.h"

void Mb_StartGameInfoFragments(void) {
    MbGameInfo *info;

    if (gMbGameInfoSendStatus.state != MB_INFO_SELECTED) {
        return;
    }
    info = gMbGameInfoSendStatus.current;
    if (info->hasNoPicture == 0) {
        gMbGameInfoSendStatus.fragmentCount = MB_FRAGMENTS_WITH_PICTURE;
        gMbGameInfoSendStatus.cursor = info->colours;
    } else {
        gMbGameInfoSendStatus.fragmentCount = MB_FRAGMENTS_WITHOUT_PICTURE;
        gMbGameInfoSendStatus.cursor = (unsigned char *)&info->owner;
    }
    gMbGameInfoSendStatus.state = MB_INFO_FRAGMENTS;
}
