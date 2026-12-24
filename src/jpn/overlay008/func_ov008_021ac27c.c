#include <nitro/os_format.h>

typedef struct {
    void *task;
    int pad04[2];
    int y;
    int pad10;
    unsigned short mode : 4;
    unsigned short enabled : 1;
    unsigned short rest : 11;
    unsigned short pad16;
    unsigned int low : 14;
    unsigned int priority : 3;
    unsigned int high : 15;
    unsigned int a : 8;
    unsigned int b : 8;
    unsigned int spare : 16;
    int tail[2];
} Obj;
extern int GraphicsLoad_Init(Obj *o);
extern int GraphicsLoad_Run(Obj *o);
extern void *File_Load(void *name, int heap, int flags);
extern void Task_Invoke(void *p);
typedef struct { unsigned short id; char pad[0x32]; } Entry;
extern Entry data_ov008_021b2670[];
typedef struct { char pad[0x34]; int mode; } State;
extern State gSharedState;
extern const signed char gOv008_PathPackJapanese[];
extern const signed char data_ov008_021b2560[];
void Ov008_LoadPackPicture(int index, int slot) {
    Obj obj;
    signed char name[0x20];
    unsigned short id = data_ov008_021b2670[index].id;
    if (id == 0) return;
    if (gSharedState.mode == 0) {
        OS_SPrintf(name, gOv008_PathPackJapanese, id);
    } else {
        OS_SPrintf(name, data_ov008_021b2560, id);
    }
    GraphicsLoad_Init(&obj);
    obj.task = File_Load(name, 4, 0);
    obj.mode = 9;
    obj.y = ((slot << 4) + 0x293) << 7;
    obj.enabled = 1;
    obj.priority = 7;
    GraphicsLoad_Run(&obj);
    Task_Invoke(obj.task);
}
