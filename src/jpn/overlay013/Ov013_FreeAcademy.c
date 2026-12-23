#include "../game/ov013_core.h"

/* Frees everything at the end of the scene. */
void Ov013_FreeAcademy(void) {
    func_02005898();
    func_ov000_021aad90();
    func_ov013_021c9f18();
    func_ov000_021acd4c(0);
    func_0202c158();
    func_02005c44(ENGINE_MAIN);
    func_02005c44(ENGINE_SUB);
}
