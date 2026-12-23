typedef struct { int scale; int mode; int unused[2]; void *entry; } Record;
typedef struct { unsigned int a,b; unsigned char pad8[0x14]; struct { unsigned int low8:8; unsigned int:24; }; unsigned char pad20[4]; struct { unsigned int:17; unsigned int mid4:4; unsigned int:11; }; } state_t;
extern char data_ov004_0220b2a0[];
extern state_t data_02102bb0;
extern void func_ov004_021c9fc4(Record *, int, int, int, int, int);
extern int func_ov004_021cea8c(void);
extern int func_ov004_021ce8d8(void);
extern void func_02001cec(state_t *, int, int);
extern int func_0208dd64(void);
extern void func_02094410(int, int, int);
extern char *func_0202c06c(int id);
extern int func_02005488(char *, int);
extern void func_02004f3c(int, char *, int, int, int, int);
void func_ov004_021cf2c8(void) {
    char *b = data_ov004_0220b2a0;
    int icon = func_ov004_021cea8c();
    int i, y;
    for (i=0,y=62;i<4;i++,y+=26) {
        int selected;
        if (*(int *)(b+0x234) != 0 && *(int *)(b+0x22c) == i) selected=1;
        else selected=0;
        func_ov004_021c9fc4((Record *)(b+0x5f90),2,46,y,2,selected+18);
    }
    if (*(int *)(b+0x54) != 4) {
        if (*(int *)(b+0x60) == 0) {
            int n=*(int *)(b+0x22c);
            int flags=*(int *)(b+0x224);
            if(n>=3)n=3;
            if(flags!=0) {
                if(flags & ~0x1b) func_ov004_021c9fc4((Record *)(b+0x5f90),2,14,n*26+62,2,22);
            } else func_ov004_021c9fc4((Record *)(b+0x5f90),2,14,n*26+64,2,24);
        }
        {
            int n=*(int *)(b+0x230);
            int flags=*(int *)(b+0x228);
            if(n>=3)n=3;
            if(flags!=0) {
                if(flags & ~0x1b) func_ov004_021c9fc4((Record *)(b+0x5f90),2,210,n*26+62,2,23);
            } else func_ov004_021c9fc4((Record *)(b+0x5f90),2,215,n*26+64,2,25);
        }
    }
    func_ov004_021c9fc4((Record *)(b+0x5f90),2,228,3,2,icon);
    if (*(int *)(b+0x238) != func_ov004_021ce8d8()) {
        char *text;
        int base;
        int x;
        *(int *)(b+0x238) = func_ov004_021ce8d8();
        func_02001cec(&data_02102bb0,20,12);
        base=func_0208dd64()+0xe20;
        func_02094410(0,base+0x2680,0x780);
        text=func_0202c06c(*(int *)(b+0x238)+229);
        x=(160-func_02005488(text,12))/2;
        if(x<=0)x=0;
        func_02004f3c((int)&data_02102bb0,text,base+0x1000,x+1,81,12);
    }
}

