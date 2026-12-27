typedef struct {
    void *f_0;
    char _pad_a[0x6];
    unsigned short h_a;
} state_0_a_t;

void *NNS_FndGetNextListObject(void *list, void *object) {
    state_0_a_t *p = list;
    char *q = object;

    if (q == 0) {
        return p->f_0;
    }
    return *(void **)(q + p->h_a + 4);
}
