#include "ov004_wifi.h"

extern u8 gOv004_MoveQuestionBroken;

void Ov004_HandleMoveQuestionEvent(int event) {
    gOv004_MoveQuestionBroken = 1;
}
