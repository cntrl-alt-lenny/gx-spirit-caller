#include <nitro/mi.h>

typedef struct { int type, id, mode; } Query;
typedef struct { char pad[12]; void *data; } Palette;
typedef struct {
    char pad0[0x68];
    signed char *name;
    int source;
    char pad70[8];
    unsigned char kind;
    char pad79[0x188-0x79];
    void *buffer;
    char pad18c[6];
    short start, count, step;
    char pad198[2];
    unsigned short b0:1, b1:1, b2:1, b3:1, active:1;
} Obj;
/* The assembly memory helpers consume three argument registers. */
extern void Task_InvokeLocked(void *p);
extern void *Task_PostLocked(int size, int align, int flags);
extern int File_Load(signed char *, int, int);
extern int String_Find(signed char *, const char *);
extern int GraphicsFile_GetPalette(int arg);
extern int SpriteFile_LoadPalette(int arg0, int arg1);
extern int func_02022d54(Query *q);
extern int func_02029f74(Obj *o);
extern int Card_LoadSmallPicture(int);
extern char data_020c6958[];
int func_02029d40(Obj *o, int start, int count) {
    Palette *pal;
    Query q;
    o->active = 0;
    if (count < 0) {
        if (o->buffer != 0) {
            Task_InvokeLocked(o->buffer);
            o->buffer = 0;
        }
    } else {
        if (o->buffer == 0) {
            int size;
            int handle;
            if (o->b2) {
                size = (*(unsigned char *)&o->source == 1 ? 0x100 : 0x10) * 2;
                o->buffer = Task_PostLocked(size, 4, 0);
                Fill32(0, o->buffer, size);
                if (String_Find(o->name, data_020c6958) >= 0) {
                    handle = Card_LoadSmallPicture((o->name[11]-0x30) + ((o->name[10]-0x30)*10 + ((o->name[8]-0x30)*1000 + (o->name[9]-0x30)*100)));
                } else {
                    handle = File_Load(o->name, 4, 0);
                }
                { void *dst = o->buffer; int src = GraphicsFile_GetPalette(handle); Copy32((void *)src, dst, size); }
                Task_InvokeLocked((void *)handle);
            } else {
                size = (o->kind == 1 ? 0x100 : 0x10) * 2;
                o->buffer = Task_PostLocked(size, 4, 0);
                Fill32(0, o->buffer, size);
                handle = SpriteFile_LoadPalette((int)&pal, o->source);
                Copy32(pal->data, o->buffer, size);
                Task_InvokeLocked((void *)handle);
            }
        }
        o->start = start;
        o->count = count;
        o->step = 0;
        o->active = (unsigned short)(count != 0);
        if (count == 0 && o->buffer != 0) {
            q.type = 0;
            q.id = (int)o;
            q.mode = 2;
            func_02022d54(&q);
            o->count = 2;
            o->step = 1;
            func_02029f74(o);
            o->count = 0;
            o->step = 0;
        }
    }
    return 1;
}



