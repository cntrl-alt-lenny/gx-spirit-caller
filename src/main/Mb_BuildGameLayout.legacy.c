/* Mb_BuildGameLayout: tells a child where the parts of the program go. The sub processor's part may
 * first go to the memory from 0x022c0000 on. */
#include "game/download_play.h"

extern const int gMbSegmentKinds[MB_SEGMENT_COUNT];

void Mb_BuildGameLayout(MbLayout *layout, MbImage *image) {
    int loadAddress = 0x022c0000;
    const int *kind = gMbSegmentKinds;
    MbSegment *segment;
    int i;
    unsigned char *trailer;

    layout->arm9Entry = image->header.arm9Entry;
    layout->arm7Entry = image->header.arm7Entry;
    trailer = image->trailer;
    segment = layout->segments;
    for (i = 0; i < MB_SEGMENT_COUNT; i++) {
        Mb_SetSegmentLayout(&image->header, kind, segment, &loadAddress);
        segment++;
        kind++;
    }
    func_02094688(trailer, layout->trailer, sizeof(layout->trailer));
}
