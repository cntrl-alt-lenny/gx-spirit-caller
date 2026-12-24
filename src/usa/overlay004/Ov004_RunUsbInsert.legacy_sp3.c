#include "ov004_wifi.h"

void Ov004_RunUsbInsert(void) {
    Ov004_ReadUsbInsertInput();
    Ov004_UpdateUsbInsert();
    Ov004_HandleUsbInsertAnswer();
}
