typedef struct {
    unsigned int w[3]; /* 12 bytes */
} triple_02023d44_t;

typedef struct {
    char _pad0[0x68];
    triple_02023d44_t f_68;
    triple_02023d44_t f_74;
    triple_02023d44_t f_80;
} src_02023d44_t;

int Script_GetCameraVectors(src_02023d44_t *src, triple_02023d44_t *o1, triple_02023d44_t *o2,
    triple_02023d44_t *o3) {
    if (o1 != 0) {
        *o1 = src->f_68;
    }
    if (o2 != 0) {
        *o2 = src->f_74;
    }
    if (o3 != 0) {
        *o3 = src->f_80;
    }
    return 1;
}
