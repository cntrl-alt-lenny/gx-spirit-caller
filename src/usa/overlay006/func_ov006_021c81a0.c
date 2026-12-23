typedef struct { unsigned int a,b; char p8[20]; unsigned int low8:8; unsigned int :24; char p20[4]; unsigned int :17; unsigned int mid4:4; unsigned int :11; char tail[12]; } state_t;
typedef state_t obj_t;
typedef struct {unsigned int f_0,f_4;} Dims02001e94;
typedef struct {char pad[36]; unsigned int f24;} Arg_02005240;
typedef struct { void *resource; int unk4,minus_one,x; short y,unk12; unsigned short mode:4; unsigned short rest:12; char pad16[6]; unsigned int a:8; unsigned int b:8; char pad20[8]; } Obj;
typedef struct {int unk0; unsigned int mode:3; unsigned int rest:29;} State;
typedef struct {int a,b,c; short *values; int e;} Entry;
extern State data_02104e6c;
extern Entry data_ov006_021ce530[],data_ov006_021ce788[];
extern signed char data_ov006_021cea2c[],data_ov006_021ce9f0[],data_ov006_021cea0c[],data_ov006_021ce9e4[],data_ov006_021ce9e0[];
extern short data_ov006_021ce384[];
extern char data_ov006_0224f328[],data_ov006_021cea94[];
extern int data_ov006_0225e018[];
extern void func_02001cb0(obj_t *p,unsigned int a,unsigned int b);
extern void func_02001cec(state_t *p,int a,int b);
extern void func_02001e74(Dims02001e94 *p,unsigned short *dst,int val,int shift);
extern void func_02005224(Arg_02005240 *a0,char *a1,int a2,int a3,int a4,int a5);
extern void *func_02006bf0(void *p,int a,int b);
extern void Task_Invoke(void *p);
extern int func_0201d428(Obj *o);
extern int func_0201e564(Obj *o);
extern int func_0208dd64(void);
extern int func_0208dfb8(void);
extern void func_02094410(int value,int dest,int size);
extern short func_ov006_021b6e18(char *base,int r,int c,int alt);
extern int func_ov006_021b9b98(int unused,int key);
extern int func_ov006_021c7f5c(int unused0,int kind,int key);
extern int func_ov006_021cafcc(int *dst,int *src,int v);
extern int func_ov006_021cb040(void *obj,int value);
extern int func_ov006_021cb04c(int *p,int bank,int ch,int x,int y);
typedef struct {
    int unused;
    int text[16];
    int tile, palette, row, alt;
    char pad54[0x20];
    int kind, cols, rows;
    char pad80[0x10];
    int x, y, dx, dy;
    char pada0[0xc];
    short result[];
} Menu;

