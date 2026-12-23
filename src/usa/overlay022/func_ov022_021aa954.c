typedef struct { unsigned short f0, f2; int f4; unsigned int f8; int fc, f10; void *f14; } Hdr1;
typedef struct { int f0, f4, f8; void *fc; } Hdr2;
typedef struct { int f0, f4; } Out;
typedef struct { char pad[4]; unsigned int mode:3; unsigned int rest:29; } Selector;
typedef struct { short slots[13]; short count; } Record;
typedef struct { char pad[0x880]; int *resource; char pad2[0x800]; int entries[13]; } State;
/* 021ab9c0 is the start of the block of memory that State lies in, 0x48 bytes
 * further on: these four fields are the words at 8, 0xc, 0x874 and 0x878 of
 * the State. */
typedef struct { char pad[0x50]; int duration,timer; char pad2[0x864]; int task874,task878; } Control;
extern void *data_ov022_021ab8c0[];
extern int data_ov022_021ac28c, data_ov022_021ac48c, data_ov022_021ab9e4[], data_ov022_021ab9d0[];
extern int data_ov022_021acb28[], data_ov022_021ac284, data_ov022_021ac288;
extern const Record data_ov022_021ab804[];
extern Selector data_02104e6c;
extern State data_ov022_021aba08;
extern Control data_ov022_021ab9c0;
extern void func_ov022_021aa460(int, int, int, int);
extern int func_0201ed58(int,int), func_0201ed90(int,int), func_0201ed20(int,int), func_0201ece8(int,int);
extern void func_0207f528(Hdr1 *, int, int, int *);
extern void func_0207f428(Hdr2 *, int, int, Out *);
extern void Task_Invoke(void *);
extern void Copy32(void *, void *, int);
extern int NNS_G2dGetCellDataByIdx(int *, unsigned);
extern void func_0208c79c(unsigned short *, int);
extern int func_0203737c(int,int,int,int);
int func_ov022_021aa954(void) {
    State *state = &data_ov022_021aba08; Hdr1 *a; Hdr2 *b; int h; int i;
    func_ov022_021aa460(0,0,1,(int)&data_ov022_021ac28c);
    func_ov022_021aa460(1,5,1,(int)&data_ov022_021ac48c);
    h = func_0201ed58((int)&a,(int)data_ov022_021ab8c0[3]);
    func_0207f528(a,0,1,data_ov022_021ab9e4);
    Task_Invoke((void *)h);
    h = func_0201ed90((int)&b,(int)data_ov022_021ab8c0[4]);
    func_0207f428(b,0,1,(Out *)data_ov022_021ab9d0);
    Task_Invoke((void *)h);
    Copy32((void *)0x05000200,data_ov022_021acb28,0x20);
    data_ov022_021ab9c0.task874 = func_0201ed20((int)&data_ov022_021ac284,(int)data_ov022_021ab8c0[5]);
    data_ov022_021ab9c0.task878 = func_0201ece8((int)&data_ov022_021ac288,(int)data_ov022_021ab8c0[6]);
    for (i=0;i<13;i++) {
        int id = data_ov022_021ab804[data_02104e6c.mode].slots[i];
        if (id != -1) state->entries[i] = NNS_G2dGetCellDataByIdx(state->resource,(unsigned short)id);
    }
    data_ov022_021ab9c0.duration = 0x14000;
    data_ov022_021ab9c0.timer = 0x14000;
    func_0208c79c((unsigned short *)0x0400006c,-16);
    func_0208c79c((unsigned short *)0x0400106c,-16);
    func_0203737c(0x2e,1,0,-1);
    return 1;
}


