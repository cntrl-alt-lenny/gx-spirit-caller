/* func_ov002_0223b400: for arg0 <= 0x14, report arg0 matches Card_GetType(arg1);
 * else defer to Card_HasSameName. */
extern unsigned int Card_GetType(int arg1);
extern int Card_HasSameName(int, int);

int func_ov002_0223b400(int arg0, int arg1) {
    if (arg0 <= 0x14)
        return arg0 == Card_GetType(arg1);
    return Card_HasSameName(arg0, arg1);
}
