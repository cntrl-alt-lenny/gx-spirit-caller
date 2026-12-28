/* A nonzero tag or a zero result from WH_StateInStartChild leads to state 9. */

typedef void (*fn_0201fccc_t)(void *p);

typedef struct {
    char            _pad[0x38];
    fn_0201fccc_t   fn;          /* +0x38 */
} container_0201fccc_t;

typedef struct {
    char              _pad0[0x2];
    unsigned short    tag;       /* +0x2 */
} arg_0201fccc_t;

extern container_0201fccc_t gWhConnectToFirst;
extern void *gWhWepKeyStartChildFailedLog;
extern void Wh_SetError(unsigned int tag);
extern int  WH_StateInStartChild(void);
extern void Wh_SetState(int x);

void WH_StateOutSetChildWEPKey(arg_0201fccc_t *arg) {
    if (arg->tag != 0) {
        Wh_SetError(arg->tag);
        Wh_SetState(9);
        return;
    }
    if (WH_StateInStartChild() != 0) return;
    if (gWhConnectToFirst.fn != 0) {
        gWhConnectToFirst.fn(&gWhWepKeyStartChildFailedLog);
    }
    Wh_SetState(9);
}
