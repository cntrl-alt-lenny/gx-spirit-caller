/* func_0203c648: chained null-guard, returns (field==1).
 *  if(!p) return 0;
 *  h = NNS_SndArcGetStrmInfo(p->f_ac);  if(!h) return 0;
 *  q = func_0203a7fc(*h);       if(!q) return 0;
 *  return q->f_1d == 1;
 */
extern void *NNS_SndArcGetStrmInfo(unsigned short id);
extern void *func_0203a7fc(void *p);

typedef struct {
    char           _pad00[0xac];
    unsigned short f_ac;   /* +0xac (ldrh) */
} A;

typedef struct {
    char _pad00[0x1d];
    signed char f_1d;      /* +0x1d (ldrsb) */
} C;

int func_0203c648(A *p) {
    void **h;
    C *q;
    if (p == 0) return 0;
    h = (void **)NNS_SndArcGetStrmInfo(p->f_ac);
    if (h == 0) return 0;
    q = (C *)func_0203a7fc(*h);
    if (q == 0) return 0;
    return q->f_1d == 1;
}
