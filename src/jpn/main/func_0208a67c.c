typedef struct Obj {
    char pad0[0x110];
    int flag : 1;
    char pad114[0x50];
    void (*f164)(struct Obj *);
} Obj;

extern void FreeChannel(Obj *o);
extern void RemoveCommandByPlayer(void *list, Obj *target);
extern void FreePlayer(Obj *self);
extern char data_021a5c50[];
extern char *data_021a5760;

void func_0208a67c(Obj *o)
{
    if (o->flag == 0) {
        return;
    }
    FreeChannel(o);
    o->f164(o);
    RemoveCommandByPlayer(data_021a5c50, o);
    if (data_021a5760 != 0) {
        RemoveCommandByPlayer(data_021a5760 + 0x4e0, o);
    }
    FreePlayer(o);
}
