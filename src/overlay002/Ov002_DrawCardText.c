struct Ov002Animation;
struct Ov002Dialog;
#include "game/hw_registers.h"
#include "game/ov002_view.h"
#include "game/card_text.h"
#include "game/ov002_animation.h"
#include "game/ov002_dialog.h"

extern void G3d_ResetDrawingState(void);
extern void G3i_OrthoW_(int top, int bottom, int nearz, int farz, int left, int right, int scale, int load,
    int *out);

/* The picture offset is in bytes. The two fields use units of 8 and 16 bytes. */
void Ov002_DrawCardText(Ov002CardText *view) {
    if (CardText_Draw() == 0) {
        return;
    }
    if (Ov002_IsDialogVisible(&gOv002_Dialog) == 0) {
        if (Ov002_DoesPictureBlockCardText(&gOv002_DuelEffects) != 0) {
            return;
        }
    }
    G3d_ResetDrawingState();
    G3i_OrthoW_(0, 0xc0000, 0, 0x100000, -0x400000, 0x400000, 0x400000, 1, 0);
    REG_MTX_PUSH = 0;
    REG_MTX_TRANS = 0x32000;
    REG_MTX_TRANS = 0x5c000;
    REG_MTX_TRANS = 0x100;
    REG_MTX_SCALE = 0x80000;
    REG_MTX_SCALE = 0x80000;
    REG_MTX_SCALE = 0x1000;
    REG_MTX_MODE = 3;
    REG_MTX_IDENTITY = 0;
    REG_MTX_MODE = 2;
    REG_DIF_AMB = 0x4210ffff;
    REG_SPE_EMI = 0x4210;
    REG_TEXIMAGE_PARAM = 0x56400000 | (view->pictureOffset >> 3);
    REG_PLTT_BASE = view->paletteOffset >> 4;
    REG_POLYGON_ATTR = 0x001f00c0;
    REG_BEGIN_VTXS = 1;
    REG_TEXCOORD = 0;
    REG_VTX_16 = 0xf800f800;
    REG_VTX_16 = 0;
    REG_TEXCOORD = 0x800;
    REG_VTX_16 = 0xf8000800;
    REG_VTX_16 = 0;
    REG_TEXCOORD = 0x08000800;
    REG_VTX_16 = 0x08000800;
    REG_VTX_16 = 0;
    REG_TEXCOORD = 0x08000000;
    REG_VTX_16 = 0x0800f800;
    REG_VTX_16 = 0;
    REG_END_VTXS = 0;
    REG_MTX_POP = 1;
}
