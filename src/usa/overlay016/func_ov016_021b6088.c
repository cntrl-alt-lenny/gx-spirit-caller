typedef struct {
 unsigned int a,b; unsigned char pad8[0x14];
 struct { unsigned int low8:8; unsigned int:24; };
 unsigned char pad20[4];
 struct { unsigned int:17; unsigned int mid4:4; unsigned int:11; };
} state_t;
typedef struct { int a,b,count,value,field10; char pad[0x10]; int field24; } Input;
typedef struct { char pad[0x54]; int value; char rest[0x34]; } Entry;
typedef struct { char pad[0x1dc]; int position,x,unused,y; } State;
typedef struct { char pad[0xd8]; unsigned short active; } StateC;
extern char data_ov016_021bab04[];
extern char data_ov016_021b95e0[];
extern state_t data_02102bb0;
extern State data_ov016_021bb164;
extern StateC data_ov016_021bb264;
extern void func_02094410(int value, void *dest, int size);
extern char *func_0208de78(void);
extern void func_02001cec(state_t *p, int a, int b);
extern char *func_0202c06c(int id);
extern int func_02005488(char *text, int font);
extern void func_0200506c(int a0,char *a1,int a2,int a3,int a4,int a5);
extern int func_ov016_021b745c(Input *arg);
extern void func_ov016_021b7660(State *s);
int func_ov016_021b6088(Input *p) {
 char *table = data_ov016_021b95e0;
 void *text;
 char *bg;
 func_02094410(0,data_ov016_021bab04,0x28);
 p->field10=0;
 p->field24=0;
 func_02094410(0,func_0208de78()+0x40,0x580);
 func_02001cec(&data_02102bb0,0x16,2);
 text=func_0202c06c(0x6b9);
 bg=func_0208de78();
 func_0200506c((int)&data_02102bb0,text,(int)(bg+0x40),(0xb0-func_02005488(func_0202c06c(0x6b9),0xc))/2+1,2,0xc);
 for(p->count=0;p->count<0x3c;p->count++) {
  if (*(int *)(table+p->count*0x54+0x8c)==0) break;
 }
 func_ov016_021b745c(p);
 *(int *)0x04000014=0x160;
 *(int *)0x04000018=0x160;
 data_ov016_021bb164.position=0;
 data_ov016_021bb264.active=1;
 data_ov016_021bb164.x=-128;
 data_ov016_021bb164.y=-184;
 func_ov016_021b7660(&data_ov016_021bb164);
 return 1;
}
