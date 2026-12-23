typedef unsigned int u32;
typedef struct { int f0, error, f8, slot; } State;
typedef struct { u32 magic, value, size, crc; } Header;
extern int data_02104e5c[];
extern unsigned char data_02104e6c[];
extern int data_020c3f48[];
extern int func_0200857c(void);
extern int func_0200852c(void);
extern void *func_0209bfd8(void);
extern int func_02090780(void);
extern void func_020907d8(unsigned short);
/* These callers supply only r0; the thunk definitions expose unused registers. */
extern int func_0209bef0();
extern int func_0209bee0();
/* The original leaves the byte count in r1, supplying only r0 explicitly. */
extern int func_02007224();
extern void *Task_PostLocked(int size, int align, int flags);
extern void Task_InvokeLocked(void *p);
extern int func_0209c6e8(int,int,int,int,int,int,int,int,int);
extern void func_020943b0(int unused0, int unused1, int unused2);
extern void func_020946dc(void *,void *);
extern void func_02008bf8(void);
extern void *func_02007214(void);
extern void func_02020fa4(void);
int func_020085c8(void) {
    Header h;
    int success = 0;
    u32 lock;
    int i;
    int slot;
    int valid;
    int buffer;
    int address;
    if (func_0200857c() && func_0209bfd8()) {
        lock = func_02090780();
        if (lock != -3) {
            func_0209bef0((unsigned short)lock);
            for (i=0; i<8 && data_02104e5c[1]==0; i++) {
                slot = (data_02104e5c[3]-i+8)%8;
                address = (slot<<14)+0x20000;
                data_02104e5c[1] |= func_0209c6e8(address,(int)&h,16,0,0,0,6,1,0)==0;
                if (data_02104e5c[1]==0 && h.magic==0x59474454) {
                    valid=1;
                    if (h.size>0x1b0c) valid=0;
                    else {
                        buffer = Task_PostLocked(h.size,4,0);
                        data_02104e5c[1] |= func_0209c6e8(address+16,buffer,h.size,0,0,0,6,1,0)==0;
                        if (h.size==0x1b0c) {
                            if(h.crc!=func_02007224((void *)buffer,h.size)) valid=0;
                            else func_020943b0(buffer,(int)data_02104e6c,h.size);
                        } else {
                            if ((*(u32 *)buffer>>8)==0x1b0c && h.crc==func_02007224((void *)buffer,h.size))
                                func_020946dc((void *)buffer,data_02104e6c);
                            else valid=0;
                        }
                        Task_InvokeLocked((void *)buffer);
                    }
                    if(data_02104e5c[1]==0 && valid) {
                        u32 value = h.value;
                        data_02104e5c[3]=slot;
                        data_020c3f48[2]=value;
                        success=1;
                        break;
                    }
                }
            }
            func_0209bee0(lock & 0xffff);
            func_020907d8(lock);
            if(success) func_02008bf8();
        }
    }
    if(func_02007214()) func_02020fa4();
    if(!success) {
        data_02104e5c[3]=-1;
        func_0200852c();
        return 1;
    }
    return data_02104e5c[1]==0;
}






