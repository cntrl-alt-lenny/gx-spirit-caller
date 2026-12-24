/* func_02012418: snapshot the caller's 0x108-byte record onto the
 * stack and pass it to func_020121b4. mwcc lowers the by-value copy to
 * the ldmia r4!/stmia lr! 4-word loop (count 0x10) plus a trailing
 * 2-word copy. */

typedef struct { int w[66]; } Rec108;   /* 66*4 = 0x108 */
extern int func_020121b4(Rec108 *p);

int func_02012418(Rec108 *src) {
    Rec108 t = *src;
    return func_020121b4(&t);
}
