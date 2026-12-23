typedef unsigned short u16;
typedef unsigned char u8;
typedef struct { unsigned unk; unsigned mode:3; unsigned rest:29; } Global;
typedef struct {
 int unk0, state; unsigned kind; int unkC, x, y, action, button, rows, scroll, unk28, scrollValue;
 char pad30[0x18]; signed char text[0x20]; signed char widths[0x20]; int done;
 char pad8c[0x340]; int page; u16 saved;
} State;
struct Ov005Rect { u16 x,y; u8 w,h; };
typedef struct { u16 x,y; u8 w,h; u16 f6,f8; } Touch;
typedef struct { char pad[0x52]; u16 active, pressed, repeat; } Input;
extern Input data_02104acc;
extern Global data_02104e6c;
extern int gOv005_ScrollBar[];
typedef struct { u16 v[5]; } RectData;
/* Four gradient colours, then the default rectangle at index 4.
 * The symbol itself is only 10 halfwords (see data_ov005_021b1460.c). The bound
 * of 14 is overstated: mwcc schedules the rectangle copy by the declared size,
 * and 10 gives a different load order. Nothing past index 8 is read here. */
extern const u16 data_ov005_021b1460[14];
extern Touch data_ov005_021b1944[];
extern Touch data_ov005_021b19a8, data_ov005_021b19b2, data_ov005_021b1976;
typedef struct { int state, hover, choice, height, offset, timer, flags; } Dialog;
extern Dialog data_ov005_021b214c;
extern int func_020371b8(int,int,int,int);
extern int Ov005_UpdateScrollBar(void *);
extern int Ov005_GetScrollThumbPosition(void *);
extern int func_ov005_021aedf4(int,struct Ov005Rect *);
extern void func_ov005_021aef88(State *);
extern int func_ov005_021af7e4(State *,unsigned);
extern int func_ov005_021af9c0(int *);
extern int func_ov005_021b0084(State *,unsigned);
extern int func_ov005_021b0550(State *,int);
/* The caller passes the dialog in r0 even though the callee ignores it. */
extern int func_ov005_021b0ef8(Dialog *);
extern int func_ov005_021b0f34(Dialog *);
extern int func_ov005_021b1280(Dialog *);
static inline void restore(State *s) {
 func_ov005_021af7e4(s,0);
 s->page=0; s->scroll=0;
 s->x=(int)s->saved/5;
 s->y=(int)s->saved%5;
 s->saved=0;
 func_ov005_021af9c0((int *)s);
 func_020371b8(0x56,-1,0,1);
}
int func_ov005_021ae49c(State *s) {
 int *slider=gOv005_ScrollBar;
 switch(s->state) {
 case 0:
  if(data_02104acc.active) {
   if(data_02104acc.repeat&0x80) {
    if(s->action==0) {
     if(s->y<5) { s->y++; func_020371b8(0x38,-1,0,1); }
     else if(s->scroll+6<s->rows) { s->scroll++; func_ov005_021af9c0((int *)s); func_020371b8(0x38,-1,0,1); }
     else if(data_02104acc.pressed) { s->action=1; s->button=s->x/2; if(s->button>=4)s->button=3; func_020371b8(0x38,-1,0,1); }
    }
   } else if(data_02104acc.repeat&0x40) {
    if(s->action==0) {
     if(s->y>0) { s->y--; func_020371b8(0x38,-1,0,1); }
     else if(s->scroll>0) {s->scroll--; func_ov005_021af9c0((int *)s); func_020371b8(0x38,-1,0,1);}
    } else {s->action=0;s->y=5;s->x=s->button*2;func_020371b8(0x38,-1,0,1);}
   } else if(data_02104acc.repeat&0x10) {
    if(s->action) { s->button++; if(s->button>=4)s->button=0; }
    else {s->x++;if(s->x>=10)s->x=0;}
    func_020371b8(0x38,-1,0,1);
   } else if(data_02104acc.repeat&0x20) {
    if(s->action) {s->button--;if(s->button<0)s->button=3;}
    else {s->x--;if(s->x<0)s->x=9;}
    func_020371b8(0x38,-1,0,1);
   } else if(data_02104acc.pressed&0x200) {
    if(s->page==3)s->page=0;
    s->page++;if(s->page>2)s->page=0;
    func_ov005_021af7e4(s,s->page);s->scroll=0;s->x=0;s->y=0;
    func_ov005_021af9c0((int *)s);func_020371b8(0x56,-1,0,1);
   } else if(data_02104acc.pressed&0x100) {
    if(s->page==3)s->page=0;
    s->page--;if(s->page<0)s->page=2;
    func_ov005_021af7e4(s,s->page);s->scroll=0;s->x=0;s->y=0;
    func_ov005_021af9c0((int *)s);func_020371b8(0x56,-1,0,1);
   } else if(data_02104acc.pressed&0x400) {
    s->action=1-s->action;func_020371b8(0x38,-1,0,1);
   } else if(data_02104acc.pressed&1) {
    if(s->action)return func_ov005_021b0084(s,s->button);
    func_ov005_021b0550(s,(s->scroll+s->y)*10+s->x);
   } else if(data_02104acc.pressed&2) {
    if(s->action) {s->action=0;func_020371b8(0x38,-1,0,1);}
    else if(s->page==3) {restore(s);}
    else if(s->text[0]) {func_ov005_021aef88(s);}
    else if((int)s->kind<3) {func_020371b8(0x42,-1,0,1);return 1;}
    else {func_020371b8(0x43,-1,0,1);}
   } else if(data_02104acc.pressed&8) {
    s->action=1;s->button=3;func_020371b8(0x38,-1,0,1);
   }
  } else {
   int row,col,yy,xx,i,j; Touch *t;
   RectData r;
   r=*(const RectData *)&data_ov005_021b1460[4];
   if(s->rows>6) {Ov005_UpdateScrollBar(slider);s->scroll=slider[1];s->scrollValue=Ov005_GetScrollThumbPosition(slider);}
   for(row=0,yy=26;row<6;row++,yy+=19) {
    for(col=0,xx=16;col<10;col++,xx+=21) {
     r.v[0]=xx;r.v[1]=yy;
     if(func_ov005_021aedf4((int)s,(struct Ov005Rect *)&r)) {
      func_ov005_021b0550(s,(s->scroll+row)*10+col);return 0;
     }
    }
   }
   for(i=0;i<4;i++) {
    if(func_ov005_021aedf4((int)s,(struct Ov005Rect *)&data_ov005_021b1944[i+6]))return func_ov005_021b0084(s,i);
   }
   if(data_02104e6c.mode==0 && s->page==3) {
    if(func_ov005_021aedf4((int)s,(struct Ov005Rect *)&data_ov005_021b19a8))restore(s);
    if(func_ov005_021aedf4((int)s,(struct Ov005Rect *)&data_ov005_021b19b2))restore(s);
   }
   for(j=0,t=data_ov005_021b1944;j<3;t++,j++) {
    if(func_ov005_021aedf4((int)s,(struct Ov005Rect *)t)) {
     int changed=0;
     if(data_02104e6c.mode==0) {
      switch(s->page) {
      case 0:case 3:if(j!=0){s->page=j;changed=1;}break;
      case 1:if(j!=1){s->page=j;changed=1;}break;
      case 2:if(j!=2){s->page=j;changed=1;}break;
      }
     } else if(s->page!=j){s->page=j;changed=1;}
     if(changed) {func_ov005_021af7e4(s,s->page);s->scroll=0;s->x=0;s->y=0;func_ov005_021af9c0((int *)s);func_020371b8(0x56,-1,0,1);}
    }
   }
   if(func_ov005_021aedf4((int)s,(struct Ov005Rect *)&data_ov005_021b1976) && (int)s->kind<3) {func_020371b8(0x42,-1,0,1);return 1;}
  }
  break;
 case 1:
  if(func_ov005_021b0f34(&data_ov005_021b214c))s->state=2;
  func_ov005_021b1280(&data_ov005_021b214c);
  break;
 case 2:
  if(func_ov005_021b0ef8(&data_ov005_021b214c)) {
   if(s->kind==4 && (data_ov005_021b214c.flags&15)==2) {if(1-data_ov005_021b214c.choice)return 1;}
   s->state=0;
  }
  break;
 }
 return 0;
}
