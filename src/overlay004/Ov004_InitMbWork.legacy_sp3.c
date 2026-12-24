#include "ov004_wifi.h"

void Ov004_InitMbWork(DownloadHost *work) {
    gOv004_MbWork = work;
    Ov004_InitWhWork(&work->wireless);
    gOv004_MbWork->hostMemory = 0;
    gOv004_MbWork->fileData = 0;
}
