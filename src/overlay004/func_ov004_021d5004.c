struct G_e500 { char pad[0xc90]; int c90; };
struct G_b500 { char pad[0x48]; int f48; };

struct State {
    char pad0[0x30];
    int next;
    char pad34[4];
    int flag;
    int step;
    char pad40[0x218];
    int message;
};

extern void *func_0203268c(void);
/* The assembly consumes r0 from this call; its C definition says void. */
extern int func_02033770(void *p, int a);
/* The assembly consumes r0 from this wrapper; its C definition says void. */
extern int func_020337fc(void *p);
extern int func_02033808(void *p, int set);

static inline int pressed(unsigned int mask) { return (*(unsigned int *)((char *)func_0203268c() + 0xeb4) & mask) ? 1 : 0; }

extern struct {
    struct G_b500 head;
    char pad3000[0x3000 - sizeof(struct G_b500)];
    struct G_e500 menu;
} data_ov004_0220b500;

void func_ov004_021d5004(struct State *p) {
    int flag;
    struct G_b500 *s;
    if (p->flag) { p->flag = 0; flag = 1; } else flag = 0;
    if (flag) p->message = 0;
    if (p->message == 0) p->message = func_02033770(func_0203268c(), 2);
    s = &data_ov004_0220b500.head;
    if ((data_ov004_0220b500.menu.c90 == 0 || s->f48 == 1) &&
        func_020337fc(func_0203268c()) != 0) return;
    if (p->message == 0) return;
    if (pressed(0x1000) != 1) return;
    if (pressed(0x2000) == 1) {
        func_02033808(func_0203268c(), 1);
        p->next = 0x20;
        p->flag = 1;
        p->step = 0;
    } else if (s->f48 == 1) {
        p->next = 0x18;
        p->flag = 1;
        p->step = 0;
    } else {
        p->next = 0x1d;
        p->flag = 1;
        p->step = 0;
    }
}
