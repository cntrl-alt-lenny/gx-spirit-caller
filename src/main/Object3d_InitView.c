typedef unsigned short u16;

extern void Object3d_SetIdentityMatrix(void *matrix);
extern int Object3d_SetOrthographicView(void *self);

struct Record0f84 {
    char _pad0[0x60];
    int f60, f64, f68, f6c, f70, f74, f78, f7c, f80;
    int f84, f88, f8c;
    int f90;
    u16 f94, f96, f98, f9a;
    int f9c;
    int fa0;
    char _pad1[4];
    int fa8;
    int fac;
    int fb0;
    int fb4;
};

extern struct Record0f84 data_0218fd10[];

void *Object3d_InitView(int mode, int index) {
    struct Record0f84 *camera;

    if (index < 0 || index >= 2) {
        return 0;
    }

    camera = &data_0218fd10[index];
    camera->fa8 = 1;
    Object3d_SetIdentityMatrix(camera);
    Object3d_SetIdentityMatrix((char *)camera + 0x30);

    camera->f60 = 0;
    camera->f64 = 0;
    camera->f68 = 0xa000;
    camera->f6c = 0;
    camera->f70 = 0;
    camera->f74 = 0;
    camera->f78 = 0;
    camera->f7c = 0x1000;
    camera->f80 = 0;
    camera->f90 = 0;

    switch (mode) {
    case 0:
        camera->f9c = 0x7500;
        camera->f94 = 0;
        camera->f96 = 0;
        camera->f98 = 0;
        camera->f9a = 0x8000;
        camera->f84 = 0;
        camera->f88 = 0;
        camera->f8c = 0;
        camera->f60 = 0;
        camera->f64 = 0;
        camera->f68 = 0x8fb2;
        camera->f6c = 0;
        camera->f70 = 0;
        camera->f74 = 0;
        camera->fa0 = 0x41c80000;
        camera->fb4 = 0;
        camera->fac = 0;
        camera->fb0 = 0;
        break;
    case 1:
        camera->fb4 = 1;
        camera->fac = 0;
        camera->fb0 = (int)Object3d_SetOrthographicView;
        break;
    default:
        break;
    }

    return camera;
}
