typedef struct {
    unsigned int id : 24;
    unsigned int flags : 8;
} ref_02039990_t;

extern void *func_02088f3c(int id);
extern void func_02096058(void *a, int b, void *c);

int func_02039940(int *a, ref_02039990_t *b) {
    void *pa;
    void *pb;

    pa = func_02088f3c(*a);
    if (pa == 0) {
        return 0;
    }
    pb = func_02088f3c(b->id);
    if (pb == 0) {
        return 0;
    }
    func_02096058(pa, 0, pb);
    return 1;
}
