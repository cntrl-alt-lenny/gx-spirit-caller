typedef struct { int f0,f4,f8,fc; } Req;
typedef struct { int f0,f4; } Out;
typedef struct { unsigned short count; } state_0201ef3c_t;
typedef struct { int unused; unsigned int mode:3; unsigned int:29; } System;
extern System data_02104e6c;
extern char data_ov019_021b5bb4[], data_ov019_021b5bcc[], data_ov019_021b5be4[], data_ov019_021b5bfc[];
extern char data_ov019_021b5c14[], data_ov019_021b5c2c[], data_ov019_021b5c44[], data_ov019_021b5c5c[];
extern char data_ov019_021b5c74[], data_ov019_021b5c8c[], data_ov019_021b5ca4[], data_ov019_021b5cbc[];
extern int data_ov019_021b6734[];
extern void func_0201e78c();
extern int func_0201ed90(int arg0,int arg1);
extern void func_0201eee8(state_0201ef3c_t *p,void **tasks1,void **tasks2);
extern void func_0201ef3c(int *a0,int *a1,int *a2,int a3,int s0,int s1,Req *r,int s3,int s4,Out *out);
extern int OS_SPrintf(char *buffer,const char *format,...);
extern int func_ov019_021b4dbc(int a0,int a1);
extern int func_ov019_021b4e08(char *a0);
void func_ov019_021b4ec8(char *self) {
    char d[64], c[64], b[64], a[64];
    Req req={(int)a,(int)b,(int)c,(int)d};

    int tmp;
    int id=func_ov019_021b4e08(self);
    if(id==0x37) {
        if(data_02104e6c.mode==0) {
            OS_SPrintf((char *)req.f0,data_ov019_021b5bb4,id);
            OS_SPrintf((char *)req.f4,data_ov019_021b5bcc,id);
            OS_SPrintf((char *)req.f8,data_ov019_021b5be4,id);
            OS_SPrintf((char *)req.fc,data_ov019_021b5bfc,id);
        } else {
            OS_SPrintf((char *)req.f0,data_ov019_021b5c14,id);
            OS_SPrintf((char *)req.f4,data_ov019_021b5c2c,id);
            OS_SPrintf((char *)req.f8,data_ov019_021b5c44,id);
            OS_SPrintf((char *)req.fc,data_ov019_021b5c5c,id);
        }
    } else {
        OS_SPrintf((char *)req.f0,data_ov019_021b5c74,id);
        OS_SPrintf((char *)req.f4,data_ov019_021b5c8c,id);
        OS_SPrintf((char *)req.f8,data_ov019_021b5ca4,id);
        OS_SPrintf((char *)req.fc,data_ov019_021b5cbc,id);
    }
    if(*(int *)(self+0x54)!=0) {
        func_0201eee8(*(state_0201ef3c_t **)self,(void **)(self+8),(void **)(self+0x54));
        *(int *)(self+0x58)=0;
        *(int *)(self+0x54)=0;
    }
    {
    func_0201e78c();
    func_0201ef3c((int *)self,(int *)(self+4),(int *)(self+8),0x1e00,1,1,&req,1,-1,(Out *)(self+0x54));
    data_ov019_021b6734[0]=func_0201ed90((int)&tmp,req.fc);
    }
    *(int *)(self+0xbc)=0;
    if(func_ov019_021b4dbc((int)self,id)==0) return;
    switch(id) {
    case 1:
        OS_SPrintf((char *)req.f0,data_ov019_021b5c74,0x5c);
        OS_SPrintf((char *)req.f4,data_ov019_021b5c8c,0x5c);
        OS_SPrintf((char *)req.f8,data_ov019_021b5ca4,0x5c);
        OS_SPrintf((char *)req.fc,data_ov019_021b5cbc,0x5c);
        break;
    case 0x4b:
        OS_SPrintf((char *)req.f0,data_ov019_021b5c74,0x5d);
        OS_SPrintf((char *)req.f4,data_ov019_021b5c8c,0x5d);
        OS_SPrintf((char *)req.f8,data_ov019_021b5ca4,0x5d);
        OS_SPrintf((char *)req.fc,data_ov019_021b5cbc,0x5d);
        break;
    default: return;
    }
    if(*(int *)(self+0xb0)!=0) {
        func_0201eee8(*(state_0201ef3c_t **)(self+0x5c),(void **)(self+0x64),(void **)(self+0xb0));
        *(int *)(self+0xb4)=0;
        *(int *)(self+0xb0)=0;
    }
    {
    func_0201e78c();
    func_0201ef3c((int *)(self+0x5c),(int *)(self+0x60),(int *)(self+0x64),0,0,1,&req,1,-1,(Out *)(self+0xb0));
    data_ov019_021b6734[1]=func_0201ed90((int)(unsigned long)&tmp,req.fc);
    }
}




