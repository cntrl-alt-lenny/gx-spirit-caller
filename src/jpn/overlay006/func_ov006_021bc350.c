typedef struct { int key,val,pad; } Ent;
typedef struct { char pad[0x14]; int n; Ent ents[1]; } Obj;
typedef struct { int f0,f4,f8,fc,f10,f14,f18; signed char enabled[4]; unsigned flag:1; unsigned active:1; unsigned rest:30; } Slot;
typedef struct { short x,y,w,h; int kind,normal,selected; } Item;
typedef struct { Obj *obj; char pad[0x3c]; int mode; char pad44[0xc]; int player,selection; char pad58[0x20]; int f78; char pad7c[0x24]; Slot slots[5]; } Context;
extern Item data_ov006_021ccce8[],data_ov006_021cca68[],data_ov006_021ccf68[],data_ov006_021cd1e8[],data_ov006_021cd6e8[],data_ov006_021cd968[],data_ov006_021cd468[];
extern char data_ov006_0224f328[],data_ov006_0225dd50[];
extern struct { char pad[0x18]; int mode; } gOv005_ScrollBar;
extern int func_0202160c(Obj *,int,int);
extern void func_0202165c(void *,int,int);
extern int func_0202bb88(int);
extern unsigned short func_ov006_021b6c1c(char *,int,int,int);
extern int func_ov006_021b7be0(int,int,int);
/* The existing void thunk declaration omits the return value consumed here. */
extern int func_ov006_021c6ad0(void *);
int func_ov006_021bc350(Context *ctx,int a,int b,int c,int d) {
 Item *item;
 void *obj; int flags;
 Slot *slot=&ctx->slots[ctx->player];
 int x,y;
 int limit;
 Item *p0,*p1,*p2,*p3,*p5,*p6,*pd;
 int i;
 if(ctx->mode!=0) d=0;
 limit=ctx->player==4?3:4;
 p0=data_ov006_021ccce8; p1=data_ov006_021cca68; p2=data_ov006_021ccf68; p3=data_ov006_021cd1e8; p5=data_ov006_021cd6e8; p6=data_ov006_021cd968; pd=data_ov006_021cd468;
 for(i=0;i<32;i++,p0++,p1++,p2++,p3++,p5++,p6++,pd++) {
  int style,disabled;
  if(i>=0 && i<=13) {
   if(!a) continue;
   switch(ctx->mode) { case 0: case 3: break; case 2: if(i!=1) break; else continue; default: if(i==1) continue; if(i<6 || i>13) break; else continue; }
  } else if(i>=14 && i<=17) {
   if(!b) continue;
   switch(ctx->mode) {case 0: case 3: case 5: break; case 1: if(i==14 || i==17) continue; break; case 2: if(i==16 || i==17) continue; break; case 6: continue; default: if(i!=14) break; else continue;}
  } else if(i>=18 && i<=21) { if(c) {} else continue; }
  else if(i>=22 && i<=29) { if(d) {} else continue; }
  else if(i>=30 && i<=31) { if(!a) continue; if(ctx->mode!=6) continue; }
  switch(ctx->mode) {case 0: case 3: if(ctx->player==4) item=p0; else item=p1; break; case 1:item=p2;break;case 2:item=p3;break;case 5:item=p5;break;case 6:item=p6;break;default:item=pd;break;}
  flags=0;
  if(slot->active || i<18 || i>21 || i==18) {
   if(func_ov006_021c6ad0(data_ov006_0225dd50)!=0 || i!=5) {
    flags=0x1c1;
    if(i==ctx->player+14) flags|=2;
   }
  }
  if(i>=22 && i<=29) {
   if(slot->flag) flags=0;
   else if(ctx->player==4) flags=0;
   else { int index,check;
    if(i>=22 && i<=25) { index=i-22; check=1; } else {index=i-26;check=0;}
    if(index>=slot->f10-slot->f8) flags=0;
    else if(check) {if(slot->enabled[index]==0) flags=0;}
   }
  }
  if(i==ctx->selection) style=item->selected;
  else if(slot->active) {
   if((gOv005_ScrollBar.mode==1 && i==21) || (gOv005_ScrollBar.mode==2 && i==19) || (gOv005_ScrollBar.mode==3 && i==20)) style=item->selected;
   else style=item->normal;
  } else style=item->normal;
  if(i>=26 && i<=29 && flags!=0) {
   if(func_0202bb88(func_ov006_021b6c1c(data_ov006_0224f328,ctx->player,slot->f8+(i-26),slot->flag))==0) style+=2;
  }
  disabled=0;
  switch(i) {
  case 7: {int v=func_ov006_021b7be0((int)data_ov006_0224f328,ctx->player,1); if(ctx->f78!=0 && v<0) disabled=1; else disabled=0;} break;
  case 8: {int v=func_ov006_021b7be0((int)data_ov006_0224f328,ctx->player,2); if(ctx->f78!=0 && v<0) disabled=1; else disabled=0;} break;
  case 9: {int v=func_ov006_021b7be0((int)data_ov006_0224f328,ctx->player,3); if(ctx->f78!=0 && v<0) disabled=1; else disabled=0;} break;
  case 10: {int v=func_ov006_021b7be0((int)data_ov006_0224f328,ctx->player,4); if(ctx->f78!=0 && v<0) disabled=1; else disabled=0;} break;
  case 11: {int v=func_ov006_021b7be0((int)data_ov006_0224f328,ctx->player,5); if(ctx->f78!=0 && v<0) disabled=1; else disabled=0;} break;
  case 12: {int v=func_ov006_021b7be0((int)data_ov006_0224f328,ctx->player,6); if(ctx->f78!=0 && v<0) disabled=1; else disabled=0;} break;
  case 13: {int v=func_ov006_021b7be0((int)data_ov006_0224f328,ctx->player,0); if(ctx->f78!=0 && v<0) disabled=1; else disabled=0;} break;
  }
  if(ctx->mode==3 && i==1) disabled=1;
  if(ctx->player==4) {if(i!=0 && i!=5 && i!=2 && i!=3 && i!=4) {if(i<18 || i>21) disabled=1;}}
  if(disabled) flags|=4;
  obj=(void *)func_0202160c(ctx->obj,5,i+43);
  x=item->x; y=item->y;
  if(slot->active && i==21) {int scale=ctx->player==4?39:71; y+=slot->f8*scale / (slot->f10-limit);}
  func_0202165c(obj,2,i); func_0202165c(obj,3,x); func_0202165c(obj,4,y);
  func_0202165c(obj,17,item->w); func_0202165c(obj,18,item->h); func_0202165c(obj,12,item->kind); func_0202165c(obj,13,style); func_0202165c(obj,0,flags);
 }
 return 1;
}
