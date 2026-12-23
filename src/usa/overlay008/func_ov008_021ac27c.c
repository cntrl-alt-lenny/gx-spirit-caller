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
extern int func_0201d428(Obj *o);
extern int func_0201e564(Obj *o);
extern void *func_02006bf0(void *name, int heap, int flags);
extern void Task_Invoke(void *p);
extern int OS_SPrintf(signed char *buffer, const signed char *format, ...);
typedef struct { unsigned short id; char pad[0x32]; } Entry;
extern Entry data_ov008_021b2670[];
typedef struct { char pad[0x34]; int mode; } State;
extern State data_02103fcc;
extern const signed char data_ov008_021b254c[];
extern const signed char data_ov008_021b2560[];
void func_ov008_021ac27c(int index, int slot) {
    Obj obj;
    signed char name[0x20];
    unsigned short id = data_ov008_021b2670[index].id;
    if (id == 0) return;
    if (data_02103fcc.mode == 0) {
        OS_SPrintf(name, data_ov008_021b254c, id);
    } else {
        OS_SPrintf(name, data_ov008_021b2560, id);
    }
    func_0201d428(&obj);
    obj.task = func_02006bf0(name, 4, 0);
    obj.mode = 9;
    obj.y = ((slot << 4) + 0x293) << 7;
    obj.enabled = 1;
    obj.priority = 7;
    func_0201e564(&obj);
    Task_Invoke(obj.task);
}
