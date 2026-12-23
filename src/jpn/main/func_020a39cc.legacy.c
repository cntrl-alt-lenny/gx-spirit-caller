extern unsigned char *data_021a9818;
typedef struct Callback Callback;
extern int func_0209ef3c(void (*callback)(Callback *));
extern void func_020a34e8(unsigned short,int);
int func_020a39cc(void) {
 int r=func_0209ef3c(*(void (**)(Callback *))(data_021a9818+0x508));
 func_020a34e8(1,r); if(r==2) r=0; return r;
}
