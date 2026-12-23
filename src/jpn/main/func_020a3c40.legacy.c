extern unsigned char *data_021a9818,*data_021a981c;
extern unsigned short data_021a9810; extern int data_021a9814;
typedef struct Callback Callback;
extern int WM_Initialize(void *buffer, void (*callback)(Callback *), int dma);
extern int WM_SetIndCallback(void *); extern void func_020a373c(unsigned int); extern void MBi_OnInitializeDone(void);
int func_020a3c40(void) {
 int r;
 *(unsigned short *)(data_021a9818+0x528)=0;
 *(unsigned short *)(data_021a9818+0x52a)=0;
 *(unsigned short *)(data_021a9818+0x526)=0;
 *(unsigned short *)(data_021a9818+0x548)=0;
 func_020a373c(10);
 if(*(int *)(data_021a981c+0x1320)==0) {
  do { r=WM_Initialize((void *)data_021a9814,*(void (**)(Callback *))(data_021a9818+0x508),data_021a9810); } while(r==4);
  if(r!=2) return 8;
  WM_SetIndCallback(*(void **)(data_021a9818+0x508)); data_021a9818[0x50d]=1; return 0;
 }
 WM_SetIndCallback(*(void **)(data_021a9818+0x508)); data_021a9818[0x50d]=1; MBi_OnInitializeDone(); return 0;
}
