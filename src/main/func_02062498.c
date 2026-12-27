/* func_02062498: assert(p != NULL) then return p->_0x40.
 * The `movs r0; bne` is mwcc's in-place null test; assert is a 4-arg
 * call Assert_Fail(file, msg, 0, line) with line=0x1a3 in the pool. */

extern char data_02101518[];   /* __FILE__ string */
extern char data_02101524[];   /* assertion message string */
extern void Assert_Fail(const char *expr, const char *file, const char *func, int line);

typedef struct Obj {
    char _pad_00[0x40];
    unsigned char *field_40;            /* +0x40 */
} Obj;

unsigned char *func_02062498(Obj *p) {
    if (p == 0)
        Assert_Fail(data_02101518, data_02101524, 0, 0x1a3);
    return p->field_40;
}
