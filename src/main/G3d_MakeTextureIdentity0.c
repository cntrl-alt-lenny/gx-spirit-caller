/* G3d_MakeTextureIdentity0: struct init, constant stores in asm order. */
struct G3dTextureMatrix {
    int f00;   /* +0x00 = 0x1000 */
    int f04;   /* +0x04 = 0 */
    char pad08[0x10 - 0x08];
    int f10;   /* +0x10 = 0 */
    int f14;   /* +0x14 = 0x1000 */
    char pad18[0x30 - 0x18];
    int f30;   /* +0x30 = 0 */
    int f34;   /* +0x34 = 0 */
};

void G3d_MakeTextureIdentity0(struct G3dTextureMatrix *p) {
    p->f00 = 0x1000;
    p->f04 = 0;
    p->f10 = 0;
    p->f14 = 0x1000;
    p->f30 = 0;
    p->f34 = 0;
}
