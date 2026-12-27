typedef struct {
    int m00, m01, m02, m03;
    int m10, m11, m12, m13;
    int m20, m21, m22, m23;
} mtx33_t;

void Object3d_MakeTranslationMatrix(mtx33_t *m, int tx, int ty, int tz) {
    m->m00 = 0x1000;
    m->m01 = 0;
    m->m02 = 0;
    m->m03 = 0;
    m->m10 = 0x1000;
    m->m11 = 0;
    m->m12 = 0;
    m->m13 = 0;
    m->m20 = 0x1000;
    m->m21 = tx;
    m->m22 = ty;
    m->m23 = tz;
}
