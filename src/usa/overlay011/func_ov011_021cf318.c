extern char *GetSystemWork(void);
extern char *func_02018b60(void);
extern void *func_02018b8c(int x);
extern unsigned int func_020190f0(void);
extern void func_0201960c(unsigned int value);
extern void func_02019648(int value);
extern void func_0201b5cc(unsigned int value);
extern unsigned int func_0201b5f0(void);
extern int func_0201be58(void);
extern int func_0201bf0c(void);
extern void func_0201c144(int value);
extern int func_ov011_021ca320(int this_, int flag);
extern void func_ov011_021c9db8(int);
extern int func_ov011_021cdb14(int arg);
extern void func_ov011_021cdb78(int id, int flag);
extern int func_ov011_021cf294(void);
extern int func_ov011_021cf2e0(int arg0);
extern void func_ov011_021cfa60(void);
extern unsigned int func_ov011_021d0e54(int i);
extern unsigned int func_ov011_021d0ea8(int i);
extern unsigned int func_ov011_021d0f38(int arg0);
extern int func_ov011_021d0f64(int arg0);
extern int func_ov011_021d1ed8(int arg0, int arg1);
extern void func_ov011_021cf238(int a,int b,int c);
extern void func_ov000_021b12cc(void *);
extern char data_ov011_021d3ecc[];
typedef struct {
 unsigned int pad[0x258/4];
 unsigned int unused258:10; unsigned int id:8; unsigned int rest258:14;
 unsigned int pad25c[3];
 unsigned int unused268:13; unsigned int field:4; unsigned int rest268:15;
 unsigned int pad26c[2];
 unsigned int flags274;
} State;
extern State data_ov011_021d3f5c;
typedef struct { unsigned int pad[0x294/4]; unsigned int unused294:10; unsigned int id:8; unsigned int rest294:14; unsigned int pad298[6]; unsigned int flags; } Base;
extern Base data_ov011_021d3f20;
typedef struct {unsigned int pad[2]; unsigned int unused:8; unsigned int flag:1; unsigned int rest:23;} Actor;
void func_ov011_021cf318(void) {
 State *s = &data_ov011_021d3f5c;
 int a,b,c;
 func_0201c144(6);
 func_ov011_021c9db8(0);
 data_ov011_021d3f20.flags &= ~0x100;
 if(func_ov011_021d0f38(data_ov011_021d3f20.id)==1) {
  a=func_ov011_021d0f64(s->id);
  c=a+0x65;
  b=func_ov011_021cdb14(a);
  func_0201960c(c);
  { unsigned int *p=(unsigned int *)(func_02018b60()+0x1c); *p=(*p&~0xff)|(unsigned char)c; }
  c=func_ov011_021d1ed8(c,func_020190f0());
  if(b) {
   func_02019648(b); func_ov011_021cf294(); func_ov011_021cdb78(b,1);
  } else {
   func_02019648(0);func_0201c144(5);
   if(func_0201be58() || func_0201bf0c()) {func_ov011_021cf294();}
   else if(func_ov011_021cf2e0(s->id)) {
    func_ov011_021cfa60(); s->flags274=(s->flags274&0xe01fffff)|0x600000; s->flags274 |= 0x100;
   } else {
    func_ov000_021b12cc(data_ov011_021d3ecc);
    *(unsigned int *)(GetSystemWork()+0x8e8)|=0x80000;
   }
  }
 } else {
  b=func_ov011_021d0e54(s->id);
  if(b==0x65 && func_0201b5f0()==0) {
   func_0201960c(0x65);func_02019648(func_ov011_021d0ea8(s->id));func_0201b5cc(1);
  } else if(b!=0x65) {
   if(((Actor *)func_02018b8c(b))->flag==0) {
    if(s->field==0) { unsigned int v=func_ov011_021ca320(*(int *)((char *)s+0x21c)>>12,*(int *)((char *)s+0x220)>>12); unsigned int *p=(unsigned int *)((char *)s+0x268); *p=((v<<28)>>15)|(*p&~0x1e000); }
    func_02019648(b);func_ov011_021cdb78(b,1);
   } else func_0201c144(5);
  } else func_0201c144(5);
  c=func_ov011_021cf294();
 }
 if((*(unsigned int *)(func_02018b60()+0x10)&0x100) || (*(unsigned int *)(func_02018b60()+0x10)&0x200)) func_ov011_021cf238(b,0,c);
 else { unsigned int *p=(unsigned int *)(func_02018b60()+0x1c); *p &=~0xff; }
}





