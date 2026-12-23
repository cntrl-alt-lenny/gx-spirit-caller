#pragma thumb on
#include "ov004_aoss.h"
/* Frees both scan lists. */
void func_ov004_021dd3dc(void) {
    if (data_ov004_022913b0 != 0) {
        func_ov004_021de028(data_ov004_022913b0);
        data_ov004_022913b0 = 0;
    }
    if (data_ov004_022913a8 != 0) {
        func_ov004_021de028(data_ov004_022913a8);
        data_ov004_022913a8 = 0;
    }
}
