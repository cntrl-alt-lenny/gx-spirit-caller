#pragma thumb on
#include "ov004_aoss.h"
/* Frees both scan lists. */
void func_ov004_021dd5f0(void) {
    if (data_ov004_02291610 != 0) {
        func_ov004_021de23c(data_ov004_02291610);
        data_ov004_02291610 = 0;
    }
    if (data_ov004_02291608 != 0) {
        func_ov004_021de23c(data_ov004_02291608);
        data_ov004_02291608 = 0;
    }
}
