#include "game/ov013_core.h"

/* Frees everything at the end of the scene. */
void Ov013_FreeAcademy(void) {
    func_020058b4();
    func_ov000_021aae70();
    func_ov013_021c9ff8();
    func_ov000_021ace2c(0);
    func_0202c1ac();
    func_02005c60(ENGINE_MAIN);
    func_02005c60(ENGINE_SUB);
}
