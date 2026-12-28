/* Reset on error. Return immediately when WH_StateInEndParent reports nonzero. */

typedef void (*fn_0201f754_t)(void *p);

typedef struct {
    char            _pad[0x38];
    fn_0201f754_t   fn;          /* +0x38 */
} container_0201f754_t;

typedef struct {
    char              _pad0[0x2];
    unsigned short    tag;       /* +0x2 */
} arg_0201f754_t;

extern container_0201f754_t gWhConnectToFirst;
extern void *gWhEndParentFailedLog;
extern void Wh_SetError(unsigned int tag);
extern int  WH_StateInEndParent(void);
extern void Wh_Reset(void);

void Wh_OnParentPacketsEnded(arg_0201f754_t *arg) {
    if (arg->tag != 0) {
        Wh_SetError(arg->tag);
        Wh_Reset();
        return;
    }
    if (WH_StateInEndParent() != 0) return;
    if (gWhConnectToFirst.fn != 0) {
        gWhConnectToFirst.fn(&gWhEndParentFailedLog);
    }
    Wh_Reset();
}
