typedef struct Header { unsigned char pad[12]; unsigned short offset, count; } Header;
typedef struct Entry { int type; signed char name[0x20]; int a,b; void **out; void (*callback)(int); int arg; void *data; } Entry;
typedef struct {
    char pad0[0x12b4];
    Entry entries[0x90];
    short end, start;
} Block;
extern Block data_02197354;
extern char data_020c67bc[],data_020c67c8[],data_020c67d4[],data_020c67e0[];
extern void *func_02006bf0(void *,int,int);
extern void Task_Invoke(void *p);
extern int func_020070e8(const void *,const void *);
extern int func_0201e564(void *);
extern int func_0201e618(Header *file,int texture,int palette);
extern void *func_0202bdf8(int);
extern void *func_0202bea8(int);
extern void *func_0202bf3c(int id);
extern void *func_0202c658(int id);
int func_02022e90(int mode) {
    Block *block = &data_02197354;
    Entry *e;
    if (data_02197354.start == data_02197354.end) return 0;
    e = &block->entries[block->start];
    if (e->data == 0) {
        if (mode == 2) return 0;
        switch (e->type) {
        case 0:
            if (func_020070e8(e->name,data_020c67bc) >= 0) {
                e->data = func_0202bea8((e->name[8]-'0')*1000 + (e->name[9]-'0')*100 + (e->name[10]-'0')*10 + (e->name[11]-'0'));
            } else if (func_020070e8(e->name,data_020c67c8) >= 0) {
                e->data = func_0202bf3c((e->name[9]-'0')*1000 + (e->name[10]-'0')*100 + (e->name[11]-'0')*10 + (e->name[12]-'0'));
            } else if (func_020070e8(e->name,data_020c67d4) >= 0) {
                e->data = func_0202c658((int)e->name);
            } else {
                e->data = func_02006bf0(e->name,4,0);
            }
            break;
        case 1:
            e->data = func_02006bf0(e->name,4,0);
            *e->out = e->data;
            break;
        case 2:
            if (func_020070e8(e->name,data_020c67e0) >= 0) {
                e->data = func_0202bdf8((e->name[8]-'0')*1000 + (e->name[9]-'0')*100 + (e->name[10]-'0')*10 + (e->name[11]-'0'));
            } else {
                e->data = func_02006bf0(e->name,4,0);
            }
            *e->out = e->data;
            break;
        }
        if (mode == 1) return 1;
    }
    switch (e->type) {
    case 0: func_0201e618(e->data,e->a,e->b); break;
    case 1: case 2: func_0201e564(e->out); break;
    }
    Task_Invoke(e->data);
    e->data = 0;
    if (e->callback) e->callback(e->arg);
    block->start = 1 + block->start;
    if (block->start >= 0x90) block->start = 0;
    return 1;
}
