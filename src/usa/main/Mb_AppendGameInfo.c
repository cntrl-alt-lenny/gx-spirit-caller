/* Mb_AppendGameInfo: linked-list tail insertion. "next-ahead" loop form
 * (keep `next` one step ahead of `cur`) makes mwcc emit the orig's
 * `mov cur,next; ldr next,[next,#offset]; cmp; bne` walk.
 */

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
