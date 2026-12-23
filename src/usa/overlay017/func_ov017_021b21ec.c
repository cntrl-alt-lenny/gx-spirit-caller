typedef unsigned int u32;
typedef unsigned short u16;
extern char *GetSystemWork(void);
extern void func_02094410(int,void *,int);
extern void func_02005910(void),func_02005ec4(void);
extern int func_0208cba8(void);
extern void func_0208d0fc(int),func_02005be0(int),func_02001a14(int),func_02001d48(int),PlayerTitle_Unlock(int);
extern void func_0208e230(int *,int,int,int,int);
extern void func_0208e2f4(void *,int,int);
extern void func_0208c7e4(u32,u32,u32),func_0208d944(int),func_0208c7c8(u32);
extern void func_0208d6c4(int),func_0208d7d8(int),func_0208d60c(int),func_0208d050(int),func_0208cfd4(int),func_0208cf48(int),func_0208cebc(int);
extern void func_0201d56c(int,int);
extern int func_0202ada4(int);
extern void func_0202adc8(int),func_0202c01c(int);
extern void func_0208c79c(u16 *,int);
extern u32 func_0202b08c(int);
extern int func_0202de48(int),func_0202e2a4(int),func_0202bacc(int),func_0202bb00(int);
extern u32 func_ov017_021b2180(u32);
extern void func_ov017_021b670c(void *),func_ov017_021b2cdc(void *);
extern char data_ov017_021b8428[],data_ov017_021b8794[],data_ov017_021b8470[];
extern int data_020b4674;
typedef struct { u32 x; u32 lang:3; u32 rest:29; char pad[0xa60]; u32 flagsLo:16; u32 flagsHi:16; u32 a6c; u32 a70; u32 flags:16; u32 unused74:16; u32 a78; u32 unused:10; u32 count0:10; u32 count1:8; u32 count2:4; struct {u16 n;u16 pad;u32 more;} entries[16]; } Save;
extern Save data_02104e6c;
extern u16 data_0210586c[];
#define W(a) (*(volatile u32 *)(a))
#define H(a) (*(volatile u16 *)(a))
int func_ov017_021b21ec(void) {
 int total0,total1,total2,own0,own1,own2,seen0,seen1,seen2;
 int p0,p1,p2,pa,max,n,i,id;
 
 int k,j;
 char *rec;
 { u32 val = W(0x04000000); val &= ~0x1f00; W(0x04000000) = val; }
 W(0x04001000) = W(0x04001000) & ~0x1f00;
 func_02094410(0xc0,(void *)0x07000000,0x400);
 func_02094410(0xc0,(void *)0x07000400,0x400);
 func_02094410(0,(void *)0x05000000,0x400);
 func_02094410(0,(void *)0x05000400,0x400);
 func_02005910(); func_0208d0fc(0x1ff);
 func_02094410(0,(void *)0x06800000,0xa4000);
 func_0208cba8();
 H(0x04000050)=0; H(0x04001050)=0;
 func_0208e230((int *)0x04000050,0,0,0,0);
 func_0208e230((int *)0x04001050,0,0,0,0);
 func_0208e2f4((void *)0x04000050,0,0); func_0208e2f4((void *)0x04001050,0,0);
 { u16 power = H(0x04000304); power |= 0x8000; H(0x04000304) = power; }
 func_0208c7e4(1,0,0);func_0208d944(1);func_0208d6c4(0x10);func_0208d7d8(2);func_0208d60c(0x20);
 W(0x04000000)=(W(0x04000000)&0xffcfffef)|0x200010;
 func_0201d56c(4,2);
 H(0x0400000e)=(H(0x0400000e)&0x43)|0x1980;
 H(0x0400000c)=(H(0x0400000c)&0x43)|0x5e80;
 H(0x0400000a)=(H(0x0400000a)&0x43)|0x5c08;
 H(0x04000008)=(H(0x04000008)&0x43)|0x1a08;
 func_0208c7c8(0);func_0208d050(4);func_0208cf48(0x80);func_0208cfd4(8);func_0208cebc(0x100);
 W(0x04001000)=(W(0x04001000)&0xffcfffef)|0x200010;
 func_0201d56c(9,2);
 H(0x0400100e)=(H(0x0400100e)&0x43)|0x1f80;
 H(0x0400100c)=(H(0x0400100c)&0x43)|0x1e08;
 H(0x0400100a)=(H(0x0400100a)&0x43)|0x1d08;
 H(0x04001008)=(H(0x04001008)&0x43)|0x8000;
 func_02005be0(3);func_02005ec4();
 func_0202ada4((int)data_ov017_021b8428);
 func_0202adc8(data_02104e6c.lang);func_0202c01c(data_02104e6c.lang);
 func_02001a14(6);func_02001d48(data_02104e6c.lang);
 func_0208c79c((u16 *)0x0400006c,-16);func_0208c79c((u16 *)0x0400106c,-16);
 H(0x0400000e)=(H(0x0400000e)&~3)|3;
 H(0x0400000c)=(H(0x0400000c)&~3)|2;
 H(0x0400000a)=(H(0x0400000a)&~3)|1;
 H(0x04000008)=(H(0x04000008)&~3)|1;
 H(0x0400100e)=(H(0x0400100e)&~3)|3;
 H(0x0400100c)=(H(0x0400100c)&~3)|2;
 H(0x0400100a)=H(0x0400100a)&~3;
 H(0x04001008)=H(0x04001008)&~3;
 total0=0;total1=0;total2=0;own2=0;
 n=data_020b4674;own0=0;own1=0;seen0=0;seen1=0;seen2=0;
 for(i=1;i<n;i++) {
  id=func_0202b08c(i);
  if(id!=0x1b7f) {
   switch(func_0202de48(id)) {
   case 0:case 1:case 2:case 3:
    if(func_0202e2a4(id)==0) { total0++;if(func_0202bacc(id))own0++;if(func_0202bb00(id))seen0++; }break;
   case 7:total1++;if(func_0202bacc(id))own1++;if(func_0202bb00(id))seen1++;break;
   case 8:total2++;if(func_0202bacc(id))own2++;if(func_0202bb00(id))seen2++;break;
   }
  }
 }
 if(total0==0)p0=0;else p0=own0*100 / total0;
 if(total1==0)p1=0;else p1=own1*100 / total1;
 if(total2==0)p2=0;else p2=own2*100 / total2;
 {int total=total0+total1+total2;int owned=own0+own1+own2;if(total==0)pa=0;else pa=owned*100 / total;}
 if(seen0==0)seen0=0;else seen0=seen0*100 / total0;
 if(seen1==0)total1=0;else total1=seen1*100 / total1;
 if(seen2==0)total2=0;else total2=seen2*100 / total2;
 if(p0>=80)PlayerTitle_Unlock(7);if(p1>=80)PlayerTitle_Unlock(5);if(p2>=80)PlayerTitle_Unlock(6);if(pa>=100)PlayerTitle_Unlock(4);
 if(seen0>=50)PlayerTitle_Unlock(18);if(seen0>=100)PlayerTitle_Unlock(19);
 if(total1>=50)PlayerTitle_Unlock(20);if(total1>=100)PlayerTitle_Unlock(21);
 if(total2>=50)PlayerTitle_Unlock(22);if(total2>=100)PlayerTitle_Unlock(23);
 {u32 a=data_0210586c[0x29],b=data_0210586c[0x2c];max=b;if(b<=a)max=a;}
 if(max>=5)PlayerTitle_Unlock(28);if(max>=10)PlayerTitle_Unlock(29);if(max>=20)PlayerTitle_Unlock(30);if(max>=30)PlayerTitle_Unlock(31);if(max>=40)PlayerTitle_Unlock(32);
 { int sums[3]={0,0,0};
 rec=GetSystemWork()+0x18;
 for(k=1;k<0x57;k++,rec+=0x18) {for(j=0;j<3;j++)sums[j]+=(unsigned char)rec[j-4];}
 sums[0]+=data_02104e6c.count0;
 sums[1]+=data_02104e6c.count1;
 sums[2]+=data_02104e6c.count2;
 if(sums[0]+sums[1]+sums[2]>=100)PlayerTitle_Unlock(25);
 if(sums[0]>=500)PlayerTitle_Unlock(26);if(sums[1]>=100)PlayerTitle_Unlock(27);
 }
 total0=func_ov017_021b2180(data_02104e6c.flags);
 total1=func_ov017_021b2180((u16)data_02104e6c.flagsHi&0x7f);
 total2=func_ov017_021b2180(data_02104e6c.flagsLo&0x7ff);
 if(total0>=8)PlayerTitle_Unlock(12);if(total0>=16)PlayerTitle_Unlock(14);
 if(total1>=3)PlayerTitle_Unlock(34);if(total1>=7)PlayerTitle_Unlock(35);
 if(total2>=5)PlayerTitle_Unlock(36);if(total2>=11)PlayerTitle_Unlock(37);
 total0=0;for(i=0;i<16;i++)if(data_02104e6c.entries[i].n>=2)total0++;
 if(total0>=8)PlayerTitle_Unlock(13);if(total0>=16)PlayerTitle_Unlock(15);
 func_ov017_021b670c(data_ov017_021b8794);func_ov017_021b2cdc(data_ov017_021b8470);
 return 1;
}
