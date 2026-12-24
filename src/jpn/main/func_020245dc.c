struct Obj0200c65c; struct Obj0200c6ac; struct Obj0200c6fc; struct Obj0200c74c; struct Obj02026ed8; struct Obj02026f28;
typedef unsigned int u32;
typedef struct { int x,y,z; } Vec;
typedef struct { Vec v; short id; signed char mode; unsigned char flag:1; unsigned char rest:7; } State;
typedef struct { u32 a,b,c; } Entry;
typedef struct { int w[11]; } Config;
typedef struct { unsigned short b0:1,b1:1,b2:1,b3:1,b4:1,b5:1,b6:1,b7:1,b8:1,b9:1,b10:1,rest:5; } Flags;
typedef struct { unsigned int b0:1,b1:1,rest:30; } Busy;
typedef struct { char pad[0x60]; Busy busy; } Target;
typedef struct Obj { u32 *pc; int timer; char pad8[0x64]; int w6c,w70; void *w74; char pad78[0x2c]; Target *target; int a8; Vec pos,rot,scale,v3,v4,v5; State s0,s1,s2,s3,s4,s5; int w154,w158,w15c; unsigned short h160,h162,h164,h166,h168; Flags flags; } Obj;
typedef struct { int type,id,mode; } Query;
typedef struct { int w[8]; } Rec_0200bff4;
typedef struct Table_0200c23c Table_0200c23c;
typedef struct state_0200c558_t state_0200c558_t;
typedef struct Obj_0200c79c Obj_0200c79c;
typedef struct state_0200c824_t state_0200c824_t;
typedef struct { int resource; int pad; const char *name80; int padc; const char *name88; } Info;
extern int ScriptObject_ReadOperand(void *base, int mode, int val);
extern int ScriptObject_RunCommand(Obj *);
extern void *func_0202223c(int);
extern int func_020225f0(Entry **,State *,Vec *);
extern int func_020228b8(char *,State *,Vec *);
extern int func_02022d00(Query *);
typedef Obj Obj02025880;
typedef Obj Main;
typedef Obj MainObj;
extern int func_0202582c(Obj02025880 *);
extern int func_02025870(Obj *,Config *);
extern int func_020259bc(Obj *);
extern int func_02025eac(Obj *);
extern int func_02025f90(Obj *,Config *,int,int);
extern int func_0202649c(Main *);
extern int func_02026908(MainObj *,int,unsigned int,unsigned int);
extern int func_02026ae4(Main *,int,unsigned int,Info *);
extern int func_02026cfc(Obj *,int,unsigned int);
extern int func_02026de4(struct Obj *,int,int);
extern int func_02026e84(struct Obj02026ed8 *,int,int);
extern int func_02026ed4(struct Obj02026f28 *,int,int);
extern int func_02026f24(int *);
extern int func_0200bfd8(char *,int,int,Rec_0200bff4 *);
extern int func_0200c05c(void *,int,unsigned int,int);
extern int func_0200c220(Table_0200c23c *,int,int);
extern int func_0200c268(void *,int,unsigned int,int);
extern int func_0200c40c(Target *,int,int);
extern int func_0200c53c(state_0200c558_t *);
extern int func_0200c640(struct Obj0200c65c *,int,int);
extern int func_0200c690(struct Obj0200c6ac *,int,int);
extern int func_0200c6e0(struct Obj0200c6fc *,int,int);
extern int func_0200c730(struct Obj0200c74c *,int,int);
extern int func_0200c780(Obj_0200c79c *,int,unsigned int);
extern int func_0200c808(state_0200c824_t *,int,int);
typedef struct {
    int pad[2];
    struct {
        unsigned char id, pad1[3];
        unsigned short x, y;
        int pad8[5];
        int enabled;
    } rec;
} Settings;
extern Settings data_0219a80c;
extern int data_020c67ec[];
#define EVAL(w) ScriptObject_ReadOperand(o,((w)>>16)&255,(unsigned short)(w))
#define FIRST(w) ScriptObject_ReadOperand(o,((w)>>20)&15,(unsigned short)(w))
#define SECOND() ScriptObject_ReadOperand(o,(*o->pc>>16)&15,(unsigned short)o->pc[1])
int func_020245dc(Obj *o) {
    Settings *settings = &data_0219a80c;
    int stop=0;
    u32 *start=o->pc;
    u32 word;
    while (!stop && !ScriptObject_RunCommand(o)) {
        word=*o->pc;
        switch (word>>24) {
        case 0x40: {
            int n=EVAL(word);
            func_02025870(o,&((Config *)o->pc[1])[n]);
            o->pc+=2; break;
        }
        case 0x41: {
            int n=EVAL(word);
            int y=o->pc[3],x=o->pc[2];
            Config c=((Config *)o->pc[1])[n];
            if(x!=(int)0x80000000) c.w[5]+=x;
            if(y!=(int)0x80000000) c.w[6]+=y;
            func_02025870(o,&c);
            o->pc+=4; break;
        }
        case 0x42: {
            int n=EVAL(word);
            Config *c=(Config *)o->pc[1];
            func_02025f90(o,&c[n],-1,-1);
            o->pc+=2; break;
        }
        case 0x43: {
            int n=EVAL(word);
            Config *c=(Config *)o->pc[1];
            u32 v=o->pc[2];
            func_02025f90(o,&c[n],(short)v,(short)(v>>16));
            o->pc+=3; break;
        }
        case 0x44:
            if(o->flags.b2) {
                if(o->flags.b10) { Query q; q.type=0; q.id=(int)o; q.mode=3; func_02022d00(&q); }
                func_020259bc(o); o->pc++;
            } else {
                if(o->target && o->target->busy.b1) stop=1;
                else {func_0202649c(o);o->pc++;}
            }
            break;
        case 0x45: o->flags.b1=(unsigned short)EVAL(word); o->pc++; break;
        case 0x46: {
            Vec *pos = &o->pos;
            pos->x=(short)ScriptObject_ReadOperand(o,(word>>16)&255,(unsigned short)o->pc[1])<<4;
            pos->y=(short)ScriptObject_ReadOperand(o,(*o->pc>>16)&255,(unsigned short)(o->pc[1]>>16))<<4;
            pos->z=(short)ScriptObject_ReadOperand(o,(*o->pc>>16)&255,(unsigned short)o->pc[2])<<4;
            o->s0.v=*pos; o->pc+=3; break;
        }
        case 0x47: if(func_020225f0((Entry **)o,&o->s0,&o->pos))stop=1;break;
        case 0x48: if(func_020225f0((Entry **)o,&o->s1,&o->rot))stop=1;break;
        case 0x49: if(func_020225f0((Entry **)o,&o->s2,&o->scale))stop=1;break;
        case 0x4a: if(func_020225f0((Entry **)o,&o->s3,&o->v3))stop=1;break;
        case 0x4b: o->s4.mode=1; if(func_020225f0((Entry **)o,&o->s4,&o->v4))stop=1;break;
        case 0x4c: if(func_020225f0((Entry **)o,&o->s5,&o->v5))stop=1;break;
        case 0x4d: {
            int n=(short)FIRST(word);
            if(!o->flags.b2) {
                if(n>=0) { int v=(short)SECOND(); func_0200c40c(o->target,n,v); }
                else func_0200c53c((state_0200c558_t *)o->target);
            }
            o->pc+=2;break;
        }
        case 0x4e:
            switch((word>>16)&15) {
            case 0: o->w74=(void *)o->pc[1];o->pc+=2;break;
            case 1: {int n=FIRST(word);o->w74=((void **)o->pc[1])[n];o->pc+=2;break;}
            case 2: o->w74=func_0202223c(FIRST(word));o->pc++;break;
            }
            func_02025eac(o);break;
        case 0x4f: {int n=EVAL(word);o->w6c=((Config *)o->pc[1])[n].w[1];o->pc+=2;break;}
        case 0x50: {int n=EVAL(word);o->w70=((Config *)o->pc[1])[n].w[2];o->pc+=2;break;}
        case 0x51: o->flags.b3=(unsigned short)EVAL(word);o->pc++;break;
        case 0x52: o->flags.b4=(unsigned short)EVAL(word);o->pc++;break;
        case 0x53: o->flags.b5=(unsigned short)EVAL(word);o->pc++;break;
        case 0x54: o->flags.b6=(unsigned short)EVAL(word);o->pc++;break;
        case 0x55: o->flags.b7=(unsigned short)EVAL(word);o->pc++;break;
        case 0x56: o->flags.b8=(unsigned short)EVAL(word);o->h166=o->pc[1];o->pc+=2;break;
        case 0x57: {int n=(short)FIRST(word);int v=SECOND();func_02026de4(o,n,v);o->pc+=2;break;}
        case 0x58: o->flags.b9=(unsigned short)EVAL(word);o->pc++;break;
        case 0x59: {int n=(short)FIRST(word);int v=SECOND();func_0200c640((struct Obj0200c65c *)o->target,n,v);o->pc+=2;break;}
        case 0x5a: {int n=(short)FIRST(word);int v=SECOND();func_0200c690((struct Obj0200c6ac *)o->target,n,v);o->pc+=2;break;}
        case 0x5b: {int n=(short)FIRST(word);int v=SECOND();func_0200c6e0((struct Obj0200c6fc *)o->target,n,v);o->pc+=2;break;}
        case 0x5c: {int n=(short)FIRST(word);int v=SECOND();func_0200c730((struct Obj0200c74c *)o->target,n,v);o->pc+=2;break;}
        case 0x5d: {int n=(short)FIRST(word);int v=SECOND();func_0200c780((Obj_0200c79c *)o->target,n,v);o->pc+=2;break;}
        case 0x5e: {int n=EVAL(word);if(!o->flags.b2)func_0200c808((state_0200c824_t *)o->target,n,o->pc[1]);o->pc+=2;break;}
        case 0x5f: {int n=ScriptObject_ReadOperand(o,(word>>16)&15,(unsigned short)o->pc[1]);func_02026908(o,(unsigned short)*o->pc,(unsigned short)(o->pc[1]>>16),n);o->pc+=2;break;}
        case 0x60: {int n=ScriptObject_ReadOperand(o,(word>>16)&255,(unsigned short)o->pc[1]);u32 v=o->pc[1];func_02026ae4(o,v>>24,(v>>16)&255,(Info *)&((Config *)o->pc[2])[n]);o->pc+=3;break;}
        case 0x61: func_02026cfc(o,(signed char)(word>>8),word&255);o->pc++;break;
        case 0x62: {
            int n=EVAL(word);
            unsigned char *c=(unsigned char *)&((Config *)o->pc[1])[n];
            settings->rec.id=c[0x10];
            settings->rec.x=data_020c67ec[c[0x11]];
            settings->rec.y=data_020c67ec[c[0x12]];
            settings->rec.enabled=!(c[0x13]&1);
            o->pc+=2;break;
        }
        case 0x63: {int n=EVAL(word);if(!o->flags.b2)func_0200bfd8((char *)o->target,n,o->pc[1],(Rec_0200bff4 *)&settings->rec);o->pc+=2;break;}
        case 0x64: {int n=EVAL(word);if(!o->flags.b2)func_0200c220((Table_0200c23c *)o->target,n,o->pc[1]);o->pc+=2;break;}
        case 0x65: {int n=(short)FIRST(word);int v=SECOND();func_02026e84((struct Obj02026ed8 *)o,n,v);o->pc+=2;break;}
        case 0x66: {int n=(short)FIRST(word);int v=SECOND();func_02026ed4((struct Obj02026f28 *)o,n,v);o->pc+=2;break;}
        case 0x67: {int n=ScriptObject_ReadOperand(o,(word>>16)&255,(unsigned short)(o->pc[1]>>16));if(!o->flags.b2)func_0200c05c(o->target,n,o->pc[2],(unsigned short)o->pc[1]);o->pc+=3;break;}
        case 0x68: {int n=ScriptObject_ReadOperand(o,(word>>16)&255,(unsigned short)(o->pc[1]>>16));if(!o->flags.b2)func_0200c268(o->target,n,o->pc[2],(unsigned short)o->pc[1]);o->pc+=3;break;}
        case 0x69: {
            int v[3];
            v[0]=ScriptObject_ReadOperand(o,(word>>16)&255,(unsigned short)o->pc[1]);
            v[1]=ScriptObject_ReadOperand(o,(*o->pc>>16)&255,(unsigned short)(o->pc[1]>>16));
            v[2]=ScriptObject_ReadOperand(o,(*o->pc>>16)&255,(unsigned short)o->pc[2]);
            func_02026f24(v);o->pc+=3;break;
        }
        case 0x6a:
            o->h162=ScriptObject_ReadOperand(o,(word>>16)&255,(unsigned short)o->pc[1]);
            o->h164=ScriptObject_ReadOperand(o,(*o->pc>>16)&255,(unsigned short)(o->pc[1]>>16));
            o->pc+=2;break;
        case 0x6e: if(func_0202582c(o))stop=1;else o->pc++;break;
        }
        if(o->pc!=start)o->timer=0;
    }
    if(o->flags.b0) {
        if(o->s0.flag)func_020228b8((char *)o,&o->s0,&o->pos);
        if(o->s1.flag)func_020228b8((char *)o,&o->s1,&o->rot);
        if(o->s2.flag)func_020228b8((char *)o,&o->s2,&o->scale);
        if(o->s3.flag)func_020228b8((char *)o,&o->s3,&o->v3);
        if(o->s4.flag)func_020228b8((char *)o,&o->s4,&o->v4);
        if(o->s5.flag)func_020228b8((char *)o,&o->s5,&o->v5);
    }
    o->timer++;return 1;
}
