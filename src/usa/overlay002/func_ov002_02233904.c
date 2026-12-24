typedef unsigned short u16;
typedef unsigned char u8;
typedef struct { u16 id; u16 side:1; u16 rest:15; u16 pad[2]; u16 value; u16 count; } Self;
typedef struct { unsigned int id:13; unsigned int flag:1; unsigned int rest:8; unsigned int count:8; unsigned int top:2; } Entry;
extern struct { char pad[0x5a8]; int state; } data_ov002_022ce1a8;
extern struct { char pad[0xd70]; int a; int b; int c; } data_ov002_022d008c;
extern int func_0202b0ac(int a0);
extern void func_ov002_021ae320(int a, int b);
extern void func_ov002_021af8f0(int,int,int,int);
extern int *func_ov002_021afa94(void);
extern int func_ov002_021bcf50(int self);
extern void func_ov002_021d5c58(int a,int b,int c,int unused);
extern void func_ov002_021d8324(int,int,int,int,int,int,int);
extern void func_ov002_021d86b4(int,int,int);
extern void func_ov002_021e2a4c(int unused0);
extern void func_ov002_021e2b6c(int unused0);
extern int func_ov002_02257564(int,int,int);
extern int func_ov002_02257a60(void *p,void *q);
extern void func_ov002_02259274(int,int,int);
extern int func_ov002_0225930c(void);
extern void func_ov002_0229cd4c(char *,int,int);
int func_ov002_02233904(Self *self, void *q) {
    char text[256];
    Entry *entry;
    int a, total, slot, result;
    switch(data_ov002_022ce1a8.state) {
    case 0x80:
        result = func_ov002_02257a60(self,q);
        if (result == 0) return 0;
        func_ov002_021e2a4c(result);
        return 0x7f;
    case 0x7f:
        if (func_ov002_02257a60(self,q) == 0) return 0x64;
        func_ov002_021ae320(self->side,0x139);
        return 0x7e;
    case 0x7e:
        func_ov002_021af8f0(self->side,6,self->id,0);
        return 0x7d;
    case 0x7d:
        self->value = ((Entry *)func_ov002_021afa94())->id;
        entry = (Entry *)func_ov002_021afa94();
        self->count = ((Entry *)func_ov002_021afa94())->count * 2 + entry->flag;
        func_ov002_021d86b4(self->side,14,self->count);
        return 0x7c;
    case 0x7c:
        func_ov002_0229cd4c(text,0x45,func_0202b0ac(self->value));
        func_ov002_021ae320(self->side,(int)text);
        func_ov002_02259274(self->side,self->id,(int)func_ov002_02257564);
        return 0x7b;
    case 0x7b:
        if (func_ov002_0225930c() == 0) return 0x7c;
        total = data_ov002_022d008c.b + data_ov002_022d008c.c;
        a = data_ov002_022d008c.a;
        slot = func_ov002_021bcf50(self->side);
        func_ov002_021d8324(self->side,14,self->count,self->side,slot,1,0);
        result = (u8)self->side | ((u8)slot << 8);
        func_ov002_021d5c58(self->side,(u16)result,(u16)((u8)a | ((u8)total << 8)),result);
        return 0x7f;
    case 0x64:
        func_ov002_021e2b6c((int)self);
        return 0;
    }
    return 0;
}


