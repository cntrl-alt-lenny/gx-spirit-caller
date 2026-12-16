typedef struct {
    void *data;
    int f4, x, y;
    unsigned short z, pad12;
    unsigned short kind:4, enabled:1, unused14:11;
    unsigned short rest16:14, flag16:1, top16:1;
    unsigned int a:7, b:7, mode:3, unused18:15;
    unsigned int width:8, height:8, unused1c:16;
    int f20;
    unsigned short u:8, v:8;
    unsigned short w:8, h:8;
} Obj;
struct Nibble { unsigned value:4; };
extern char data_ov012_021cc6dc[];
typedef struct { const signed char *entry[6]; } Table;
extern Table data_ov012_021cc138;
/* The C forwarder is typed void, but its original returns the forwarded r0. */
extern int func_020139b4(void);
extern int func_0201d47c(Obj *o);
extern int func_0201e5b8(Obj *o);
extern void *func_02006c0c(const void *, int, int);
extern void Task_Invoke(void *p);
extern int OS_SPrintf(signed char *buffer, const signed char *format, ...);
void func_ov012_021ca814(int mode) {
    Obj obj;
    Table table;
    signed char buf[0x20];
    char *base = data_ov012_021cc6dc;
    int page = func_020139b4();
    table=data_ov012_021cc138;
    func_0201d47c(&obj);
    obj.kind=1;
    obj.a=0;
    obj.b=0;
    obj.width=0x40;
    obj.height=0x40;
    obj.mode=3;
    obj.x=0;
    obj.y=0;
    obj.z=0;
    obj.enabled=1;
    if (mode != 0) {
        if (mode == 1) {
            obj.data=func_02006c0c(table.entry[((struct Nibble *)(base+0x160))->value],4,0);
            obj.u=0;
            obj.w=0x40;
            obj.v=0;
            obj.h=0x40;
            obj.flag16=1;
        }
    } else {
        OS_SPrintf(buf, table.entry[0], page+10);
        obj.data=func_02006c0c(buf,4,0);
    }
    func_0201e5b8(&obj);
    Task_Invoke(obj.data);
}
