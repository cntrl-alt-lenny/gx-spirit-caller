/* Sets a member of the story that func_ov000_021ac834 compares with its neighbour. It has four bits
 * and the value is shifted by twelve, so it is always 0. */
#include "game/ov000_story.h"

void func_ov000_021ac810(int value) {
    gOv000_Story.unk04_0 = value << 12;
}
