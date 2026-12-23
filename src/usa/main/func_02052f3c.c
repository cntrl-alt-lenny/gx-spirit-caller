/* func_02052f3c — main, cls D. r4=obj. obj->x20 &= ~1 (bic, stored back first).
   func_020a66d8(&buf, 0xedb88320) over a 0x400 stack buffer, then
   obj->x3c = func_020a65f4(&buf, obj, 0x3c). */
typedef struct Obj {
    unsigned char _p00[0x20];
    int           x20;    /* +0x20 */
    unsigned char _p24[0x18];
    int           x3c;    /* +0x3c */
} Obj;

extern void func_020a66d8(void *buf, unsigned int seed);
extern int  func_020a65f4(void *buf, Obj *obj, int n);

void func_02052f3c(Obj *obj)
{
    unsigned char buf[0x400];

    obj->x20 &= ~1;
    func_020a66d8(buf, 0xedb88320u);
    obj->x3c = func_020a65f4(buf, obj, 0x3c);
}
