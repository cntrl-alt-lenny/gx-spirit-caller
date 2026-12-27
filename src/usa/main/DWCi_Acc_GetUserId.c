typedef struct {
    volatile unsigned int f_0;   /* 0x0  -> & 0x7ff */
    volatile unsigned int f_4;   /* 0x4  -> raw low half */
} obj_t;

unsigned long long DWCi_Acc_GetUserId(obj_t *p) {
    unsigned int hi = p->f_0 & 0x7ff;
    unsigned int lo = p->f_4;
    return ((unsigned long long)hi << 32) | lo;
}
