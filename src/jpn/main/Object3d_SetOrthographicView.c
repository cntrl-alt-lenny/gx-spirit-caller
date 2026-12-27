/* Drop the fourth column of the projection matrix before copying it to both transforms. */
typedef struct Obj {
    int m[12];
    int mtx2[12];
    char _pad[0xac - 0x60];
    void (*onInit)(struct Obj *);
} Obj;

extern void G3i_OrthoW_(int top, int bottom, int nearz, int farz, int left, int right, int scale,
        int load, int *out);
extern void Object3d_CopyMatrix(Obj *src, int *dst);

int Object3d_SetOrthographicView(Obj *self) {
    int projection[16];

    if (self->onInit != 0) {
        self->onInit(self);
    }
    G3i_OrthoW_(-0x70000, 0x70000, -0x80000, 0x80000, -0x400000, 0x400000, 0x400000, 1, projection);
    self->m[0] = projection[0];
    self->m[1] = projection[1];
    self->m[2] = projection[2];
    self->m[3] = projection[4];
    self->m[4] = projection[5];
    self->m[5] = projection[6];
    self->m[6] = projection[8];
    self->m[7] = projection[9];
    self->m[8] = projection[10];
    self->m[9] = projection[12];
    self->m[10] = projection[13];
    self->m[11] = projection[14];
    Object3d_CopyMatrix(self, self->mtx2);
    return 1;
}
