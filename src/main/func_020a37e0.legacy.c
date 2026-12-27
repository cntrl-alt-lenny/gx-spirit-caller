extern int WM_SetMPDataToPortEx(int callback,int,void *data,unsigned int size,unsigned short,
        unsigned short,unsigned short);
extern void func_020a35dc(unsigned short,int);
int func_020a37e0(int a,void *b,unsigned int c,int unused,unsigned short e) {
 int r=WM_SetMPDataToPortEx(a,0,b,c,e,1,3);
 func_020a35dc(15,r); return r;
}
