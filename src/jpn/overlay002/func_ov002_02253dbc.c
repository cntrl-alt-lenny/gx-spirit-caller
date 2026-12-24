typedef unsigned int u32;
struct Entry { u32 id:13; u32 flag:1; u32 mid:8; u32 high:8; u32 tail:2; u32 pad; unsigned short active; unsigned short pad2; u32 pad3; u32 flags; };
struct View { char pad[0x38]; unsigned short active; unsigned short pad2; u32 pad3; u32 flags; };
extern char data_ov002_022cf08c[];
extern int func_ov002_021b9dec(int a, int b);
extern int func_ov002_021b9af4(int player, int idx);
extern int func_ov002_021bb83c(int arg0);
extern void func_ov002_021d58dc(int arg0, int arg1, unsigned short arg2, int arg3, unsigned short arg4);
extern void func_ov002_021d5a90(int arg0, int arg1, int arg2, int arg3);
extern int func_ov002_021d9054(int arg0, int arg1, int arg2);
extern void func_ov002_021df53c(int arg0, int arg1, int idx);
extern void func_ov002_021e2ca4(int arg0, int arg1, int arg2, int arg3);
void func_ov002_02253dbc(int a, int b) {
    int i,j, enabled;
    struct View *p;
    struct Entry *q;
    for(i=0;i<2;i++) {
        p=(struct View *)(data_ov002_022cf08c+(i&1)*0x868);
        q=(struct Entry *)((char *)p+0x30);
        for(j=0;j<5;j++) {
            if(func_ov002_021b9dec(i,j)==0x1009 && p->active!=0 && (((p->flags>>1)|(p->flags>>2))&1)==0) {
                if(func_ov002_021bb83c(0xff9)!=0) {
                    enabled=((p->flags>>6)&1)==0;
                    if(enabled && ((p->flags>>5)&1)==0) {
                        func_ov002_021df53c(i,j,q->high*2+q->flag);
                        func_ov002_021e2ca4(i,j,5,1);
                    }
                    if(i==a && func_ov002_021b9af4(i,j)<4) {
                        func_ov002_021d9054(i,j,1);
                        if(enabled && b==0) {
                            func_ov002_021df53c(i,j,q->high*2+q->flag);
                            func_ov002_021d58dc(i,j,0x1009,3,0);
                        }
                    }
                } else {
                    func_ov002_021e2ca4(i,j,5,0);
                    func_ov002_021d5a90(i,j,0x1009,1);
                    func_ov002_021d9054(i,j,0);
                }
            }
            p=(struct View *)((char *)p+20);
            q++;
        }
    }
}

