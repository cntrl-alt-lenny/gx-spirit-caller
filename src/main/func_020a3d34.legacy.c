extern unsigned char *data_021a98f8,*data_021a98fc;
extern unsigned short data_021a98f0; extern int data_021a98f4;
typedef struct Callback Callback;
extern int WM_Initialize(void *buffer, void (*callback)(Callback *), int dma);
extern int WM_SetIndCallback(void *); extern void func_020a3830(unsigned int); extern void MBi_OnInitializeDone(void);
int func_020a3d34(void) {
 int r;
 *(unsigned short *)(data_021a98f8+0x528)=0;
 *(unsigned short *)(data_021a98f8+0x52a)=0;
 *(unsigned short *)(data_021a98f8+0x526)=0;
 *(unsigned short *)(data_021a98f8+0x548)=0;
 func_020a3830(10);
 if(*(int *)(data_021a98fc+0x1320)==0) {
  do { r=WM_Initialize((void *)data_021a98f4,*(void (**)(Callback *))(data_021a98f8+0x508),data_021a98f0); } while(r==4);
  if(r!=2) return 8;
  WM_SetIndCallback(*(void **)(data_021a98f8+0x508)); data_021a98f8[0x50d]=1; return 0;
 }
 WM_SetIndCallback(*(void **)(data_021a98f8+0x508)); data_021a98f8[0x50d]=1; MBi_OnInitializeDone(); return 0;
}
