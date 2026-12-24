/* Scene_RunLoad: shape-clone of Scene_RunSaveReset — same flag-dispatch but
 * calls Save_Read instead of Save_DeleteAll on the bit-3 path.
 * See Scene_RunSaveReset.c for full asm/shape notes.
 */

#include <nitro/types.h>

typedef struct {
    u8  _pad[0x54];
    u16 flags;
} state_0200ab28_t;

extern state_0200ab28_t gKeys;
extern int Save_Read(void);
extern int Scene_DrawConfirmHint(void);

int Scene_RunLoad(void) {
    if (gKeys.flags & 0x8) {
        Save_Read();
        return 1;
    }
    if (gKeys.flags & 0x2f07) {
        return 1;
    }
    Scene_DrawConfirmHint();
    return 0;
}
