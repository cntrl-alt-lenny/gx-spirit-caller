typedef struct {
    unsigned int a, b;
    unsigned char pad8[0x14];
    struct { unsigned int low8 : 8; unsigned int : 24; };
    unsigned char pad20[4];
    struct { unsigned int : 17; unsigned int mid4 : 4; unsigned int : 11; };
} state_t;
extern void func_02001cec(state_t *p, int a, int b);
extern void func_02001d48(int arg);
extern void func_0200506c(int a0, char *a1, int a2, int a3, int a4, int a5);
extern char *func_0202c418(int idx);
extern int func_0208dd04(void);
extern void func_02094410(int value, void *dest, int size);
extern struct { int pad; unsigned int flags : 3; unsigned int : 29; } data_02104e6c;

typedef struct {
    int field0;
    state_t state;
    char *text;
    int field30, field34;
    int id;
    int field3c;
    int active;
    char *cached;
} Object;

int func_ov006_021c70d4(Object *obj, int flag)
{
    int base;
    char *text;
    int active;
    base = func_0208dd04() + 0x1420;
    func_02094410(0, (void *)base, 0x2d20);
    if (obj->id == 0) return 1;
    func_02001cec(&obj->state, 0x13, 0x13);
    func_02001d48(data_02104e6c.flags);
    if (!(flag && (text = obj->cached) && *text))
        text = func_0202c418(obj->id);
    func_0200506c((int)&obj->state, text, base, 6, 4, 12);
    obj->cached = obj->text;
    if (flag) active = 1; else { text = obj->cached; active = 0; if (text && *text) active = 1; }
    obj->active = active;
    return 1;
}
