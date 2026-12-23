typedef struct { int f0; unsigned short f4; char pad6[2]; int f8; unsigned short fc; char pade[2]; int f10; unsigned char f14, f15; char pad16[2]; void *table; int f1c, f20; } rec_020684c8_t;
typedef struct Obj { int state; char pad4[0x484]; void (*cb)(struct Obj *, int, int, int); char pad48c[8]; int arg; char pad498[0x18]; int socket; unsigned int time; } Obj;
typedef struct { unsigned short family, port; int addr; } Address;
typedef struct { char pad0[4]; int field_4; char pad1[0x480]; void (*callback)(void *, int, int, int); char pad2[8]; int field_494; } T_0206b7d8;
extern int data_0219ebec;
/* The assembly consumes r0 from this wrapper, whose existing C definition is void. */
extern int func_02054ca0(int a, int b, int c, int d, unsigned char *e, int *f);
/* This caller supplies a socket, although the existing definition takes void. */
extern int func_02054dfc(int socket);
extern int func_02054f8c(int a0);
extern int func_020552bc(void);
extern int func_0206840c(int arg);
extern void func_0206844c(void *p, unsigned char value);
extern rec_020684c8_t *func_02068454(int unused, int a, unsigned short b);
extern int func_0206b688(char *a, int b, int c);
extern void func_0206b764(T_0206b7d8 *p, int a1);
int func_020692a8(Obj *o) {
    char buffer[0x5dc];
    Address address;
    int size = 8;
    rec_020684c8_t *rec;
    if (func_02054f8c(o->socket) != 0) {
        unsigned char *peer = (unsigned char *)&address;
        int *length = &size;
        char *payload = buffer;
        do {
        if (func_02054ca0(o->socket, (int)payload, 0x5db, 0, peer, length) != -1) {
            if (func_0206b688((char *)o, address.addr, address.port) == -1) {
                rec = func_02068454((int)o, address.addr, address.port);
                if (func_0206840c((int)rec) != 0) return 5;
                func_0206844c(rec, 0x11);
                func_0206b764((T_0206b7d8 *)o, (int)rec);
            }
        }
        } while (func_02054f8c(o->socket) != 0);
    }
    if ((unsigned int)(func_020552bc() - o->time) > 0x7d0) {
        func_02054dfc(o->socket);
        o->socket = -1;
        o->state = 1;
        o->cb(o, 3, data_0219ebec, o->arg);
    }
    return 0;
}




