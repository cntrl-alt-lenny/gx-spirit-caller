/* Script_EnableWindowEffect: field stores (word @0xd8=2, u16 @0xea |= 2), call
 * Script_UpdateWindowPlanes(self), zero u16 @0xde and @0xe0, call Script_SetWindowMasks(self),
 * return 1. */
extern int Script_UpdateWindowPlanes(void *p);
extern int Script_SetWindowMasks(void *object);

typedef struct Obj0202ab64 {
    char _pad_00[0xd8];
    int f_d8; /* +0xd8 (word) */
    char _pad_dc[0xde - 0xdc];
    unsigned short f_de; /* +0xde */
    unsigned short f_e0; /* +0xe0 */
    char _pad_e2[0xea - 0xe2];
    unsigned short f_ea; /* +0xea */
} Obj0202ab64;

int Script_EnableWindowEffect(Obj0202ab64 *self) {
    self->f_d8 = 2;
    self->f_ea |= 2;
    Script_UpdateWindowPlanes(self);
    self->f_de = 0;
    self->f_e0 = 0;
    Script_SetWindowMasks(self);
    return 1;
}
