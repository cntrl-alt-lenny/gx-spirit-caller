#include "ov004_wifi.h"

void Ov004_FreeMessages(MessageFile *file) {
    Ov004_FreeFile(file->file);
    Ov004_ReturnToPool(gOv004_MessageFiles->pool, file);
}
