typedef int (*fn_0208285c_t)(void *arg, void *node, int byte);

typedef struct node_0208285c {
    char                       _pad0[0xc];
    fn_0208285c_t              fn;          /* +0xc */
    struct node_0208285c      *next;        /* +0x10 */
    char                       _pad1[0x6];  /* 0x14..0x19 */
    unsigned short             flags[1];    /* +0x1a — open-array via idx */
} node_0208285c_t;

int NNSi_G3dAnmBlendMat(void *arg, node_0208285c_t *list, int idx) {
    int result = 0;
    do {
        unsigned short f = list->flags[idx];
        if (f & 0x100) {
            list->fn(arg, list, f & 0xff);
            result = 1;
        }
        list = list->next;
    } while (list != 0);
    return result;
}
