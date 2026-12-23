typedef unsigned char u8;
typedef unsigned short u16;

typedef struct Obj Obj;

typedef struct {
    u8 unk[0xc];
} Entry;

typedef struct {
    u8 unk_000[0x788];
    void *pool;
} Work;

struct Obj {
    u8 unk_00[0x18];
    void (*func)(Obj *, int);
    u8 unk_1c[4];
    Obj *self;
    Entry *entry;
    int unk_28;
    int unk_2c;
    void *ptr;
    u16 pos;
    u8 width;
    u8 height;
};

extern Work *data_ov004_02293c84;

extern Obj *func_ov004_021fe914(void *pool);
extern void *func_ov004_02200504(int screen, int size, int flag, int *out);
extern int func_020805b0(unsigned int x, unsigned int y);
/* its definition takes (void); no parameter list so the real arguments can be passed */
extern void func_02080728();

static inline int GetCharAddr(int screen, int pos)
{
    int base = screen == 1 ? 0x6600000 : 0x6400000;
    return base + (pos << 7);
}

Obj *func_ov004_021ff340(int screen, int width, int height, int flag, int *count, int index)
{
    Obj *obj;
    int pos;
    Entry *entry;

    obj = func_ov004_021fe914(data_ov004_02293c84->pool);
    obj->width = width;
    obj->height = height;
    obj->ptr = func_ov004_02200504(screen, width * height, flag, &pos);
    obj->pos = pos;
    *count = func_020805b0(width, height);
    func_02080728(obj, GetCharAddr(screen, pos), width, height, 4);
    obj->func(obj, 0);
    entry = (Entry *)data_ov004_02293c84 + index;
    obj->self = obj;
    obj->entry = entry;
    obj->unk_28 = 1;
    obj->unk_2c = 1;
    return obj;
}
