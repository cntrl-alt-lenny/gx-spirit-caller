extern int func_ov002_021fe2e4(void);
extern int func_ov002_02253710(void);
extern int func_ov002_0225406c(void);
extern int func_ov002_022546dc(void);
extern int func_ov002_02254824(void);
extern int func_ov002_0225499c(void);
extern int func_ov002_02254cac(void);
extern int func_ov002_02255060(void);
extern int func_ov002_022550ec(void);
extern int func_ov002_0225525c(void);
extern int func_ov002_0225536c(void);
extern int func_ov002_022554bc(void);
extern int func_ov002_02255774(void);
extern int func_ov002_02255804(void);
extern int func_ov002_02255b1c(void);
extern int func_ov002_02255c88(void);
extern int func_ov002_02255d6c(void);
extern int func_ov002_02255e84(void);
extern int func_ov002_02255f9c(void);
extern int func_ov002_02256020(void);
extern int func_ov002_022560f8(void);
extern int func_ov002_02256308(void);
extern int func_ov002_022563f4(void);
extern int func_ov002_022564dc(void);
extern int func_ov002_02256638(void);
extern int func_ov002_02256724(void);
extern int func_ov002_022567c0(void);
extern int func_ov002_02256968(void);
extern int func_ov002_022569e0(void);
extern int func_ov002_02256af0(void);
extern int func_ov002_02256c08(void);
extern int func_ov002_02256d34(void);
extern void func_ov002_021b0d18(void);
extern int func_ov002_021c3c10(int);
extern int func_ov002_021d500c(int,int);
extern int func_ov002_021d5138(int,int);
extern void func_ov002_021d5f1c(int,int);
extern int func_ov002_021e26d0(int,int);
extern void func_ov002_021e27c4(int);
extern void func_ov002_021e2ae4(void);
/* The original passes no argument; the defined parameter is unused. */
extern void func_ov002_021e2b6c();
extern int func_ov002_022538b8(int);
extern int func_ov002_02253b04(int);
extern void func_ov002_02253dbc(int,int);
extern int func_ov002_022558b0(int);
struct State { char pad0[0xd0]; unsigned flags; char pad1[0xc18]; int player; char pad2[0x1c]; int mode; char pad3[0x2c]; int active; int next; };
extern struct State data_ov002_022d008c;
extern int data_ov002_022cd664[];
extern char data_ov002_022cf08c[];
typedef struct { unsigned id:13; unsigned rest:19; } Card;
int func_ov002_02256f44(void) {
    int p, i, j;
    char *q, *base;
    if (data_ov002_022d008c.active == 0) return 0;
    func_ov002_021b0d18();
    if (data_ov002_022d008c.mode != 0 && data_ov002_022cd664[data_ov002_022d008c.player] == 2) return 0;
    func_ov002_021e2ae4();
    if (func_ov002_021fe2e4() || func_ov002_02253710() || func_ov002_0225406c()) goto cleanup;
    func_ov002_02253dbc(-1,0);
    if (func_ov002_02255d6c() || func_ov002_02255e84() || func_ov002_022569e0() || func_ov002_02256d34() || func_ov002_02256020() || func_ov002_0225525c() || func_ov002_02254824() || func_ov002_02254cac() || func_ov002_02255b1c() || func_ov002_0225536c() || func_ov002_022550ec() || func_ov002_022546dc() || func_ov002_022554bc() || func_ov002_02255c88() || func_ov002_02256308() || func_ov002_022563f4() || func_ov002_022564dc() || func_ov002_02256638() || func_ov002_022538b8(0x16da) || func_ov002_02253b04(0x142c) || func_ov002_02253b04(0x17a4) || func_ov002_02253b04(0x151a) || func_ov002_02253b04(0x1574) || func_ov002_02253b04(0x1a51) || func_ov002_022538b8(0x18b2) || func_ov002_02256968() || func_ov002_02255f9c() || func_ov002_02256af0() || func_ov002_022567c0() || func_ov002_022560f8() || func_ov002_0225499c() || func_ov002_02256c08()) goto cleanup;
    if (!(data_ov002_022d008c.flags & 1)) {
        if (func_ov002_02256724() || func_ov002_02255060() || func_ov002_02255774() || func_ov002_022558b0(0x158b) || func_ov002_022558b0(0x160f) || func_ov002_02255804()) goto cleanup;
    }
    for (i=0;i<2;i++) {
        p=data_ov002_022d008c.player ^ i;
        if (func_ov002_021c3c10(p)) func_ov002_021e26d0(p,1);
        else {
            func_ov002_021e26d0(p,0);
            if ((*(unsigned *)(data_ov002_022cf08c + (p&1)*0x868 + 0x11c) >> 2)&1) func_ov002_021e27c4(p);
        }
    }
    for (i=0;i<2;i++) {
        p=data_ov002_022d008c.player ^ i;
        base=data_ov002_022cf08c+(p&1)*0x868;
        q=base+0x30;
        for(j=0;j<5;j++,q+=0x14,base+=0x14) {
            if (((Card *)q)->id) {
                if (*(unsigned short *)(base+0x38)==0) func_ov002_021d5f1c(p,j);
                if (func_ov002_021d5138(p,j) || func_ov002_021d500c(p,j)) goto cleanup;
            }
        }
    }
    if (func_ov002_02253b04(0x1762) || func_ov002_02253b04(0x186b) || func_ov002_02253b04(0x1862) || func_ov002_02253b04(0x1875)) goto cleanup;
    func_ov002_021e2b6c();
    data_ov002_022d008c.active=0;
    data_ov002_022d008c.next=0;
    return 0;
cleanup:
    func_ov002_021e2b6c();
    return 1;
}




