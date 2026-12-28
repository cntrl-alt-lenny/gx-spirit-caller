struct Ov002Animation;
struct Ov002Dialog;
#include "../game/ov002_view.h"

extern int CardText_Draw(void);
extern int Ov002_IsDialogVisible(struct Ov002Dialog *dialog);
extern int Ov002_DoesPictureBlockCardText(struct Ov002Animation *effects);
extern void G3d_ResetDrawingState(void);
extern void G3i_OrthoW_(int top, int bottom, int nearz, int farz, int left, int right, int scale, int load,
    int *out);
extern struct Ov002Dialog gOv002_Dialog;
extern struct Ov002Animation gOv002_DuelEffects;
#define HW(a) (*(volatile u32 *)(a))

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
    HW(0x04000444) = 0;
    HW(0x04000470) = 0x32000;
    HW(0x04000470) = 0x5c000;
    HW(0x04000470) = 0x100;
    HW(0x0400046c) = 0x80000;
    HW(0x0400046c) = 0x80000;
    HW(0x0400046c) = 0x1000;
    HW(0x04000440) = 3;
    HW(0x04000454) = 0;
    HW(0x04000440) = 2;
    HW(0x040004c0) = 0x4210ffff;
    HW(0x040004c4) = 0x4210;
    HW(0x040004a8) = 0x56400000 | (view->pictureOffset >> 3);
    HW(0x040004ac) = view->paletteOffset >> 4;
    HW(0x040004a4) = 0x001f00c0;
    HW(0x04000500) = 1;
    HW(0x04000488) = 0;
    HW(0x0400048c) = 0xf800f800;
    HW(0x0400048c) = 0;
    HW(0x04000488) = 0x800;
    HW(0x0400048c) = 0xf8000800;
    HW(0x0400048c) = 0;
    HW(0x04000488) = 0x08000800;
    HW(0x0400048c) = 0x08000800;
    HW(0x0400048c) = 0;
    HW(0x04000488) = 0x08000000;
    HW(0x0400048c) = 0x0800f800;
    HW(0x0400048c) = 0;
    HW(0x04000504) = 0;
    HW(0x04000448) = 1;
}
