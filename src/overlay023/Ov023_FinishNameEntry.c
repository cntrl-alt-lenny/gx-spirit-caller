#include "game/ov023_core.h"

extern void func_020071a4(int overlay, int secondOverlay, int scene);   /* the next scene */
extern int func_ov004_021d6ed0(void);   /* the Wi-Fi connection */

/* Last step: frees everything and goes back to the Wi-Fi connection. */
int Ov023_FinishNameEntry(void) {
    func_02001ba4();
    func_0202c1ac();
    func_0202af40();
    func_02006918();
    func_020071a4(4, 1, (int)func_ov004_021d6ed0);
    return 1;
}
