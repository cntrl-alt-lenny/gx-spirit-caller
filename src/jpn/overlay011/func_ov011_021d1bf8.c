/* Ov011_LeaveAreaForGoal: when the secondary view is in mode 1, run Ov011_LeaveArea and
 * set the low byte of the word at gOv011_Map + 0x284. */
#include "ov011_core.h"
extern void Ov011_LeaveArea(void);
void Ov011_LeaveAreaForGoal(void) {
    char *b = gOv011_Map;
    if (*(int *)(b + 0x264) != 1)
        return;
    Ov011_LeaveArea();
    *(int *)(b + 0x284) = (*(int *)(b + 0x284) & ~0xFF) | 1;
}
