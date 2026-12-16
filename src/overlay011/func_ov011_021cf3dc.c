extern char *GetSystemWork(void);
extern char *func_02018b94(void);
extern void *func_02018bc0(int x);
extern unsigned int func_02019124(void);
extern void func_02019640(unsigned int value);
extern void func_0201967c(int value);
extern void func_0201b60c(unsigned int value);
extern unsigned int func_0201b630(void);
extern int func_0201be98(void);
extern int func_0201bf4c(void);
extern void func_0201c198(int value);
extern int func_ov011_021ca400(int this_, int flag);
extern void func_ov011_021c9e98(int);
extern int func_ov011_021cdbd8(int arg);
extern void func_ov011_021cdc3c(int id, int flag);
extern int func_ov011_021cf358(void);
extern int func_ov011_021cf3a4(int arg0);
extern void func_ov011_021cfb24(void);
extern unsigned int func_ov011_021d0f18(int i);
extern unsigned int func_ov011_021d0f6c(int i);
extern unsigned int func_ov011_021d0ffc(int arg0);
extern int func_ov011_021d1028(int arg0);
extern int func_ov011_021d1fc8(int arg0, int arg1);
extern void func_ov011_021cf2fc(int a,int b,int c);
extern void func_ov000_021b13b8(void *);
extern char data_ov011_021d3fac[];
typedef struct {
 unsigned int pad[0x258/4];
 unsigned int unused258:10; unsigned int id:8; unsigned int rest258:14;
 unsigned int pad25c[3];
 unsigned int unused268:13; unsigned int field:4; unsigned int rest268:15;
 unsigned int pad26c[2];
 unsigned int flags274;
} State;
extern State data_ov011_021d403c;
typedef struct { unsigned int pad[0x294/4]; unsigned int unused294:10; unsigned int id:8; unsigned int rest294:14; unsigned int pad298[6]; unsigned int flags; } Base;
extern Base data_ov011_021d4000;
typedef struct {unsigned int pad[2]; unsigned int unused:8; unsigned int flag:1; unsigned int rest:23;} Actor;
void func_ov011_021cf3dc(void) {
 State *s = &data_ov011_021d403c;
 int a,b,c;
 func_0201c198(6);
 func_ov011_021c9e98(0);
 data_ov011_021d4000.flags &= ~0x100;
 if(func_ov011_021d0ffc(data_ov011_021d4000.id)==1) {
  a=func_ov011_021d1028(s->id);
  c=a+0x65;
  b=func_ov011_021cdbd8(a);
  func_02019640(c);
  { unsigned int *p=(unsigned int *)(func_02018b94()+0x1c); *p=(*p&~0xff)|(unsigned char)c; }
  c=func_ov011_021d1fc8(c,func_02019124());
  if(b) {
   func_0201967c(b); func_ov011_021cdc3c(b,1); func_ov011_021cf358();
  } else {
   func_0201967c(0);func_0201c198(5);
   if(func_0201be98() || func_0201bf4c()) {func_ov011_021cf358();}
   else if(func_ov011_021cf3a4(s->id)) {
    func_ov011_021cfb24(); s->flags274=(s->flags274&0xe01fffff)|0x600000; s->flags274 |= 0x100;
   } else {
    func_ov000_021b13b8(data_ov011_021d3fac);
    *(unsigned int *)(GetSystemWork()+0x8e8)|=0x80000;
   }
  }
 } else {
  b=func_ov011_021d0f18(s->id);
  if(b==0x65 && func_0201b630()==0) {
   func_02019640(0x65);func_0201967c(func_ov011_021d0f6c(s->id));func_0201b60c(1);
  } else if(b!=0x65) {
   if(((Actor *)func_02018bc0(b))->flag==0) {
    if(s->field==0) { unsigned int v=func_ov011_021ca400(*(int *)((char *)s+0x21c)>>12,*(int *)((char *)s+0x220)>>12); unsigned int *p=(unsigned int *)((char *)s+0x268); *p=((v<<28)>>15)|(*p&~0x1e000); }
    func_0201967c(b);func_ov011_021cdc3c(b,1);
   } else func_0201c198(5);
  } else func_0201c198(5);
  c=func_ov011_021cf358();
 }
 if((*(unsigned int *)(func_02018b94()+0x10)&0x100) || (*(unsigned int *)(func_02018b94()+0x10)&0x200)) func_ov011_021cf2fc(b,0,c);
 else { unsigned int *p=(unsigned int *)(func_02018b94()+0x1c); *p &=~0xff; }
}





