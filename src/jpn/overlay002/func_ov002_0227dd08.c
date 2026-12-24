typedef unsigned short u16;
typedef unsigned int u32;
struct Self { u16 id; u16 side:1; u16 slot:5; u16 pad:8; u16 flip:1; u16 pad2:1; u16 flag:1; u16 pad4:5; u16 value:9; u16 rest:1; };
struct Slot { u32 id:13; u32 flag:1; u32 pad:8; u32 value:8; u32 rest:2; u16 x; u16 mode; char tail[12]; };
extern int data_ov002_022cd444;
extern int data_ov002_022cd314[];
extern char data_ov002_022cf08c[],data_ov002_022cf098[],data_ov002_022cf09c[],data_ov002_022cf0c2[];
extern int func_ov002_021baf88(int id);
extern int func_ov002_021bbe70(int arg0);
extern int func_ov002_021bce20(int a);
extern int func_ov002_021c3afc(int idx);
extern int func_ov002_021c3b70(int arg0,int arg1);
extern int func_ov002_021c8390(int a,int b);
extern int func_ov002_021fea18(struct Self *self);
extern int func_ov002_0223f5dc(struct Self *self);
/* This caller passes an integer side as the first argument. */
extern int func_ov002_02253600(int side,int arg1,int arg2);
extern int func_ov002_022575f0(int arg0);
extern int func_ov002_022579d0(int a,int b);
extern void func_ov002_0227afa0(int arg,int a,void *b);
extern int func_ov002_0227da20(int id,int flag,int enabled);
extern int func_ov002_0227dbf4(int val);
extern int func_ov002_0227dc7c(int arg0,int (*fn)(int));
extern int func_ov002_02280ce4(struct Self *,int,int,int);
extern int func_ov002_0228c754(int arg0,unsigned int mask,int (*callback)(int,int));
extern int func_ov002_0228dcd0(int a,int b);
/* The original caller also passes an unused second argument. */
extern int func_ov002_02296e94(struct Self *p,int unused);
int func_ov002_0227dd08(struct Self *self) {
    int side = self->side ^ self->flip;
    struct { int data[11]; } buf;
    int i;
    int count;
    int value;
    struct Slot *p;
    char *row;
    int other;
    data_ov002_022cd444 = side;
    switch (self->id) {
    case 0x10d6: return func_ov002_021bbe70(side)>1;
    case 0x12a3: return *(u16 *)(data_ov002_022cf0c2+(self->side&1)*0x868+self->slot*20)==0;
    case 0x1200: return func_ov002_022579d0((int)self,1-self->side)>0;
    case 0x13e3: return func_ov002_02280ce4(self,1-self->side,-1,0)>=0;
    case 0x1657: {
        if (data_ov002_022cd314[0]!=data_ov002_022cd314[1]) {
            struct Slot *p=(struct Slot *)(data_ov002_022cf08c+(self->side&1)*0x868+0x30);
            if (self->value != p[self->slot].value*2+p[self->slot].flag) return 1;
            if (self->side==data_ov002_022cd314[0]) {
                struct Slot *q=(struct Slot *)(data_ov002_022cf08c+(data_ov002_022cd314[1]&1)*0x868+0x30);
                if (q[data_ov002_022cd314[8]].id) return 1;
            }
        }
        return 0;
    }
    case 0x14ab: return *(int *)(data_ov002_022cf08c+(self->side&1)*0x868)>=0x1194;
    case 0x19cb:
        if (func_ov002_021baf88(0x1398)) return 0;
    case 0x1181: return func_ov002_021fea18(self)==0;
    case 0x17e2: return func_ov002_022579d0((int)self,1-self->side)>0;
    case 0x18e0: return func_ov002_021bce20(1-side)>0;
    case 0x1593: return ((struct Slot *)(data_ov002_022cf08c+(self->side&1)*0x868+0xf8))->id==0;
    case 0x1333: case 0x1335: case 0x133c: case 0x133e: case 0x133f: case 0x1342: case 0x18f4: case 0x1939:
        if (func_ov002_0227dc7c(1-side,func_ov002_0227dbf4)) return 0;
        return func_ov002_02253600(side,self->id,func_ov002_0223f5dc(self))>0;
    case 0x1293: case 0x136a: case 0x139d: case 0x152f: case 0x15b6: case 0x1612: case 0x17c5: case 0x17e5: case 0x17e6: case 0x1807: case 0x180b: case 0x180c: case 0x183d: case 0x1867: case 0x1919: case 0x194f: case 0x19c5: case 0x1a1a:
        return func_ov002_02253600(side,self->id,func_ov002_0223f5dc(self))>0;
    case 0x16cb: case 0x17e3: case 0x1826: case 0x1861: case 0x19d3: case 0x19d4: {

        count=0;
        value=func_ov002_021c8390(self->side,self->slot);
        other=1-side;
        row=data_ov002_022cf08c+(other&1)*0x868;
        p=(struct Slot *)(row+0x30);

        for (i=0;i<=4;i++,p++,row+=20) {
            if (p->id) {
                func_ov002_0227afa0(other,i,&buf);
                if (value > (*(u16 *)(row+0x36) ? buf.data[6]:buf.data[5])) return 1;
                count++;
            }
        }
        return count==0;
    }
    case 0x1967: {
        struct Id { u32 id:13; };
        unsigned int i=0;
        if (i<*(u32 *)(data_ov002_022cf098+(side&1)*0x868)) {
            do {
                if (func_ov002_0227da20(((struct Id *)(data_ov002_022cf08c+(side&1)*0x868+0x120))[i].id,0,0)) return 1;
                i++;
            } while (i<*(u32 *)(data_ov002_022cf08c+(side&1)*0x868+0xc));
        }
        return 0;
    }
    case 0x14c4: case 0x1a97:
        if (func_ov002_02253600(side,self->id,func_ov002_0223f5dc(self))) return func_ov002_021c3afc(side)<2;
        return 0;
    case 0x1984:
        if (*(u32 *)(data_ov002_022cf09c+(side&1)*0x868)==1) return 1;
        return func_ov002_02296e94(self,0);
    case 0x16cd: return *(u32 *)(data_ov002_022cf09c+(side&1)*0x868)>=5;
    case 0x175d: return func_ov002_0228c754(self->side,func_ov002_022575f0((int)self),func_ov002_0228dcd0)>=0;
    case 0x1a6d: case 0x1a6e: case 0x1a6f: case 0x1b4c: case 0x1b4d: case 0x1b4e: return 0;
    case 0x1a61:
        if (func_ov002_021c3b70(self->side,5)) return 1;
        return func_ov002_021c3afc(self->side)>=3;
    default: return 1;
    }
}
