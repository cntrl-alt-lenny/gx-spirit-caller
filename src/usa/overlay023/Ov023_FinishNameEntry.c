#include "../game/ov023_core.h"

extern void func_02007188(int overlay, int secondOverlay, int scene);   /* the next scene */
extern int func_ov004_021d6de4(void);   /* the Wi-Fi connection */

/* Last step: frees everything and goes back to the Wi-Fi connection. */
int Ov023_FinishNameEntry(void) {
    func_02001b84();
    func_0202c158();
    func_0202aeec();
    func_020068fc();
    func_02007188(4, 1, (int)func_ov004_021d6de4);
    return 1;
}
