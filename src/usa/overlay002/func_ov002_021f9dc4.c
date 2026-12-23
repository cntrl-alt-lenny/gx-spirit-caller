typedef unsigned short u16;
struct St { u16 f0; u16 bit:1; u16 field:5; u16 rest:10; u16 pad[2]; u16 id; u16 mask; u16 count; };
struct State { char pad[0x5b4]; int step; };
struct Result { char pad[0xd70]; int player; int base; int idx; };
extern struct State data_ov002_022ce1a8;
extern struct Result data_ov002_022d008c;
extern void func_ov002_021ae320(int a,int b);
extern void func_ov002_021af8f0(int a,int b,int c,int d);
extern int *func_ov002_021afa94(void);
extern void func_ov002_021dea38(int a,int b);
/* Original calls these helpers without supplying their unused argument. */
extern void func_ov002_021e2a4c();
extern void func_ov002_021e2b6c();
extern int func_ov002_0223b340(int a,int b,int c);
extern int func_ov002_0223b378(int key);
extern int func_ov002_0223b3d4(int key,int idx);
extern int func_ov002_022574e0(int a0,int a1,int a2);
extern int func_ov002_022592c0(int a,int b,int c);
extern int func_ov002_0225930c(void);
int func_ov002_021f9dc4(struct St *p) {
    switch (data_ov002_022ce1a8.step) {
    case 0:
        func_ov002_021ae320(p->bit,0x1a);
        data_ov002_022ce1a8.step++;
        return 0;
    case 1:
        func_ov002_021af8f0(p->bit,6,p->f0,0);
        func_ov002_021e2a4c();
        data_ov002_022ce1a8.step++;
        return 0;
    case 2:
        p->id = (unsigned)(*func_ov002_021afa94() << 19) >> 19;
        p->mask=0;
        p->count=0;
        func_ov002_021ae320(p->bit,0x12);
        data_ov002_022ce1a8.step++;
        return 0;
    case 3:
        func_ov002_022592c0(p->bit,1,(int)func_ov002_022574e0);
        data_ov002_022ce1a8.step++;
        return 0;
    case 4:
        if (func_ov002_0225930c()!=0) {
            int idx, base, i, player, id, n;
            id=p->id;
            player=data_ov002_022d008c.player;
            base=data_ov002_022d008c.base;
            idx=data_ov002_022d008c.idx;
            n=func_ov002_0223b378(id);

            for (i=0;i<n;i++) {
                if (!(p->mask & (1<<i))) {
                    if (func_ov002_0223b340(func_ov002_0223b3d4(id,i),player,base+idx)!=0) {
                        p->mask |= 1<<i;
                        break;
                    }
                }
            }
            func_ov002_021dea38(player,base+idx);
            p->count++;
            if (p->count >= n-1) {
                data_ov002_022ce1a8.step++;
                return 0;
            }
        }
        data_ov002_022ce1a8.step--;
        return 0;
    case 5:
        func_ov002_021dea38(p->bit,p->field);
        func_ov002_021e2b6c();
        data_ov002_022ce1a8.step++;
        return 0;
    default: return 1;
    }
}


