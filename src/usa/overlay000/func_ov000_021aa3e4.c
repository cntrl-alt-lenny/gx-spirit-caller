/* func_ov000_021aa3e4: set up the camera of the 3D view.
 *
 * The field of view is entry 215 of the 4,096 sine and cosine pairs at data_020bee8c, about 19
 * degrees. data_020bf18c is entry 192 of the same table. */
#include <nitro/mi.h>

typedef struct {
    int fovySin, fovyCos;
    int aspect;
    int nearClip, farClip;
    int unk14, unk18, unk1c, unk20;
    int pos[3];
    int base[3];
    char pad3c[0xe4];
    int radius;
    char pad124[0x1c];
    int facing : 4;
    unsigned int mode : 2;
    unsigned int unk140_6 : 3;
    unsigned int flag : 1;
} Camera;

extern Camera *data_ov000_021c7300;
extern Camera data_ov000_021c7304;
extern const short data_020bf18c[][2];

extern void func_ov000_021aa760(int x, int y, int z);
extern void func_ov000_021aa9e8(void);
extern void func_ov000_021aa4d8(Camera *camera);

void func_ov000_021aa3e4(int mode, int flag) {
    Camera *camera;

    if (!data_ov000_021c7300) data_ov000_021c7300 = &data_ov000_021c7304;
    camera = data_ov000_021c7300;
    Fill32(0, camera, 4);           /* four bytes only, not the whole camera */

    camera->fovySin = data_020bf18c[215 - 192][0];
    camera->fovyCos = data_020bf18c[215 - 192][1];
    camera->aspect = 0x1555;        /* 4/3 */
    camera->nearClip = 0x1000;
    camera->farClip = 0x200000;
    camera->unk14 = 0;
    camera->unk18 = -0xbf000;
    camera->unk20 = 0;
    camera->unk1c = 0xff000;
    camera->base[0] = 0;
    camera->base[1] = 0;
    camera->base[2] = 0;
    func_ov000_021aa760(0, 0, 0);
    camera->radius = 0;
    camera->pos[0] = 0;
    camera->pos[1] = 0xa000;
    camera->pos[2] = 0xa000;
    camera->facing = 0;
    camera->mode = mode;
    camera->flag = flag;
    func_ov000_021aa9e8();
    func_ov000_021aa4d8(camera);
}
