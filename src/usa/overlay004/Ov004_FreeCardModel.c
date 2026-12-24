#include "../game/ov004_core.h"

void Ov004_FreeCardModel(void **files) {
    if (files[0] != 0) {
        Task_Invoke(files[0]);
    }
    if (files[1] != 0) {
        Task_Invoke(files[1]);
    }
    if (files[2] != 0) {
        Task_Invoke(files[2]);
    }
    files[0] = 0;
    files[1] = 0;
    files[2] = 0;
}
