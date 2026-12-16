typedef struct { int a,b,count; unsigned int enabled:1; unsigned int rest:31; } Record;
typedef union { unsigned long long pair; int values[2]; } HitData;
typedef struct {
    int pad[19];
    int timer, mode;
    unsigned int result;
    int kind, f5c, f60, index, enabled, f6c, f70;
    int changed, closing, pending, p80, p84;
    int hit0;
    HitData saved;
    int sum, hover;
    Record rec[2];
} State;
typedef State Ov006GuardS;
typedef State List;
extern unsigned short data_02104bac[];
extern int data_ov005_021b1d4c[];
extern char data_ov006_0224f448[];
extern int data_ov006_0225e068[];
extern short data_ov006_021cde2c[][2];
extern void func_02006110(int *,int *);
extern unsigned int func_02006164(void),func_0200617c(void),func_02006194(void);
extern int func_02037208(int,int,int,int);
extern int func_ov005_021aa4d0(int *);
extern int func_ov006_021b5fe4(char *base);
extern int func_ov006_021b6ad8(char *base,int sel,int n,int flag);
extern int func_ov006_021c2f34(State *);
extern int func_ov006_021c31d0(Ov006GuardS *self);
extern int func_ov006_021c34c0(int *self);
extern int func_ov006_021c358c(State *self);
extern int func_ov006_021c3714(State *,int,int,int);
extern int func_ov006_021c39f8(State *);
extern int func_ov006_021c3c78(State *,int);
extern int func_ov006_021c4028(char *self);
extern int func_ov006_021c40b0(State *);
extern int func_ov006_021c426c(char *self);
extern int func_ov006_021c43bc(char *self,int x,int y,int *out);
extern int func_ov006_021c4bd4(List *self);
extern int func_ov006_021c4cc4(State *);
extern int func_ov006_021c4ec4(char *a);
extern int func_ov006_021c9efc(char *self);
extern int func_ov006_021ca3a0(int *base);

typedef enum { FIRST, SECOND } Selection;

