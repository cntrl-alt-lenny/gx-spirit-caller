
/* Library functions, not named in this region yet. */
extern unsigned int func_02006160(void);
extern unsigned int func_02006178(void);
extern int func_0202bb00(int card);
extern int func_02034768(void);
typedef struct { int f0,f4,f8,fc,f10,f14,f18,f1c; unsigned flag:1; unsigned scroll:1; unsigned :30; } Slot;
typedef struct { int field_00; char pad04[0x3c]; int field_40,field_44,field_48,field_4c,field_50,field_54,field_58,field_5c; char pad60[0x14]; int field_74; } obj_021bbdc0_t;
typedef struct { int key,val,pad; } Ent;
typedef struct { char pad0[0x14]; int n; Ent ents[1]; } Obj;
typedef struct { Obj *obj; char pad[0x3c]; int mode,f44,selected,index,slot; char pad54[0x4c]; Slot slots[1]; } State;
struct Ov006Obj6a58 { int f_0,f_4,f_8; char pad_c[8]; int f_14,f_18; };
typedef struct { short x,y; int pad,value; } Layout;
typedef struct { int type; union { struct { int a,b; } pos; unsigned long long pair; } data; } Hit;
extern unsigned short data_02104acc[];
extern int data_02103fcc[];
typedef struct { int a,top,limit,d,row,f,drag; } Slider;
extern Slider gOv005_ScrollBar;
extern char data_ov006_0224f328[];
extern int data_ov006_0225de1c[],data_ov006_0225df48[];
extern char data_ov006_0225dfe0[];
extern int data_ov006_0225dd50[];
extern char data_ov006_0225ca3c[];
extern Layout data_ov006_021cc468[],data_ov006_021cc358[],data_ov006_021cbfd4[];
extern void func_020060f4(int *,int *);
extern unsigned int func_02006148(void),func_02006160(void),func_02006178(void);
extern int func_0202bacc(int),func_0202bb00(int);
extern int func_02034734(void),func_02034768(void);
extern int func_02036540(unsigned int,int);
extern int func_020371b8(int,int,int,int);
extern void Ov005_UpdateScrollBar(void *);
extern unsigned short func_ov006_021b6c1c(char *,int,int,int);
extern short func_ov006_021b6e18(char *,int,int,int);
extern int func_ov006_021b6e50(char *,int,unsigned short);
extern int func_ov006_021b7bac(int,int),func_ov006_021b7be0(int,int,int);
extern int func_ov006_021bb848(char *);
extern int func_ov006_021bbcb4(obj_021bbdc0_t *);
extern int func_ov006_021bbd70(State *);
extern void func_ov006_021bbfc0(void *),func_ov006_021bc350(void *,int,int,int,int);
extern void func_ov006_021bca88(void *,int,int),func_ov006_021bcdd0(void *,int,int);
extern int func_ov006_021bd5b0(char *,int),func_ov006_021bd5f4(char *,int,int);
extern int func_ov006_021bd6c0(void *,int),func_ov006_021bd7a0(void *);
extern int func_ov006_021bdbd0(char *),func_ov006_021bdcc8(char *);
extern int func_ov006_021be3c4(int *),func_ov006_021be44c(char *),func_ov006_021be48c(void *);
struct Object;
struct Obj;
extern int func_ov006_021be4ac(struct Object *),func_ov006_021be5e8(struct Obj *);
extern int func_ov006_021be76c(int *);
/* This caller passes self through to the timer calculation in 021be7e0. */
extern int func_ov006_021be7b8(char *self);
extern int func_ov006_021be83c(void *,int,int,int,int,Hit *);
extern int func_ov006_021bf348(int *);
extern void func_ov006_021bf4d8(void *),func_ov006_021bf738(void *),func_ov006_021c0b08(void *),func_ov006_021c0cbc(void *);
extern int func_ov006_021c154c(void *,int),func_ov006_021c1558(void *,int),func_ov006_021c156c(void *);
extern int func_ov006_021c694c(struct Ov006Obj6a58 *,int);
extern int func_ov006_021c6a20(void *),func_ov006_021c6a28(int *,int,int),func_ov006_021c6aa0(void *,int),func_ov006_021c6ab4(void *,int),func_ov006_021c6ac8(void *);
extern int func_ov006_021c7478(int *),func_ov006_021c7bfc(int *);
extern int func_ov006_021c7f5c(int,int,int);
extern int func_ov006_021c9df0(char *),func_ov006_021ca294(int *),func_ov006_021cab2c(char *);
extern int func_ov006_021cac28(int *,int,int,int,int,int);
typedef struct { int field0,field4; } pair_t;
extern int func_ov006_021cac98(void *),func_ov006_021cacb0(pair_t *,int,int);
#define F(o) (*(int *)(self+(o)))
typedef enum { FALSE,TRUE } Bool;
static inline Bool active(int *p) { return *p!=0; }
static inline Bool sameHit(Hit *x, Hit *y) {
 if(x->type==y->type) {
  if (x->data.pair==y->data.pair) return TRUE;
 }
 return FALSE;
}
int func_ov006_021ba264(char *self) {
 int keys=data_02104acc[0x2a];
 int repeat=data_02104acc[0x2b];
 int held=data_02104acc[0x2c];
 int refresh=0;
 int update=0;
 int redraw=0;
 Slider *slider=&gOv005_ScrollBar;
 char *cards=data_ov006_0224f328;
 int *menu=data_ov006_0225de1c;
 int *dialog=data_ov006_0225df48;
 char *drag=data_ov006_0225dfe0;
 int n,low,high,i,v,id;
 int x2,y2,x,y;
 Slot *slot;
 int width;
 Slot *current;
 int valid;
 Hit other,hit;
 Slot old;
 Layout *layout;
 F(0x54)=-1;
 if(F(0x40)==1 && F(0x74)) {
  n=func_ov006_021be7b8(self);
  if(n>=0 && n<=20 && n!=F(0x6c)) func_020371b8(0x8e,-1,0,1);
  F(0x6c)=n;
 }
 if(F(0x88)) {
  if(func_ov006_021bdcc8(self)) {
   func_ov006_021be4ac((struct Object *)self); func_ov006_021be5e8((struct Obj *)self); refresh=1; update=1;
  }
 } else if(active(menu)) {
  if(func_ov006_021c7478(menu)) {
   slot=(Slot *)(self+0xa0)+F(0x50);
   n=menu[0x1b]; v=menu[0x1d];
   if(n>=0) {
    switch(v) {
    case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 7: case 8: case 9: case 10: case 11: case 12:
     switch(n) {
     case 0: i=0; goto selectSlot;
     case 1: case 4: i=1; goto selectSlot;
     case 2: i=2; goto selectSlot;
     case 3: i=3;
     selectSlot:
      F(0x88)=1; F(0x8c)=i; F(0x90)=F(0x50);
      if(F(0x50)==4) F(0x90)=menu[0x1c];
      break;
     case 5:
      id=func_ov006_021bd5b0(self,F(0x50));
      id=func_ov006_021b6c1c(cards,F(0x50),id,slot->flag);
      F(0x88)=2; F(0x8c)=id; break;
     case 6: case 7:
      id=func_ov006_021bd5b0(self,F(0x50));
      id=func_ov006_021b6c1c(cards,F(0x50),id,slot->flag);
      F(0x88)=3; F(0x8c)=id; break;
     }
     break;
    case 13:
     i=func_ov006_021c7f5c((int)menu,1,n);
     if(i!=func_ov006_021b7bac((int)cards,F(0x50))) { F(0x88)=4; F(0x8c)=i; }
     break;
    case 14:
     i=func_ov006_021c7f5c((int)menu,2,n);
     if(i!=func_ov006_021b7be0((int)cards,F(0x50),0)) { F(0x88)=5; F(0x8c)=0; F(0x90)=i; }
     break;
    case 15:
     i=func_ov006_021c7f5c((int)menu,3,n);
     if(i!=func_ov006_021b7be0((int)cards,F(0x50),1)) { F(0x88)=5; F(0x8c)=1; F(0x90)=i; }
     break;
    case 16:
     i=func_ov006_021c7f5c((int)menu,4,n);
     if(i!=func_ov006_021b7be0((int)cards,F(0x50),2)) { F(0x88)=5; F(0x8c)=2; F(0x90)=i; }
     break;
    case 17:
     i=func_ov006_021c7f5c((int)menu,5,n);
     if(i!=func_ov006_021b7be0((int)cards,F(0x50),3)) { F(0x88)=5; F(0x8c)=3; F(0x90)=i; }
     break;
    case 18:
     i=func_ov006_021c7f5c((int)menu,6,n);
     if(i!=func_ov006_021b7be0((int)cards,F(0x50),4)) { F(0x88)=5; F(0x8c)=4; F(0x90)=i; }
     break;
    case 19:
     i=func_ov006_021c7f5c((int)menu,7,n);
     if(i!=func_ov006_021b7be0((int)cards,F(0x50),5)) { F(0x88)=5; F(0x8c)=5; F(0x90)=i; }
     break;
    case 20:
     i=func_ov006_021c7f5c((int)menu,8,n);
     if(i!=func_ov006_021b7be0((int)cards,F(0x50),6)) { F(0x88)=5; F(0x8c)=6; F(0x90)=i; }
     break;
    case 21: case 22: case 23: case 24: case 25: case 26: case 27: case 28: case 29:
     v=func_ov006_021b6e18(cards,F(0x50),n,slot->flag);
     if(func_ov006_021bd5f4(self,F(0x50),v)) refresh=1;
     break;
    }
   }
   if(refresh) { func_ov006_021be4ac((struct Object *)self); func_ov006_021be5e8((struct Obj *)self); update=1; }
   func_ov006_021c7bfc(menu);
  }
 } else if(active(dialog)) {
  if(func_ov006_021c9df0((char *)dialog)) {
   n=dialog[0x12]; v=dialog[0x13];
   switch(v) {
   case 18: case 21: case 23:
    if(n==0) { func_ov006_021ca294(dialog); F(0x44)=0; return 1; } break;
   case 20:
    func_ov006_021ca294(dialog); F(0x44)=2; return 1;
   }
   func_ov006_021ca294(dialog);
  }
 } else if(*(int *)(drag+8)) {
  if(func_ov006_021cab2c(drag)) {
   func_020060f4(&x2,&y2);
   func_ov006_021be83c(self,x2,y2,0,F(0x50)!=4,&other);
   if(other.type==1 && (v=other.data.pos.a)>=14 && v<=17) {
    F(0x88)=1; F(0x8c)=v-14; F(0x90)=F(0x58);
   } else if(other.type==4) { F(0x88)=1; F(0x8c)=F(0x50); F(0x90)=F(0x58); }
   func_ov006_021cac98(drag);
  }
 } else if(F(0x7c)) {
  if(func_02006178() || func_02006160()) {
   func_020060f4(&x,&y);
   slot=(Slot *)(self+0xa0)+F(0x50);
   if(slot->scroll) {
    i=slot->f8; Ov005_UpdateScrollBar(slider); slot->f8=slider->top; slot->f4=slider->row;
    if(slot->f8!=i) refresh=1;
    if(slider->drag) goto finishInput;
   }
   {
    if(func_ov006_021be83c(self,x,y,1,0,&hit)) {
     switch(hit.type) {
     case 1:
      i=hit.data.pos.a; F(0x54)=i;
      if(i>=0 && i<=13 && i!=0 && i!=5) {
       int n,high;
       Layout *layout;
       switch(F(0x40)) {
       case 0: case 3: layout=data_ov006_021cc468; high=12; break;
       case 2: layout=data_ov006_021cc358; high=11; break;
       default: layout=data_ov006_021cbfd4; high=3; break;
       }
       for(n=0;n<high;layout++,n++) if(layout->value==i) { F(0x4c)=n; break; }
       F(0x48)=0;
      }
      if(!slot->flag && hit.data.pos.a>=22 && hit.data.pos.a<=29) {
       if(hit.data.pos.a>=22 && hit.data.pos.a<=25) n=hit.data.pos.a-22; else n=hit.data.pos.a-26;
       if(n!=slot->f4) redraw=1;
       slot->f4=n; F(0x48)=1;
      }
      break;
     case 2:
      if(hit.data.pos.a!=slot->f0 || hit.data.pos.b!=slot->f4) redraw=1;
      slot->f0=hit.data.pos.a; slot->f4=hit.data.pos.b; F(0x48)=1;
      break;
     }
    }
    if(func_02006148()) { unsigned long long pair; F(0x94)=hit.type; pair=hit.data.pair; F(0x98)=(int)pair; F(0x9c)=(int)(pair>>32); }
    else if(func_02006160()) {
     if(sameHit(&hit,(Hit *)(self+0x94))) if(func_ov006_021bb848(self)) return 1;
    }
    if(func_02006148() && (unsigned)F(0x40)<=3) {
     if(hit.type==2 && F(0x50)!=4) {
      n=func_ov006_021bd5b0(self,F(0x50));
      if(n>=0) {
       unsigned short i=func_ov006_021b6c1c(cards,F(0x50),n,slot->flag);
       if(func_ov006_021b6e50(cards,F(0x50),i)>0) {
        func_02036540(0x38,0); func_020371b8(0x83,-1,0,1);
        func_ov006_021cacb0((pair_t *)drag,F(0x50),slot->flag);
        func_ov006_021cac28((int *)drag,x-16,y-16,slot->f0,slot->f4,i);
        F(0x58)=F(0x50);
       }
      }
     } else if(hit.type==3) {
      func_02036540(0x38,0); func_020371b8(0x83,-1,0,1);
      func_ov006_021cacb0((pair_t *)drag,F(0x50),1);
      func_ov006_021cac28((int *)drag,x-16,y-16,slot->f0,slot->f4,hit.data.pos.b);
      F(0x58)=hit.data.pos.a;
     }
    }
   }
  } else if((keys&1) && F(0x48)==0) {
   switch(F(0x40)) {
   case 0: case 3: layout=&data_ov006_021cc468[F(0x4c)]; break;
   case 2: layout=&data_ov006_021cc358[F(0x4c)]; break;
   default: layout=&data_ov006_021cbfd4[F(0x4c)]; break;
   }
   F(0x54)=layout->value;
   if(func_ov006_021bb848(self)) return 1;
   F(0x54)=-1;
  } else if((keys&1) && F(0x48)==1) {
   switch(F(0x40)) {
   case 0: case 1: case 2: case 3:
    refresh=func_ov006_021bd6c0(self,F(0x50));
    if(func_ov006_021bd7a0(self)) func_020371b8(0x46,-1,0,1);
    break;
   }
  } else if((keys&2) && F(0x50)==4) {
   func_020371b8(0x91,-1,0,1); F(0x50)=F(0x5c);
   func_ov006_021bbcb4((obj_021bbdc0_t *)self); func_ov006_021be4ac((struct Object *)self); func_ov006_021be5e8((struct Obj *)self);
   refresh=1; func_ov006_021c0b08(self); func_ov006_021bc350(self,0,1,0,0);
  } else if(keys&2) {
   switch(F(0x40)) {
   case 0: case 3:
    if(func_ov006_021be3c4((int *)self)) func_020371b8(0x46,-1,0,1); else func_020371b8(0x43,-1,0,1); break;
   case 1:
    if(func_ov006_021be44c(self)) func_020371b8(0x46,-1,0,1); else func_020371b8(0x43,-1,0,1); break;
   case 2: func_ov006_021be48c(self); func_020371b8(0x46,-1,0,1); break;
   default: func_020371b8(0x42,-1,0,1); F(0x44)=0; return 1;
   }
  } else if(keys&4) {
   func_020371b8(0x46,-1,0,1); func_ov006_021bdbd0(self); func_ov006_021be4ac((struct Object *)self); func_ov006_021be5e8((struct Obj *)self); refresh=1;
  } else if(keys&0x400) {
   func_020371b8(0x46,-1,0,1); F(0x48)=F(0x48)==0 ? 1:0;
  } else if((keys&0x300) && F(0x40)!=6 && F(0x50)!=4) {
   func_020371b8(0x56,-1,0,1);
   switch(F(0x40)) {
   case 0: case 3: case 5: low=0; high=3; break;
   case 1: low=1; high=2; break;
   case 2: low=0; high=1; break;
   case 6: low=0; high=low; break;
   default: low=1; high=3; break;
   }
   if(keys&0x200) { F(0x50)--; if(F(0x50)<low) F(0x50)=high; }
   else if(keys&0x100) { F(0x50)++; if(F(0x50)>high) F(0x50)=low; }
   func_ov006_021bbcb4((obj_021bbdc0_t *)self); func_ov006_021be4ac((struct Object *)self); func_ov006_021be5e8((struct Obj *)self);
   refresh=1; func_ov006_021c0b08(self);
   if(F(0x40)==5) func_ov006_021bf348((int *)self);
   func_ov006_021bc350(self,0,1,0,0);
  } else if((keys&0x300) && F(0x40)==6) {
   func_020371b8(0x46,-1,0,1);
   if(keys&0x200) func_ov006_021c6ab4(data_ov006_0225dd50,func_ov006_021c6ac8(data_ov006_0225dd50)==0);
   else if(keys&0x100) func_ov006_021c1558(data_ov006_0225ca3c,func_ov006_021c156c(data_ov006_0225ca3c)==0);
  } else if((repeat&0x30) && F(0x48)==0) {
   int low,high;
   func_020371b8(0x38,-1,0,1);
   if(F(0x50)==4) {
    if(F(0x40)==0 || F(0x40)==3) { low=1; high=3; } else { low=0; high=2; }
   } else {
    switch(F(0x40)) {
    case 0: low=0; high=11; break;
    case 2: low=0; high=10; break;
    case 3: low=1; high=11; break;
    default: low=0; high=2; break;
    }
   }
   if(repeat&0x20) { F(0x4c)--; if(F(0x4c)<low) F(0x4c)=high; }
   else if(repeat&0x10) { F(0x4c)++; if(F(0x4c)>high) F(0x4c)=low; }
  } else if((keys&0x80) && F(0x48)==0) {
   func_020371b8(0x46,-1,0,1); F(0x48)=1;
  } else if((held&0xf0) && F(0x48)==1) {
   Slot *slot=(Slot *)(self+0xa0)+F(0x50);
   int width;
   old=*slot;
   width=F(0x50)==4 ? 3:4;
   refresh=func_ov006_021bd6c0(self,F(0x50));
   if(held&0x40) {
    if(slot->scroll) {
     if(slot->f8!=0 || slot->f4!=0 || (keys&0x40)) {
      if(--slot->f4<0) {
       if(slot->f8==0) { slot->f8=slot->f10-width; slot->f4=width-1; }
       else { slot->f8--; slot->f4++; F(0x70)|=1; }
       refresh=1;
      }
     }
    } else if(--slot->f4<0) slot->f4=slot->f10==0 ? 0:slot->f10-1;
   } else if(held&0x80) {
    if(slot->scroll) {
     if(slot->f8<slot->f10-width || slot->f4!=width-1 || (keys&0x80)) {
      if(++slot->f4>=width) {
       if(slot->f8>=slot->f10-width) { slot->f8=0; slot->f4=0; }
       else { slot->f8++; slot->f4--; F(0x70)|=1<<(width-1); }
       refresh=1;
      }
     }
    } else { slot->f4++; if(slot->f4>=slot->f10) slot->f4=0; }
   } else if(slot->flag) {
    if(held&0x20) { if(--slot->f0<0) slot->f0=9; }
    else if(held&0x10) { slot->f0++; if(slot->f0>=10) slot->f0=0; }
   } else if(held&0x20) {
    if(!slot->scroll) slot->f4=0;
    else if(slot->f8==0) slot->f4=0;
    else { slot->f8-=width; if(slot->f8<0) slot->f8=0; refresh=1; }
   } else if(held&0x10) {
    if(!slot->scroll) slot->f4=slot->fc==0 ? 0:slot->f10-1;
    else if(slot->f8>=slot->f10-width) slot->f4=width-1;
    else { slot->f8+=width; refresh=1; if(slot->f8>=slot->f10-width) slot->f8=slot->f10-width; }
   }
   if(slot->f0!=old.f0 || slot->f4!=old.f4 || slot->f8!=old.f8) { func_020371b8(0x38,-1,0,1); redraw=1; }
  }
 }
finishInput:
 if(F(0x40)==1 && F(0x74) && func_ov006_021be7b8(self)==0) {
  if(!active(dialog) || dialog[0x13]!=20) {
   if(active(menu)) func_ov006_021c7bfc(menu);
   if(active(dialog)) func_ov006_021ca294(dialog);
   if(*(int *)(drag+8)) func_ov006_021cac98(drag);
   func_02036540(0x8e,0); func_020371b8(0x43,-1,0,1);
   F(0x88)=6; F(0x8c)=20; F(0x90)=0;
  }
 }
 if((unsigned)(F(0x40)-1)<=1 && func_02034734() && !func_02034768()) { F(0x44)=3; return 1; }
 current=(Slot *)(self+0xa0)+F(0x50);
 width=F(0x50)==4 ? 3:4;
 if(current->scroll) while(current->f10-current->f8<width) current->f8--;
 n=func_ov006_021bd5b0(self,F(0x50));
 if(n<0) id=0; else id=func_ov006_021b6c1c(cards,F(0x50),n,current->flag);
 valid=func_0202bacc(id);
 n=func_0202bb00(id);
 func_ov006_021c154c(data_ov006_0225ca3c,valid && n ? id:0);
 if(!func_ov006_021c6a20(data_ov006_0225dd50)) {
  func_ov006_021c694c((struct Ov006Obj6a58 *)data_ov006_0225dd50,1);
  if(F(0x40)==6) func_ov006_021c6aa0(data_ov006_0225dd50,valid==0);
 }
 if(F(0x40)==6 && (refresh || redraw)) func_ov006_021c6aa0(data_ov006_0225dd50,valid==0);
 func_ov006_021c6a28(data_ov006_0225dd50,id,0);
 if(current->scroll) { slider->top=current->f8; slider->limit=current->f10-width; slider->row=current->f4; }
 func_ov006_021be76c((int *)self); func_ov006_021bbd70((State *)self);
 func_ov006_021bc350(self,1,0,1,1);
 if(F(0x40)==1) func_ov006_021bca88(self,1,0);
 func_ov006_021bcdd0(self,1,1);
 if(refresh) { func_ov006_021bbfc0(self); func_ov006_021bf738(self); data_02103fcc[7]=1; }
 if(update) { func_ov006_021c0b08(self); func_ov006_021c0cbc(self); }
 if((refresh || redraw) && F(0x40)==6) func_ov006_021bf4d8(self);
 return 0;
}
