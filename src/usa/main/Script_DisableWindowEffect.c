/* Script_DisableWindowEffect: twin of Script_EnableWindowEffect but word @0xd8=0 and u16 @0xea
 * &= ~2 (bic). Then Script_UpdateWindowPlanes(self), zero u16 @0xde/@0xe0,
 * Script_SetWindowMasks(self), return 1. */
extern int Script_UpdateWindowPlanes(void *p);
extern int Script_SetWindowMasks(void *object);

typedef struct Obj0202aba0 {
    char _pad_00[0xd8];
    int f_d8; /* +0xd8 (word) */
    char _pad_dc[0xde - 0xdc];
    unsigned short f_de; /* +0xde */
    unsigned short f_e0; /* +0xe0 */
    char _pad_e2[0xea - 0xe2];
    unsigned short f_ea; /* +0xea */
} Obj0202aba0;

int Script_DisableWindowEffect(Obj0202aba0 *self) {
    self->f_d8 = 0;
    self->f_ea &= ~2;
    Script_UpdateWindowPlanes(self);
    self->f_de = 0;
    self->f_e0 = 0;
    Script_SetWindowMasks(self);
    return 1;
}
