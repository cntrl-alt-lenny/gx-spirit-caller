#include <nitro/mi.h>

typedef struct {
    char pad0[0x68];
    char *resource;
    unsigned char kind;
    char pad6d[0x63];
    void *buffer;
    char padd4[4];
    short value;
    short duration;
    short counter;
    unsigned short b0 : 1;
    unsigned short b1 : 1;
    unsigned short b2 : 1;
    unsigned short b3 : 1;
} Obj;

/* As in game/script_objects.h. */
typedef struct ScriptLoadCancel {
    int match;
    void *owner;
    int parts;
} ScriptLoadCancel;

extern void *Task_PostLocked(int size, int alignment, int group);
extern void Task_InvokeLocked(void *block);
extern void *File_Load(char *path, int alignment, int group);
struct GraphicsFile;
extern unsigned short *GraphicsFile_GetPalette(struct GraphicsFile *file);
extern int LoadQueue_CancelParts(ScriptLoadCancel *cancel);
extern int Script_StepBackgroundPalette(Obj *obj);

int Script_SetBackgroundPaletteTransition(Obj *o, int value, int duration) {
    o->b3 = 0;
    if (duration < 0) {
        if (o->buffer != 0) {
            Task_InvokeLocked(o->buffer);
            o->buffer = 0;
        }
    } else {
        if (o->buffer == 0 && o->b2) {
            int size = (o->kind == 1 ? 0x100 : 0x10) * 2;
            void *handle;
            void *dest;
            void *source;

            o->buffer = Task_PostLocked(size, 4, 0);
            Fill32(0, o->buffer, size);
            handle = File_Load(o->resource, 4, 0);
            dest = o->buffer;
            source = GraphicsFile_GetPalette(handle);
            Copy32(source, dest, size);
            Task_InvokeLocked(handle);
        }
        o->value = value;
        o->duration = duration;
        o->counter = 0;
        o->b3 = (unsigned short)(duration != 0);
        if (duration == 0 && o->buffer != 0) {
            ScriptLoadCancel request;

            request.match = 0;
            request.owner = o;
            request.parts = 2;
            LoadQueue_CancelParts(&request);
            o->duration = 2;
            o->counter = 1;
            Script_StepBackgroundPalette(o);
            o->duration = 0;
            o->counter = 0;
        }
    }
    return 1;
}
