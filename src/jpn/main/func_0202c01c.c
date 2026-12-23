/* func_0202c01c: func_0202c158(); then store two func_02006bf0 results to
 * (*data_0219a85c)->f_18 and ->f_1c, reloading the global each time. */

extern void  func_0202c158(void);
extern void *func_02006bf0(void *p, int n, int m);
extern char  data_020c6a14[];
extern char  data_020c6a28[];

typedef struct Ctx0202c070 {
    char  _pad_00[0x18];
    void *f_18;          /* +0x18 */
    void *f_1c;          /* +0x1c */
} Ctx0202c070;

extern Ctx0202c070 *data_0219a85c;

void func_0202c01c(int unused0) {
    func_0202c158();
    data_0219a85c->f_18 = func_02006bf0(data_020c6a14, 4, 0);
    data_0219a85c->f_1c = func_02006bf0(data_020c6a28, 4, 0);
}
