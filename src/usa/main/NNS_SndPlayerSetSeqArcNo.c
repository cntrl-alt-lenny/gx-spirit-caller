typedef struct {
    char _pad0[0x34];
    unsigned short f_34;
    char _pad1[0x2]; /* align to 0x38 */
    unsigned short f_38;
    unsigned short f_3a;
} target_02087ce8_t;

typedef struct {
    target_02087ce8_t *ptr;
} holder_02087ce8_t;

void NNS_SndPlayerSetSeqArcNo(holder_02087ce8_t *p, int b, int c) {
    if (p->ptr == 0) {
        return;
    }
    p->ptr->f_34 = 2;
    p->ptr->f_38 = (unsigned short)b;
    p->ptr->f_3a = (unsigned short)c;
}
