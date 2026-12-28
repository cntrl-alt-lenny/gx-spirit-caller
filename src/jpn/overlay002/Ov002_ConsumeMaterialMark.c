#include "../game/ov002_duel.h"
#include "../game/ov002_markers.h"

extern Ov002CardWord *Ov002_GetListCard(int index);
extern int Ov002_GetCardCopyAt(int player, int area, int index);
extern void Ov002_MarkTributeOrFusionMaterial(Ov002BoardMarkers *marks, int player, int area,
        int index, int fusion);

void Ov002_ConsumeMaterialMark(Ov002BoardMarkers *marks, int player, int area, int index,
        int fusion) {
    int copy;
    int i;
    unsigned short swap;

    if (fusion) {
        marks->materialNumber = index + 1;
        marks->markCount--;
        marks->markFade = MARK_FADE_TICKS;
        if (marks->markCount == 0) {
            marks->shownCount = 0;
        }
        Ov002_GetListCard(index)->raw |= 0x4000;
        return;
    }
    copy = Ov002_GetCardCopyAt(player, area, index);
    marks->materialNumber = -1;
    Ov002_MarkTributeOrFusionMaterial(marks, player, area, index, fusion);
    for (i = 0; i < marks->markCount; i++) {
        if (copy == marks->copies[i]) {
            marks->markCount--;
            marks->shownCount--;
            marks->markFade = MARK_FADE_TICKS;
            swap = marks->copies[i];
            marks->copies[i] = marks->copies[marks->markCount];
            marks->copies[marks->markCount] = swap;
            return;
        }
    }
}
