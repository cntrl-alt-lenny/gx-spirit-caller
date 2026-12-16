extern void Fill32(unsigned int value, void *dest, unsigned int size);
struct TextState;
extern void func_02005374(struct TextState *, int, int, int, int, int);

typedef struct {
    unsigned int pad[4];
    int value;
    void (*callback)(struct TextState *, int, int, int, int, int);
    int arg;
    unsigned int :6;
    unsigned int x:6;
    unsigned int y:6;
    unsigned int w:6;
    unsigned int h:6;
    unsigned int :2;
    unsigned int a:4;
    unsigned int b:4;
    unsigned int c:4;
} Obj;

void func_ov000_021b3314(Obj *obj, int x, int y, int value, int arg,
                         int w, int h, int a, int b, int c) {
    Fill32(0, obj, sizeof(Obj));
    obj->x = x;
    obj->y = y;
    obj->value = value;
    obj->arg = arg;
    obj->w = w;
    obj->h = h;
    obj->a = a;
    obj->b = b;
    obj->c = c;
    obj->callback = func_02005374;
}
