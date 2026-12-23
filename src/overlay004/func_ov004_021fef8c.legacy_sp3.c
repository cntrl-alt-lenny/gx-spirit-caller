typedef unsigned short u16;

typedef struct Host Host;
typedef struct Tab Tab;
typedef struct Obj { Tab *tab; int pad; u16 flag; } Obj;

extern Obj *data_ov004_02293c84;
extern int func_020807fc(Host *h, Obj *o, int x, int a3, int a4, u16 key);

void func_ov004_021fef8c(Host *h, int x, int a3, int a4, u16 key, int which) {
    func_020807fc(h, &data_ov004_02293c84[which], x, a3, a4, key);
}
