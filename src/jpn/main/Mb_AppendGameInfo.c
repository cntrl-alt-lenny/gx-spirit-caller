/* Keep the next link one node ahead so the last node is still available for insertion. */

#include "../game/download_play.h"

void Mb_AppendGameInfo(MbGameInfo *node) {
    MbGameInfo *cur = gMbGameInfoSendStatus.first;
    if (cur == 0) {
        gMbGameInfoSendStatus.first = node;
    } else {
        MbGameInfo *next = cur->next;
        while (next != 0) {
            cur = next;
            next = next->next;
        }
        cur->next = node;
    }
    node->next = 0;
}
