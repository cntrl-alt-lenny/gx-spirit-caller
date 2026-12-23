extern unsigned char *data_021a98f8;
typedef struct Callback Callback;
extern int func_0209f030(void (*callback)(Callback *));
extern void func_020a35dc(unsigned short,int);
int func_020a3ac0(void) {
 int r=func_0209f030(*(void (**)(Callback *))(data_021a98f8+0x508));
 func_020a35dc(1,r); if(r==2) r=0; return r;
}
