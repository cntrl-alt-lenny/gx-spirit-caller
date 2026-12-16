typedef struct {
    unsigned int a, b;
    unsigned char pad8[0x14];
    struct { unsigned int low8 : 8; unsigned int : 24; };
    unsigned char pad20[4];
    struct { unsigned int : 17; unsigned int mid4 : 4; unsigned int : 11; };
} state_t;
extern void func_02001d0c(state_t *p, int a, int b);
extern void func_02001d68(int arg);
extern void func_02005088(int a0, int a1, int a2, int a3, int a4, int a5);
extern char *func_0202c46c(int idx);
extern int func_0208ddec(void);
extern void func_02094504(int value, void *dest, int size);
extern struct { int pad; unsigned int flags : 3; unsigned int : 29; } data_02104f4c;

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

int func_ov006_021c71e0(Object *obj, int flag)
{
    int base;
    char *text;
    int active;
    base = func_0208ddec() + 0x1420;
    func_02094504(0, (void *)base, 0x2d20);
    if (obj->id == 0) return 1;
    func_02001d0c(&obj->state, 0x13, 0x13);
    func_02001d68(data_02104f4c.flags);
    if (!(flag && (text = obj->cached) && *text))
        text = func_0202c46c(obj->id);
    func_02005088((int)&obj->state, (int)text, base, 6, 4, 12);
    obj->cached = obj->text;
    if (flag) active = 1; else { text = obj->cached; active = 0; if (text && *text) active = 1; }
    obj->active = active;
    return 1;
}
