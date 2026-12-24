#include "ov004_wifi.h"

void Ov004_InitMessageFiles(void) {
    gOv004_MessageFiles = Ov004_AllocMemory(sizeof(MessageWork), 4);
    gOv004_MessageFiles->pool = Ov004_CreateFilledPool(MESSAGE_FILES, gOv004_MessageFiles->files,
                                                       sizeof(MessageFile));
}
