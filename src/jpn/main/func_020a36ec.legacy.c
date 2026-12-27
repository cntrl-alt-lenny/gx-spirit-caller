extern int WM_SetMPDataToPortEx(int callback,int,void *data,unsigned int size,unsigned short,
        unsigned short,unsigned short);
extern void func_020a34e8(unsigned short,int);
int func_020a36ec(int a,void *b,unsigned int c,int unused,unsigned short e) {
 int r=WM_SetMPDataToPortEx(a,0,b,c,e,1,3);
 func_020a34e8(15,r); return r;
}
