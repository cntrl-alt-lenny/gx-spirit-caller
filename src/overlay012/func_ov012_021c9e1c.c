typedef struct { int x,y,z; } Vec;
typedef struct { Vec row[4]; } Table;
extern char data_ov012_021cc6dc[], data_ov012_021cc934[], data_ov012_021ccbc4[];
extern const Table data_ov012_021cc150;
extern void func_ov000_021aa4a0(int x);
extern void func_ov000_021aa4b4(int v);
extern void func_ov000_021aa4c4(int,int);
extern void func_ov000_021aa898(int a0,int a1,int a2);
extern void func_ov000_021aa9cc(int a0,int a1,int a2);
/* Original caller sets only r0 and r1, though the C definition takes four arguments. */
extern unsigned short func_ov002_021b3774();
extern int func_ov012_021c9da0(void *);
extern void func_ov000_021b3744(void *);
extern void func_ov000_021b3754(int,Vec,int);
void func_ov012_021c9e1c(void) {
    char *base = data_ov012_021cc6dc;
    Table table;
    Vec v;
    unsigned j;
    int i, offset;
    func_ov000_021aa4b4((int)data_ov012_021cc934);
    func_ov000_021aa4c4(0,0);
    func_ov000_021aa898(0,0,0xa000);
    func_ov000_021aa9cc(0,0,0);
    table = data_ov012_021cc150;
    func_ov000_021b3744(data_ov012_021ccbc4);
    for(i=0,offset=0;i<8;i++,offset+=0x1000) {
        for(j=0;j<4;j++) {
            v=table.row[j];
            v.y+=offset;
            func_ov000_021b3754(*(int *)(base+0x4e8),v,0x1000);
        }
    }
    func_ov002_021b3774(*(int *)(base+0x4e8),1);
    func_ov000_021aa4a0((int)func_ov012_021c9da0);
    func_ov000_021aa4b4((int)(base+0x3a0));
    func_ov000_021aa4c4(0,1);
    func_ov000_021aa898(0,0,0xa000);
    func_ov000_021aa9cc(0,0,0);
}



