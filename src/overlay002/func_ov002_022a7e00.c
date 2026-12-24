typedef struct { char pad[0x5a0]; unsigned short entries[10]; int count; int active; int selected; int timer; } State;
typedef struct { char pad[0x1c]; unsigned int a:8; unsigned int b:8; } Obj;
typedef struct { void *task; int f4,f8,fc; short f10; unsigned short f12,f14,f16; int f18; char tail[0xc]; } Desc;
extern char data_ov002_022cc2e0[], data_ov002_022cc2f8[];
extern void *File_Load(void *,int,int);
extern void Task_Invoke(void *p);
extern int GraphicsLoad_Init(Obj *o);
extern int GraphicsLoad_Run(Desc *);
extern void *func_ov002_021afb90(int i);
extern int Ov002_GetCardCopyAt(int,int,int);
void func_ov002_022a7e00(State *s, int a, int b, int c, int flag) {
    Desc d;
    void *task;
    int value;
    int i;
    if (s->count == 0) {
        task=File_Load(flag ? data_ov002_022cc2e0 : data_ov002_022cc2f8,4,0);
        GraphicsLoad_Init((Obj *)&d);
        d.f14=(d.f14 & ~0xf)|9;
        d.task=task;
        d.fc=0xae80;
        d.f14 |= 0x10;
        d.f10=-1;
        GraphicsLoad_Run(&d);
        Task_Invoke(task);
    }
    if (flag) {
        s->selected=0;
        s->count = s->count > c+1 ? s->count : c+1;
        s->active=s->count;
        *(unsigned int *)func_ov002_021afb90(c) &= ~0x4000;
        return;
    }
    value=Ov002_GetCardCopyAt(a,b,c);
    for(i=0;i<s->count;i++) {
        if(value==s->entries[i]) return;
    }
    s->selected=-1;
    s->entries[s->count++]=value;
    s->active=s->count;
}

