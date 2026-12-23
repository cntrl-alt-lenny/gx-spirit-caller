typedef struct {
 int f0,f4,f8,fc,f10,p14,p18;
 signed char enabled[4];
 unsigned flag:1;
 unsigned :31;
} Slot;
typedef struct { short x,y; } Point;
typedef struct { short x0,y0,x1,y1; int id; } Hit;
extern char data_ov006_0224f448[],data_ov006_0225de70[];
extern Point data_ov006_021cc03c[],data_ov006_021cc050[],data_ov006_021cc064[],data_ov006_021cc078[];
typedef struct { short x0,y0,x1,y1; } Rect;
Rect data_ov006_021cc034 = {0,30,255,165};
extern Hit data_ov006_021cc2c8[],data_ov006_021cca50[],data_ov006_021cc164[],data_ov006_021cc618[],data_ov006_021cc334[],data_ov006_021cc1b8[],data_ov006_021cc268[];
extern int func_ov006_021bd6bc(char *obj,int sel);
extern unsigned short func_ov006_021b6d1c(char *p,int sel,int idx,int flag);
extern int func_ov006_021b6f50(char *base,int kind,unsigned short val);
/* The existing void thunk prototype cannot express the tested r0 return in this caller. */
extern int func_ov006_021c6bdc(void *p);
int func_ov006_021be948(char *self,int x,int y,int active,int extra,int *out) {
 Slot *slot;
 int mode,sel,i,n;
 Hit *hits;
 slot=(Slot *)(self+0xa0)+*(int *)(self+0x50); out[0]=0;out[1]=0;out[2]=0;
 mode=*(int *)(self+0x40);
 switch(mode) {case 0:case 1:case 2:case 3:break;case 4:case 5:case 6:default:active=0;extra=0;break;}
 if(active) {
  int index=func_ov006_021bd6bc(self,*(int *)(self+0x50));
  if(index>=0) {
   unsigned short value=func_ov006_021b6d1c(data_ov006_0224f448,*(int *)(self+0x50),index,slot->flag);
   Point *p0=data_ov006_021cc03c,*p1=data_ov006_021cc050,*p2=data_ov006_021cc064,*p3=data_ov006_021cc078;
   for(i=0;i<5;i++,p0++,p1++,p2++,p3++) {
    int count=func_ov006_021b6f50(data_ov006_0224f448,i,value);
    if(count>0) {
     Point *p;
     short x0,y0,x1,y1;
     switch(*(int *)(self+0x40)) {
      case 0:case 3:case 5:p=p0;break;case 1:p=p1;break;case 2:p=p2;break;case 4:case 6:default:p=p3;break;
     }
     x0=p->x-6-(count-1)*3/2; y0=p->y-7; x1=p->x+6+((count-1)*3+1)/2; y1=p->y+7;
     if(x>=x0 && y>=y0 && x<=x1 && y<=y1) {out[0]=3;out[1]=i;out[2]=value;return 1;}
    }
   }
  }
 }
 if(extra) {
  Rect *bounds=&data_ov006_021cc034;
  if(x>=bounds->x0 && y>=bounds->y0 && x<=bounds->x1 && y<=bounds->y1) {out[0]=4;return 1;}
 }
 switch(*(int *)(self+0x40)) {
 case 0:case 3:
  if(*(int *)(self+0x50)==4) {hits=data_ov006_021cc2c8;n=9;} else {hits=data_ov006_021cca50;n=26;}break;
 case 1:hits=data_ov006_021cc164;n=7;break;
 case 2:hits=data_ov006_021cc618;n=15;break;
 case 5:hits=data_ov006_021cc334;n=9;break;
 case 6:hits=data_ov006_021cc1b8;n=7;break;
 default:hits=data_ov006_021cc268;n=8;break;
 }
 for(i=0;i<n;i++,hits++) {
  int id=hits->id;
  if(id>=22 && id<=29) {
   int index,flag;
   if(slot->flag) continue;
   if(*(int *)(self+0x50)==4) continue;
   if(id>=22 && id<=25) {flag=1;index=id-22;} else {flag=0;index=id-26;}
   if(index>=slot->f10-slot->f8) continue;
   if(flag && slot->enabled[index]==0) continue;
  }
  if(*(int *)(self+0x40)==3 && id==1) continue;
  if(func_ov006_021c6bdc(data_ov006_0225de70)==0 && hits->id==5) continue;
  if(x>=hits->x0 && y>=hits->y0 && x<=hits->x1 && y<=hits->y1) {out[0]=1;out[1]=hits->id;return 1;}
 }
 {
 int col,row,rows;
 rows=*(int *)(self+0x50)==4?3:4;
 for(row=0;row<rows;row++) {
  int cy;
  if(!(slot->f8+row>=0 && slot->f8+row<slot->f10)) {
   if(!(slot->f8==0 && row==0 && slot->f10==0)) continue;
  }
  cy=*(int *)(self+0x50)==4?86+row*32:54+row*32;
  if(y<cy-13 || y>cy+13) continue;
  if(slot->flag) {
   int cx;
   for(col=0;col<10;col++) {
    cx=14+col*23;
    if(x>=cx-10 && x<=cx+10) {out[0]=2;out[1]=col;out[2]=row;return 1;}
   }
  } else {
   if(x>=4 && x<=231) {out[0]=2;out[1]=0;out[2]=row;return 1;}
  }
 }
 }
 out[0]=0;return 0;
}
