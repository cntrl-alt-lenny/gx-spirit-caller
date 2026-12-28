/* Mb_StartGameInfoFragments: a game without pictures is sent from `owner` on. */
#include "../game/download_play.h"

void Mb_StartGameInfoFragments(void) {
    MbGameInfo *info;

    if (data_021a9770.state != MB_INFO_SELECTED) {
        return;
    }
    info = data_021a9770.current;
    if (info->hasNoPicture == 0) {
        data_021a9770.fragmentCount = MB_FRAGMENTS_WITH_PICTURE;
        data_021a9770.cursor = info->colours;
    } else {
        data_021a9770.fragmentCount = MB_FRAGMENTS_WITHOUT_PICTURE;
        data_021a9770.cursor = (unsigned char *)&info->owner;
    }
    data_021a9770.state = MB_INFO_FRAGMENTS;
}
