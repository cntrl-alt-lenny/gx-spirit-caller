typedef struct { unsigned short h_0; char pad[2]; char *p_4; } state_arr_t;
extern int func_0207e3bc(state_arr_t *p, unsigned int idx);
extern void func_0207fd60(int *a, void *b, int c);
extern void func_0207fce0(void *p, int value);
extern void func_0208c884(unsigned short *a0, int a1);
extern void func_ov020_021ab708(int a0,int a1,int a2,int a3);
extern void func_ov020_021ab798(int a0,int *out1,int *out2,int a3,int a4);
extern void func_ov020_021aa9e8(void);
extern void func_ov020_021aabf0(int sel);
extern void func_ov020_021aac78(int sel);
extern void func_ov020_021aab7c(void);
extern int data_ov020_021ae9cc[],data_ov020_021ae9c4[],data_ov020_021ae9bc[],data_ov020_021ae9b4[];
extern int data_ov020_021addd0[];
typedef struct { int x,y,active; char pad[0x48]; } Obj;
extern struct { char pad[0x91c]; state_arr_t *sources[2]; int settings[2]; Obj objects[32]; } data_ov020_021ae0a8;
extern char data_ov020_021ae060[];
int func_ov020_021ac394(void) {
 int i,j;
 Obj *item;
 int count;
 int *a,*b,*c,*d;
 func_ov020_021ab708(0,1,0,0);
 func_ov020_021ab708(1,2,0,0);
 a=data_ov020_021ae9cc;
 b=data_ov020_021ae9c4;
 c=data_ov020_021ae9bc;
 d=data_ov020_021ae9b4;
 for(i=0;i<2;i++,a++,b++,c++,d++) {
  func_ov020_021ab798(i,d,c,(int)b,(int)a);
 }
 {
 Obj *first=(Obj *)&data_ov020_021ae0a8;
 first=(Obj *)((char *)first+0x92c);
 for(i=0;i<2;i++,first++) {
  count=data_ov020_021addd0[i];
  j=0;
  if(j<count) {
   item=first;
   do {
    func_0207fd60((int *)item,(void *)func_0207e3bc(data_ov020_021ae0a8.sources[i],(unsigned short)j),data_ov020_021ae0a8.settings[i]);
    func_0207fce0(item,0x1000);
    item->active=1;
    item++;
    j++;
   } while(j<count);
  }
 }
 }
 func_ov020_021aa9e8();
 func_ov020_021aabf0(4);
 func_ov020_021aac78(4);
 func_ov020_021aab7c();
 *(int *)(data_ov020_021ae060+0x8c0)=0x1e000;
 *(int *)(data_ov020_021ae060+0x8c4)=0x1e000;
 func_0208c884((unsigned short *)0x0400006c,-16);
 func_0208c884((unsigned short *)0x0400106c,-16);
 return 1;
}
