typedef struct { unsigned short kind, state; } Event;
typedef struct { char pad[0x2170]; unsigned short flags; char pad2[0xee]; int state; unsigned int bits; char pad3[3]; unsigned char field; char pad4[0x16]; unsigned short field2; char pad5[0x74]; unsigned short value; } State;
extern State *data_021a07ac;
extern void func_0207a45c(Event *self);
extern void func_0207aa80(Event *self);
extern void func_0207af50(int a0);
extern int func_0207b054(int a, int b, int c, int d);
extern int func_0209e930(void (*callback)(Event *), void *buffer, void *extra, int flag, unsigned short mode);
extern int func_0209efe4(int a0);
#define G(off) (*(int *)((char *)data_021a07ac + (off)))
#define H(off) (*(unsigned short *)((char *)data_021a07ac + (off)))
#define B(off) (*(unsigned char *)((char *)data_021a07ac + (off)))
int func_02079d90(Event *self) {
 int result;
 unsigned short value;
 if (self->state == 0) {
  data_021a07ac->field=0;
  data_021a07ac->field2=0;
  switch(data_021a07ac->state) {
  case 5: case 6:
   func_0207af50(3); return func_0207b054(1,0,0,0x8f5);
  case 7:
   func_0207af50(3); return func_0207b054(0,0,0,0x8fb);
  case 8:
   value=data_021a07ac->value; data_021a07ac->value=0;
   if (value == 0x12 && (data_021a07ac->flags&0x24)!=0x24) {
    unsigned short mode;
    int flag;
    data_021a07ac->flags|=0x24;
    mode=(data_021a07ac->bits&0xc0000)==0xc0000 ? 1 : 0;
    flag=(data_021a07ac->bits&0x30000)==0x30000 ? 0 : 1;
    result=func_0209e930(func_0207a45c,(char *)data_021a07ac+0x2140,0,flag,mode);
    switch (result) { case 2: return result; case 8:
     func_0207af50(12); return func_0207b054(1,(int)((char *)data_021a07ac+0x2140),value,0x91c); case 3: default: func_0207af50(11); return func_0207b054(7,(int)((char *)data_021a07ac+0x2140),value,0x925); }
   }
   func_0207af50(3); return func_0207b054(1,(int)((char *)data_021a07ac+0x2140),value,0x92d);
  case 9: case 12:
   func_0207af50(3); return func_0207b054(0,(int)((char *)data_021a07ac+0x2140),1,0x935);
  case 10:
   func_0207af50(3); return func_0207b054(0,(int)((char *)data_021a07ac+0x2140),0,0x93c);
  case 13:
   result=func_0209efe4((int)func_0207aa80);
   switch(result) { case 2: return result; case 8: func_0207af50(12); return func_0207b054(1,0,0,0x94a); case 3: default: func_0207af50(11); return func_0207b054(7,0,0,0x953); }
  default:
   func_0207af50(11); return func_0207b054(7,0,data_021a07ac->state,0x959);
  }
 }
 func_0207af50(11); return func_0207b054(7,0,0,0x960);
}