int func_ov006_021c81a0(Menu *p) {
    int *renderer;
    int pixels;
    Entry *entry;
    int row,index,col,ch,y,x,found,value;
    int ym,yp,py,xm,px;
    char text[4];
    Obj desc;
    void *resource;
    unsigned short *reg=(volatile unsigned short *)0x0400100c;
    *reg &= ~3;
    *reg = (*reg & 0x43) | 0x410;
    func_02094410(0,func_0208dfb8(),0x640);
    func_02001cec((state_t *)p->text,0x20,0x19);
    func_02001e74((Dims02001e94 *)p->text,(unsigned short *)func_0208dfb8(),p->tile,p->palette);
    renderer=data_ov006_0225e018;
    pixels=func_0208dd64()+(p->tile<<5);
    func_02094410(0,pixels,0x6400);
    if(data_02104e6c.mode==0)
        entry=&data_ov006_021ce530[p->kind];
    else
        entry=&data_ov006_021ce788[p->kind];
    switch(p->kind) {
    case 21:
        for(row=0;row<p->rows;row++) {
            for(col=0;col<p->cols;col++) {
                index=p->cols*row+col;
                if(data_02104e6c.mode==0) {
                    text[2]=0;
                    text[0]=data_ov006_021cea2c[index*2];
                    text[1]=data_ov006_021cea2c[index*2+1];
                    ch=func_ov006_021b9b98((int)data_ov006_0224f328,(unsigned short)((unsigned char)text[1]|((unsigned char)text[0]<<8)));
                    x=3-(p->x+p->dx);
                    y=4-(p->y+p->dy);
                } else {
                    text[1]=0;
                    text[0]=data_ov006_021ce9f0[index];
                    ch=func_ov006_021b9b98((int)data_ov006_0224f328,text[0]);
                    x=6-(p->x+p->dx);
                    y=4-(p->y+p->dy);
                }
                value=-1;
                found=0;
                if(ch>=0) {
                    value=func_ov006_021b6e18(data_ov006_0224f328,p->row,ch,p->alt);
                    found=value>=0;
                }
                p->result[index]=value;
                func_02001cb0((obj_t *)p->text,1,1);
                py=y+row*20;
                ym=py-1;
                px=x+col*20;
                xm=px-1;
                func_02005224((Arg_02005240 *)p->text,text,pixels,xm,ym,12);
                func_02005224((Arg_02005240 *)p->text,text,pixels,px,ym,12);
                func_02005224((Arg_02005240 *)p->text,text,pixels,px+1,ym,12);
                func_02005224((Arg_02005240 *)p->text,text,pixels,xm,py,12);
                func_02005224((Arg_02005240 *)p->text,text,pixels,px+1,py,12);
                yp=py+1;
                func_02005224((Arg_02005240 *)p->text,text,pixels,xm,yp,12);
                func_02005224((Arg_02005240 *)p->text,text,pixels,px,yp,12);
                func_02005224((Arg_02005240 *)p->text,text,pixels,px+1,yp,12);
                func_02001cb0((obj_t *)p->text,found?15:3,1);
                func_02005224((Arg_02005240 *)p->text,text,pixels,px,py,12);
            }
        }
        func_02001cb0((obj_t *)p->text,15,1);
        break;
    case 23:
        func_ov006_021cafcc(renderer,p->text,pixels);
        for(row=0;row<p->rows;row++) {
            for(col=0;col<p->cols;col++) {
                int number,divisor,digit,digitX,digitY;
                index=p->cols*row+col;
                ch=data_ov006_021cea0c[index];
                x=1-(p->x+p->dx);
                y=6-(p->y+p->dy);
                value=-1; found=0;
                if(ch>=0) {
                    value=func_ov006_021b6e18(data_ov006_0224f328,p->row,ch,p->alt);
                    found=value>=0;
                }
                p->result[index]=value;
                if(ch>=0) {
                    func_ov006_021cb040(renderer,found?15:3);
                    number=data_ov006_021ce384[index];
                    if(number<0) {
                        func_ov006_021cb04c(renderer,2,13,x+col*20+12,y+row*20);
                    } else {
                        digitX=x+col*20; digitY=y+row*20;
                        divisor=1000;
                        for(digit=0;digit<4;digit++) {
                            if(number>=divisor || (number==0 && divisor==1)) {
                                func_ov006_021cb04c(renderer,2,number % (divisor*10) / divisor,digitX,digitY);
                            }
                            divisor/=10;
                            digitX+=4;
                        }
                    }
                }
            }
        }
        func_ov006_021cb040(renderer,15);
        break;
    case 24:
        func_ov006_021cafcc(renderer,p->text,pixels);
        for(row=0;row<p->rows;row++) {
            for(col=0;col<p->cols;col++) {
                index=p->cols*row+col;
                ch=data_ov006_021ce9e4[index];
                x=10-(p->x+p->dx);
                y=9-(p->y+p->dy);
                value=-1; found=0;
                if(ch>=0) {
                    value=func_ov006_021b6e18(data_ov006_0224f328,p->row,ch,p->alt);
                    found=value>=0;
                }
                p->result[index]=value;
                func_ov006_021cb040(renderer,found?15:3);
                func_ov006_021cb04c(renderer,0,ch,x+col*20,y+row*20);
            }
        }
        func_ov006_021cb040(renderer,15);
        break;
    case 22: case 25: case 26: case 27: case 28: case 29:
        for(row=0;row<p->rows;row++) {
            for(col=0;col<p->cols;col++) {
                index=p->cols*row+col;
                switch(p->kind) {
                case 22: ch=func_ov006_021c7f5c((int)p,3,entry->values[index]); break;
                case 25: ch=func_ov006_021c7f5c((int)p,5,entry->values[index]); break;
                case 26: ch=func_ov006_021c7f5c((int)p,6,entry->values[index]); break;
                case 27: ch=func_ov006_021c7f5c((int)p,7,entry->values[index]); break;
                case 28: ch=func_ov006_021c7f5c((int)p,9,entry->values[index]); break;
                case 29: ch=data_ov006_021ce9e0[index]; break;
                }
                value=-1;
                if(ch>=0) value=func_ov006_021b6e18(data_ov006_0224f328,p->row,ch,p->alt);
                p->result[index]=value;
            }
        }
        break;
    }
    resource=func_02006bf0(data_ov006_021cea94,4,0);
    func_0201d428(&desc);
    desc.resource=resource;
    desc.mode=7;
    desc.minus_one=-1;
    desc.x=-1;
    desc.y=p->palette<<5;
    func_0201e564(&desc);
    Task_Invoke(resource);
    return 1;
}
