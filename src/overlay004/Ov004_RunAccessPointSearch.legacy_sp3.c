#include "ov004_wifi.h"

void Ov004_RunAccessPointSearch(void) {
    Ov004_ReadAccessPointSearchInput();
    Ov004_UpdateAccessPointSearch();
    Ov004_HandleAccessPointSearchAnswer();
    Ov004_CheckAccessPointSearch();
}
