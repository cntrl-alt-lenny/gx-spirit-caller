typedef struct {
    int  f0;    /* +0x0 */
    int  f4;    /* +0x4 */
    int  f8;    /* +0x8 */
    int  fc;    /* +0xc */
    int  f10;   /* +0x10 */
    int  f14;   /* +0x14 */
    int  f18;   /* +0x18 */
    char sub[4];/* +0x1c sub-object passed to NNS_G2dInitAnimCallBackFunctor */
} S0207e8b8;

extern void NNS_G2dInitAnimCallBackFunctor(void *p);

void NNS_G2dInitAnimCtrl(S0207e8b8 *self) {
    NNS_G2dInitAnimCallBackFunctor(&self->sub);
    self->f0  = 0;
    self->f4  = 0;
    self->f8  = 1;
    self->fc  = 0;
    self->f10 = 0x1000;
    self->f14 = 0;
    self->f18 = 0;
}
