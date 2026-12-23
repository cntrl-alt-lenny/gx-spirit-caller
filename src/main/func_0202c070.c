/* func_0202c070: func_0202c1ac(); then store two func_02006c0c results to
 * (*data_0219a93c)->f_18 and ->f_1c, reloading the global each time. */

extern void  func_0202c1ac(void);
extern void *func_02006c0c(void *p, int n, int m);
extern char  data_020c6af4[];
extern char  data_020c6b08[];

typedef struct Ctx0202c070 {
    char  _pad_00[0x18];
    void *f_18;          /* +0x18 */
    void *f_1c;          /* +0x1c */
} Ctx0202c070;

extern Ctx0202c070 *data_0219a93c;

void func_0202c070(int unused0) {
    func_0202c1ac();
    data_0219a93c->f_18 = func_02006c0c(data_020c6af4, 4, 0);
    data_0219a93c->f_1c = func_02006c0c(data_020c6b08, 4, 0);
}
