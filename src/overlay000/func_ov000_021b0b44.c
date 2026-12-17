typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    void *src;
    int unk4, a, b;
    u16 size, unk12;
    u16 layer:4, enabled:1, rest:11;
    u16 flags;
    u32 x:7, y:7, palette:3, other:15;
    u32 dimensions, unk20;
    u16 left:8, top:8;
    u16 width:8, height:8;
} Obj;

typedef struct {
    char pad[0x34];
    u32 :23, active:1;
} Control;

typedef struct {
    int unk;
    void *src;
    char pad[0x24];
    u32 :21, draw:1, upload:1;
} Transfer;

typedef struct {
    char pad[0x25c];
    void *src, *extra;
    int unk[2];
    u32 :5, alternate:1, draw:1, :4, update:1, :20;
    u32 :12, index:4, :16;
    u32 :7, current:3, previous:3;
} State;

extern Control data_ov000_021c758c;
extern Transfer data_ov000_021c7594;
extern State data_ov000_021c75c4;
extern char data_ov000_021c7a40[];
extern int func_0201d47c(Obj *o);
extern int func_0201e5b8(Obj *o);
extern int func_0208e0a0(void);
extern void func_0208f2a8(void);
extern void func_0208f2f4(void *a, int b, int n);
extern void func_0208f368(void);
extern void func_02094504(int value, int dest, int size);
extern void func_ov000_021ae2cc(int n);

void func_ov000_021b0b44(void) {
    Transfer *t = &data_ov000_021c7594;
    State *s = &data_ov000_021c75c4;
    Obj obj;

    if (data_ov000_021c758c.active && t->upload) {
        func_0208f368();
        func_0208f2f4(data_ov000_021c7a40, 0x4000, 0x200);
        func_0208f2a8();
        t->upload = 0;
    }
    if (t->draw && t->src) {
        func_0201d47c(&obj);
        obj.src = t->src;
        obj.layer = 6;
        obj.x = 0;
        obj.y = 0;
        obj.a = -1;
        obj.b = -1;
        obj.size = 0x200;
        obj.enabled = 1;
        obj.palette = 3;
        func_0201e5b8(&obj);
        t->draw = 0;
    }
    if (s->src && s->current != s->previous) {
        Obj part;
        int current = s->current;
        func_0201d47c(&part);
        part.src = s->src;
        part.layer = 7;
        part.left = 0;
        part.width = 0x20;
        part.x = 0;
        part.y = 0;
        part.top = 4 - current;
        part.height = 4;
        part.flags |= 0x4000;
        part.a = 0;
        part.b = 0x2040;
        part.size = 0x800;
        part.enabled = 1;
        part.palette = s->alternate ? 2 : -1;
        part.flags |= 0x8000;
        func_02094504(0, func_0208e0a0(), 0x100);
        func_0201e5b8(&part);
        s->previous = s->current;
        s->alternate = 0;
    }
    if (s->draw) {
        s->draw = 0;
        func_0201d47c(&obj);
        obj.src = s->extra;
        obj.enabled = 1;
        obj.size = 0x600;
        obj.palette = 2;
        obj.a = -1;
        obj.layer = 7;
        obj.b = -1;
        func_0201e5b8(&obj);
    }
    if (s->update) {
        func_ov000_021ae2cc(s->index);
        s->update = 0;
    }
}
