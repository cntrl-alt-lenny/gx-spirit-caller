/* func_020123e4: snapshot the caller's 0x108-byte record onto the
 * stack and pass it to func_02012180. mwcc lowers the by-value copy to
 * the ldmia r4!/stmia lr! 4-word loop (count 0x10) plus a trailing
 * 2-word copy. */

typedef struct { int w[66]; } Rec108;   /* 66*4 = 0x108 */
extern int func_02012180(Rec108 *p);

int func_020123e4(Rec108 *src) {
    Rec108 t = *src;
    return func_02012180(&t);
}
