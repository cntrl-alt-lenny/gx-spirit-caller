typedef struct {
    void *resource;
    unsigned char pad4[8];
    int offset;
    unsigned short tile;
    unsigned short pad12;
    unsigned short engine:4;
    unsigned short enabled:1;
    unsigned short rest:11;
    unsigned short pad16;
    unsigned int :14;
    unsigned int mode:3;
    unsigned int :15;
    unsigned int a:8;
    unsigned int b:8;
    unsigned char tail[8];
} Obj;
extern char data_ov016_021b9020[], data_ov016_021b9040[], data_ov016_021bab44[];
extern void func_02094504(int value, void *dst, unsigned int count);
extern int func_0201d47c(Obj *o);
extern void *func_02006c0c(void *name, int heap, int flag);
extern int func_0201e5b8(Obj *o);
extern void Task_Invoke(void *p);
extern void func_02001bc8(unsigned short *out, unsigned short c1, unsigned short c2);
extern void func_02094550(int *src, int *dst, unsigned int count);
extern unsigned short *func_0208e220(void);
extern void func_0208c884(unsigned short *a0, int a1);
extern int func_ov016_021b3650(void *p);
int func_ov016_021b2b2c(void *p) {
    Obj obj;
    unsigned short palette[16];
    unsigned short *map;
    unsigned short tile;
    int i, j;
    func_02094504(0, data_ov016_021bab44, 0x9c);
    func_0201d47c(&obj);
    obj.resource = func_02006c0c(data_ov016_021b9020, 4, 0);
    obj.engine = 3;
    obj.offset = 0x5c0;
    obj.enabled = 1;
    obj.tile = 0;
    obj.mode = 3;
    func_0201e5b8(&obj);
    Task_Invoke(obj.resource);
    func_02001bc8(palette, 0, 0x7fff);
    func_02094550((int *)palette, (int *)0x05000040, 0x20);
    map = func_0208e220() + 10;
    tile = 2;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 22; j++) {
            map[j] = tile | 0x2000;
            tile++;
        }
        map += 32;
    }
    func_0201d47c(&obj);
    obj.resource = func_02006c0c(data_ov016_021b9040, 4, 0);
    obj.engine = 8;
    obj.offset = 0x40;
    obj.enabled = 1;
    obj.tile = 0;
    obj.mode = 3;
    func_0201e5b8(&obj);
    Task_Invoke(obj.resource);
    func_0208c884((unsigned short *)0x0400006c, -16);
    func_0208c884((unsigned short *)0x0400106c, -16);
    *(unsigned int *)0x04000000 = (*(unsigned int *)0x04000000 & ~0x1f00) | 0x1800;
    *(unsigned int *)0x04001000 = (*(unsigned int *)0x04001000 & ~0x1f00) | 0x1800;
    func_ov016_021b3650(p);
    return 1;
}