int func_ov006_021c2510(State *self) {
    int *scroll;
    int keys=data_02104bac[0x2a];
    int repeat=data_02104bac[0x2b];
    int refresh=0, redraw=0;
    scroll=data_ov005_021b1d4c;
    char *base=data_ov006_0224f448;
    int *dialog=data_ov006_0225e068;
    self->hover=-1;
    if(self->pending) {
        if(func_ov006_021c40b0(self)) {
            if(self->closing) { refresh=1; redraw=refresh; }
            else return 1;
        }
    } else if(self->closing) {
        if(++self->timer>=50) return 1;
    } else if((dialog[0]?1:0)!=0) {
        if(func_ov006_021c9efc((char *)dialog)) {
            int status=dialog[18], choice=dialog[19];
            if(status==0) {
                switch(choice) {
                case 6: case 7: self->pending=1; break;
                case 9: self->pending=2; break;
                case 10: self->pending=3; break;
                case 11: self->pending=4; break;
                case 13:
                    self->mode=5; self->changed=1;
                    func_ov006_021b5fe4(base);
                    func_ov006_021ca3a0(dialog);
                    return 1;
                }
            }
            func_ov006_021ca3a0(dialog);
        }
    } else if(self->enabled) {
        if(func_02006194() || func_0200617c()) {
            int x,y;
            union { int hit[3]; struct { int type; HitData data; } fields; } touch;
            Record *rec;
            int type, same;

            func_02006110(&x,&y);
            rec=&self->rec[self->index];
            if(rec->enabled) {
                int previous=rec->b;
                func_ov005_021aa4d0(scroll);
                rec->b=scroll[1]; rec->a=scroll[4];
                if(rec->b!=previous) refresh=1;
                if(scroll[6]) goto update;
            }
            {
                func_ov006_021c43bc((char *)self,x,y,touch.hit);
                if(func_02006164()) {
                    self->hit0=touch.hit[0];
                    self->saved=touch.fields.data;
                    self->sum=self->rec[self->index].b+self->rec[self->index].a;
                } else if(func_0200617c()) {
                    same=0;
                    type=touch.hit[0];
                    if(type==self->hit0) {
                        if(touch.fields.data.pair==self->saved.pair) same=1;
                    }
                    if(same) {
                        if(type==1) {
                            switch(touch.hit[1]) {
                            case 0: {
                                if((unsigned)(self->kind-4)<=1) { self->mode=5; self->changed=1; }
                                else if(self->kind==6) {
                                    func_02037208(0x46,-1,0,1);
                                    self->pending=7; self->p80=13; self->p84=0;
                                    goto update;
                                }
                                {
                                    func_02037208(0x42,-1,0,1);
                                    func_ov006_021b5fe4(base); return 1;
                                }
                            } break;
                            case 1: {
                                Selection sel;
                                sel = !self->index ? FIRST : SECOND;
                                if(func_ov006_021b6ad8(base,sel,self->rec[self->index].b+self->rec[self->index].a,0)) {
                                    func_02037208(0x3a,-1,0,1);
                                    func_ov006_021b5fe4(base);
                                    self->mode=3;
                                    sel = !self->index ? FIRST : SECOND;
                                    self->result=(unsigned short)(self->rec[self->index].b+self->rec[self->index].a)|((unsigned short)sel<<16);
                                    self->changed=1; return 1;
                                } else func_02037208(0x43,-1,0,1);
                            } break;
                            }
                        } else if(type==2) {
                            if(self->sum==self->rec[self->index].b+self->rec[self->index].a) {
                                if(func_ov006_021c2f34(self)) { func_ov006_021b5fe4(base); return 1; }
                            }
                        } else if(type==3) {
                            int old=self->index;
                            self->index=touch.hit[1];
                            if(self->index!=old) {
                                func_02037208(0x56,-1,0,1);
                                func_ov006_021c31d0(self);
                                func_ov006_021c3714(self,0,1,0);
                                func_ov006_021c4ec4((char *)self);
                                func_ov006_021c426c((char *)self);
                                refresh=1; redraw=refresh;
                            }
                        }
                    }
                }
                {
                    switch(touch.hit[0]) {
                    case 1: self->hover=touch.hit[1]; break;
                    case 2:
                        if(touch.hit[1]!=rec->a) { func_02037208(0x38,-1,0,1); redraw=1; }
                        rec->a=touch.hit[1]; break;
                    }
                }
            }
        } else if(keys&1) {
            if(func_ov006_021c2f34(self)) { func_ov006_021b5fe4(base); return 1; }
        } else if(keys&2) {
            if((unsigned)(self->kind-4)<=1) { self->mode=5; self->changed=1; }
            else if(self->kind==6) {
                func_02037208(0x46,-1,0,1);
                self->pending=7; self->p80=13; self->p84=0;
                goto update;
            }
            {
                func_02037208(0x42,-1,0,1);
                func_ov006_021b5fe4(base); return 1;
            }
        } else if(keys&0x400) {
            Selection sel;
            sel = !self->index ? FIRST : SECOND;
            if(func_ov006_021b6ad8(base,sel,self->rec[self->index].b+self->rec[self->index].a,0)) {
                func_02037208(0x3a,-1,0,1);
                func_ov006_021b5fe4(base);
                self->mode=3;
                sel = !self->index ? FIRST : SECOND;
                self->result=(unsigned short)(self->rec[self->index].b+self->rec[self->index].a)|((unsigned short)sel<<16);
                self->changed=1; return 1;
            } else func_02037208(0x43,-1,0,1);
        } else if(keys&0x300) {
            int count=(data_ov006_021cde2c[self->kind][0]==2)?2:1;
            int old=self->index;
            if(keys&0x200) { if(--self->index<0) self->index=count-1; }
            else { if(++self->index>=count) self->index=0; }
            if(self->index!=old) {
                func_02037208(0x56,-1,0,1);
                func_ov006_021c31d0(self);
                func_ov006_021c3714(self,0,1,0);
                func_ov006_021c4ec4((char *)self);
                func_ov006_021c426c((char *)self);
                refresh=1; redraw=refresh;
            }
        } else if(repeat&0xf0) {
            Record *rec=&self->rec[self->index];
            Record old=*rec;
            refresh=func_ov006_021c4028((char *)self);
            if(repeat&0x40) {
                if(rec->enabled) {
                    if(rec->b!=0 || rec->a!=0 || (keys&0x40)) {
                        if(--rec->a<0) {
                            if(rec->b==0) { rec->b=rec->count-6; rec->a=5; }
                            else { --rec->b; ++rec->a; }
                            refresh=1;
                        }
                    }
                } else {
                    if(--rec->a<0) rec->a=rec->count==0?0:rec->count-1;
                }
            } else if(repeat&0x80) {
                if(rec->enabled) {
                    if(rec->b<rec->count-6 || rec->a!=5 || (keys&0x80)) {
                        if(++rec->a>=6) {
                            if(rec->b>=rec->count-6) {rec->b=0;rec->a=0;}
                            else { ++rec->b; --rec->a; }
                            refresh=1;
                        }
                    }
                } else { if(++rec->a>=rec->count) rec->a=0; }
            } else if(repeat&0x20) {
                if(!rec->enabled) rec->a=0;
                else if(rec->b==0) rec->a=0;
                else { if((rec->b-=6)<0) rec->b=0; refresh=1; }
            } else if(repeat&0x10) {
                if(!rec->enabled) rec->a=rec->count==0?0:rec->count-1;
                else if(rec->b>=rec->count-6) rec->a=5;
                else { rec->b+=6; refresh=1; if(rec->b>=rec->count-6) rec->b=rec->count-6; }
            }
            if(rec->a!=old.a || rec->b!=old.b) {func_02037208(0x38,-1,0,1); redraw=1;}
        }
    }
update:
    {
        Record *rec=&self->rec[self->index];
        if(rec->enabled) { scroll[1]=rec->b; scroll[2]=rec->count-6; scroll[4]=rec->a; }
    }
    func_ov006_021c358c(self);
    func_ov006_021c3714(self,1,0,1);
    func_ov006_021c39f8(self);
    func_ov006_021c34c0((int *)self);
    if(refresh) func_ov006_021c4bd4(self);
    if(redraw) {func_ov006_021c4cc4(self);func_ov006_021c3c78(self,1);}
    return 0;
}
