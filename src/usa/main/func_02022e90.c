typedef struct Header { unsigned char pad[12]; unsigned short offset, count; } Header;
typedef struct Entry { int type; signed char name[0x20]; int a,b; void **out; void (*callback)(int); int arg; void *data; } Entry;
typedef struct {
    char pad0[0x12b4];
    Entry entries[0x90];
    short end, start;
} Block;
extern Block gScriptShared;
extern char data_020c67bc[],data_020c67c8[],data_020c67d4[],data_020c67e0[];
extern void *File_Load(void *,int,int);
extern void Task_Invoke(void *p);
extern int String_Find(const void *,const void *);
extern int GraphicsLoad_Run(void *);
extern int Texture_Load(Header *file,int texture,int palette);
extern void *Card_LoadSmallPicture(int);
extern void *Card_LoadTexture16(int);
extern void *Card_LoadTexture128(int id);
extern void *MonsterPicture_Load(int id);
int LoadQueue_Run(int mode) {
    Block *block = &gScriptShared;
    Entry *e;
    if (gScriptShared.start == gScriptShared.end) return 0;
    e = &block->entries[block->start];
    if (e->data == 0) {
        if (mode == 2) return 0;
        switch (e->type) {
        case 0:
            if (String_Find(e->name,data_020c67bc) >= 0) {
                e->data = Card_LoadTexture16((e->name[8]-'0')*1000 + (e->name[9]-'0')*100 + (e->name[10]-'0')*10 + (e->name[11]-'0'));
            } else if (String_Find(e->name,data_020c67c8) >= 0) {
                e->data = Card_LoadTexture128((e->name[9]-'0')*1000 + (e->name[10]-'0')*100 + (e->name[11]-'0')*10 + (e->name[12]-'0'));
            } else if (String_Find(e->name,data_020c67d4) >= 0) {
                e->data = MonsterPicture_Load((int)e->name);
            } else {
                e->data = File_Load(e->name,4,0);
            }
            break;
        case 1:
            e->data = File_Load(e->name,4,0);
            *e->out = e->data;
            break;
        case 2:
            if (String_Find(e->name,data_020c67e0) >= 0) {
                e->data = Card_LoadSmallPicture((e->name[8]-'0')*1000 + (e->name[9]-'0')*100 + (e->name[10]-'0')*10 + (e->name[11]-'0'));
            } else {
                e->data = File_Load(e->name,4,0);
            }
            *e->out = e->data;
            break;
        }
        if (mode == 1) return 1;
    }
    switch (e->type) {
    case 0: Texture_Load(e->data,e->a,e->b); break;
    case 1: case 2: GraphicsLoad_Run(e->out); break;
    }
    Task_Invoke(e->data);
    e->data = 0;
    if (e->callback) e->callback(e->arg);
    block->start = 1 + block->start;
    if (block->start >= 0x90) block->start = 0;
    return 1;
}
