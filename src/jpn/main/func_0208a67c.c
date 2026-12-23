typedef struct Obj {
    char pad0[0x110];
    int flag : 1;
    char pad114[0x50];
    void (*f164)(struct Obj *);
} Obj;

extern void func_0208a640(Obj *o);
extern void func_0208a5d0(void *q, Obj *o);
extern void func_0208a7d4(Obj *o);
extern char data_021a5c50[];
extern char *data_021a5760;

void func_0208a67c(Obj *o)
{
    if (o->flag == 0) {
        return;
    }
    func_0208a640(o);
    o->f164(o);
    func_0208a5d0(data_021a5c50, o);
    if (data_021a5760 != 0) {
        func_0208a5d0(data_021a5760 + 0x4e0, o);
    }
    func_0208a7d4(o);
}
