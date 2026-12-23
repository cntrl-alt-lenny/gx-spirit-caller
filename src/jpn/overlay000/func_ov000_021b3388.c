#include <nitro/mi.h>

typedef struct state state_t;

typedef struct {
    int x, y, z;
    void *source;
    unsigned int offset;
    void (*draw)(state_t *, void *, void *, int, int, unsigned int);
    int screen;
    unsigned int visible : 1;
    unsigned int dirty : 1;
    unsigned int palette : 4;
    unsigned int width : 6;
    unsigned int height : 6;
    unsigned int : 14;
    unsigned int : 4;
    unsigned int colorA : 4;
    unsigned int colorB : 4;
    unsigned int : 20;
} Object;

extern state_t data_02102bb0;
extern struct {
    int field0;
    unsigned int mode : 3;
    unsigned int : 29;
} data_02104e6c;

extern void *func_ov000_021b336c(Object *obj);
extern void func_ov000_021b3340(Object *obj, int *width, int *height);
extern void func_02001cec(state_t *p, int a, int b);
extern void func_02001d48(int arg);
extern void func_02001c78(unsigned int a, unsigned int b);
extern void func_ov000_021b3328(Object *obj, int visible);

void func_ov000_021b3388(Object *obj) {
    void *dest;
    int width, height;

    dest = func_ov000_021b336c(obj);
    func_ov000_021b3340(obj, &width, &height);
    obj->dirty = 0;
    func_02001cec(&data_02102bb0, width, height);
    func_02001d48(data_02104e6c.mode);
    func_02001c78(obj->colorA, obj->colorB);
    MIi_CpuClearFast(0, dest, width * height * 32);
    obj->draw(&data_02102bb0, obj->source, dest, 1, 1, obj->palette);
    func_ov000_021b3328(obj, 1);
}
