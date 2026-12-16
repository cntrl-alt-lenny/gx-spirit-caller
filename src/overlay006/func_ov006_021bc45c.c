typedef struct { int key,val,pad; } Ent;
typedef struct { char pad[0x14]; int n; Ent ents[1]; } Obj;
typedef struct { int f0,f4,f8,fc,f10,f14,f18; signed char enabled[4]; unsigned flag:1; unsigned active:1; unsigned rest:30; } Slot;
typedef struct { short x,y,w,h; int kind,normal,selected; } Item;
typedef struct { Obj *obj; char pad[0x3c]; int mode; char pad44[0xc]; int player,selection; char pad58[0x20]; int f78; char pad7c[0x24]; Slot slots[5]; } Context;
extern Item data_ov006_021cce08[],data_ov006_021ccb88[],data_ov006_021cd088[],data_ov006_021cd308[],data_ov006_021cd808[],data_ov006_021cda88[],data_ov006_021cd588[];
extern char data_ov006_0224f448[],data_ov006_0225de70[];
extern struct { char pad[0x18]; int mode; } data_ov005_021b1d4c;
extern int func_02021660(Obj *,int,int);
extern void func_020216b0(void *,int,int);
extern int func_0202bbdc(int);
extern int func_020b3870(int,int);
extern unsigned short func_ov006_021b6d1c(char *,int,int,int);
extern int func_ov006_021b7ce0(int,int,int);
/* The existing void thunk declaration omits the return value consumed here. */
extern int func_ov006_021c6bdc(void *);
int func_ov006_021bc45c(Context *ctx,int a,int b,int c,int d) {
 Item *item;
 void *obj; int flags;
 Slot *slot=&ctx->slots[ctx->player];
 int x,y;
 int limit;
 Item *p0,*p1,*p2,*p3,*p5,*p6,*pd;
 int i;
 if(ctx->mode!=0) d=0;
 limit=ctx->player==4?3:4;
 p0=data_ov006_021cce08; p1=data_ov006_021ccb88; p2=data_ov006_021cd088; p3=data_ov006_021cd308; p5=data_ov006_021cd808; p6=data_ov006_021cda88; pd=data_ov006_021cd588;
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
   if(func_ov006_021c6bdc(data_ov006_0225de70)!=0 || i!=5) {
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
   if((data_ov005_021b1d4c.mode==1 && i==21) || (data_ov005_021b1d4c.mode==2 && i==19) || (data_ov005_021b1d4c.mode==3 && i==20)) style=item->selected;
   else style=item->normal;
  } else style=item->normal;
  if(i>=26 && i<=29 && flags!=0) {
   if(func_0202bbdc(func_ov006_021b6d1c(data_ov006_0224f448,ctx->player,slot->f8+(i-26),slot->flag))==0) style+=2;
  }
  disabled=0;
  switch(i) {
  case 7: {int v=func_ov006_021b7ce0((int)data_ov006_0224f448,ctx->player,1); if(ctx->f78!=0 && v<0) disabled=1; else disabled=0;} break;
  case 8: {int v=func_ov006_021b7ce0((int)data_ov006_0224f448,ctx->player,2); if(ctx->f78!=0 && v<0) disabled=1; else disabled=0;} break;
  case 9: {int v=func_ov006_021b7ce0((int)data_ov006_0224f448,ctx->player,3); if(ctx->f78!=0 && v<0) disabled=1; else disabled=0;} break;
  case 10: {int v=func_ov006_021b7ce0((int)data_ov006_0224f448,ctx->player,4); if(ctx->f78!=0 && v<0) disabled=1; else disabled=0;} break;
  case 11: {int v=func_ov006_021b7ce0((int)data_ov006_0224f448,ctx->player,5); if(ctx->f78!=0 && v<0) disabled=1; else disabled=0;} break;
  case 12: {int v=func_ov006_021b7ce0((int)data_ov006_0224f448,ctx->player,6); if(ctx->f78!=0 && v<0) disabled=1; else disabled=0;} break;
  case 13: {int v=func_ov006_021b7ce0((int)data_ov006_0224f448,ctx->player,0); if(ctx->f78!=0 && v<0) disabled=1; else disabled=0;} break;
  }
  if(ctx->mode==3 && i==1) disabled=1;
  if(ctx->player==4) {if(i!=0 && i!=5 && i!=2 && i!=3 && i!=4) {if(i<18 || i>21) disabled=1;}}
  if(disabled) flags|=4;
  obj=(void *)func_02021660(ctx->obj,5,i+43);
  x=item->x; y=item->y;
  if(slot->active && i==21) {int scale=ctx->player==4?39:71; y+=func_020b3870(slot->f8*scale,slot->f10-limit);}
  func_020216b0(obj,2,i); func_020216b0(obj,3,x); func_020216b0(obj,4,y);
  func_020216b0(obj,17,item->w); func_020216b0(obj,18,item->h); func_020216b0(obj,12,item->kind); func_020216b0(obj,13,style); func_020216b0(obj,0,flags);
 }
 return 1;
}
