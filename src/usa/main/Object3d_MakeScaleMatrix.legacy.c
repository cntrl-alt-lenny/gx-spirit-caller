struct s_020115a8 {
    int a;       /* offset 0x00 */
    int z0, z1, z2;
    int b;       /* offset 0x10 */
    int z3, z4, z5;
    int c;       /* offset 0x20 */
    int z6, z7, z8;
};

void Object3d_MakeScaleMatrix(struct s_020115a8 *p, int v1, int v2, int v3) {
    p->a = v1;
    p->z0 = 0;
    p->z1 = 0;
    p->z2 = 0;
    p->b = v2;
    p->z3 = 0;
    p->z4 = 0;
    p->z5 = 0;
    p->c = v3;
    p->z6 = 0;
    p->z7 = 0;
    p->z8 = 0;
}
