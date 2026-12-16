typedef struct { int key; int val; int pad; } Ent;
typedef struct { char pad0[0x14]; int n; Ent ents[1]; } Obj;
typedef struct {
    Obj *obj;
    char pad04[0x58];
    int col, row;
    int pad64;
    int flag;
    char pad6c[0x2c];
    int selected;
} State;
extern unsigned short data_02104bac[];
extern int data_ov006_0225e068[];
typedef struct { short x, y, col, row; short a,b; int c,d,e,f; } Entry;
extern Entry data_ov006_021cdf88[];
extern void func_02006110(int *, int *);
extern unsigned int func_02006164(void);
extern unsigned int func_0200617c(void);
extern unsigned int func_02006194(void);
extern int func_02037208(int,int,int,int);
extern int func_ov006_021c215c(void *);
extern int func_ov006_021c32ac(char *);
extern int func_ov006_021c3384(State *);
extern int func_ov006_021c34c0(int *);
extern int func_ov006_021c40b0(char *);
extern int func_ov006_021c4348(char *,int,int,int *);
extern int func_ov006_021c480c(char *);
extern int func_ov006_021c9efc(char *);
extern int func_ov006_021ca3a0(int *);

#define F(o) (*(int *)(self + (o)))
int func_ov006_021c1d74(char *self) {
    int *dialog = data_ov006_0225e068;
    unsigned short pressed = data_02104bac[42];
    unsigned short repeat = data_02104bac[43];
    int oldx, oldy;
    int x,y;
    union {
        int hit[3];
        struct { int kind; unsigned long long value; } result;
    } touch;
    F(0x98) = -1;
    oldx = F(0x5c); oldy = F(0x60);
    if (F(0x7c) != 0) {
        if (func_ov006_021c40b0(self)) {
            F(0x6c)=0; F(0x50)=0; return 1;
        }
    } else if ((dialog[0] ? 1 : 0) != 0) {
        if (func_ov006_021c9efc((char *)dialog)) {
            int a = dialog[18];
            int b = dialog[19];
            if (a == 0) {
                switch (b) {
                case 14: F(0x7c)=5; break;
                case 15: F(0x7c)=6; break;
                }
            }
            func_ov006_021ca3a0(dialog);
        }
    } else if (F(0x68) != 0) {
        if (func_02006194() || func_0200617c()) {
            func_02006110(&x,&y);
            func_ov006_021c4348(self,x,y,touch.hit);
            if (func_02006164()) {
                F(0x88)=touch.hit[0];
                {
                    unsigned long long value = touch.result.value;
                    F(0x8c) = (int)value;
                    F(0x90) = (int)(value >> 32);
                }
            } else if (func_0200617c()) {
                if (touch.hit[0] == 1) {
                    if ((unsigned int)(touch.hit[0] == F(0x88) && touch.result.value == *(unsigned long long *)(self + 0x8c)) > 0) {
                        if (touch.hit[1] == 0) {
                            func_02037208(0x42,-1,0,1);
                            F(0x6c)=0; F(0x50)=0; return 1;
                        } else {
                            if (func_ov006_021c215c(self)) return 1;
                        }
                    }
                }
            }
            if (touch.hit[0] == 1) {
                int index = touch.hit[1];
                F(0x98)=index;
                if (index >= 1 && index <= 7) {
                    Entry *e = &data_ov006_021cdf88[index];
                    F(0x5c)=e->col; F(0x60)=e->row;
                }
                if (!(F(0x5c)==oldx && F(0x60)==oldy)) {
                    func_02037208(0x38,-1,0,1);
                    func_ov006_021c480c(self);
                }
            }
        } else {
            if (pressed & 1) {
                if (func_ov006_021c215c(self)) return 1;
            } else if (pressed & 2) {
                func_02037208(0x42,-1,0,1);
                F(0x50)=0; F(0x6c)=0; return 1;
            } else if (repeat & 0xf0) {
                int dx=0,dy=0,extraX=0,extraY=0;
                if (repeat & 0x40) dy=-1;
                else if (repeat & 0x80) {
                    dy=1;
                    if (F(0x5c)==3 && F(0x60)==0) extraX=-1;
                } else if (repeat & 0x20) dx=-1;
                else if (repeat & 0x10) dx=1;
                do {
                    F(0x5c) += dx+extraX;
                    F(0x60) += dy+extraY;
                    extraX=0; extraY=0;
                    if (F(0x5c)<0) F(0x5c)=3;
                    else if (F(0x5c)>=4) F(0x5c)=0;
                    if (F(0x60)<0) F(0x60)=1;
                    else if (F(0x60)>=2) F(0x60)=0;
                } while (F(0x5c)<0 || F(0x5c)>=4 || F(0x60)<0 || F(0x60)>=2 || (F(0x5c)==3 && F(0x60)==1));
                if (!(F(0x5c)==oldx && F(0x60)==oldy)) {
                    func_02037208(0x38,-1,0,1);
                    func_ov006_021c480c(self);
                }
            }
        }
    }
    func_ov006_021c32ac(self);
    func_ov006_021c3384((State *)self);
    func_ov006_021c34c0((int *)self);
    return 0;
}
