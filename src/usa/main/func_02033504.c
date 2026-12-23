/* Always clears state afterward. */
typedef struct Obj02033554 {
    char pad_e78[0xe78];
    int  f_e78;
    int  f_e7c;
    int  f_e80;  /* state, +0xe80 */
} Obj02033554;

extern void func_02033438(void *p);
extern void func_02033464(void *p);
extern void func_0204524c(void);

void func_02033504(Obj02033554 *obj) {
    switch (obj->f_e80) {
    case 0:
    case 1:
    case 2:
        break;
    case 3:
        func_02033438(obj);
        break;
    case 4:
    case 5:
        break;
    case 6:
        func_02033438(obj);
        func_02033464(obj);
        break;
    case 7:
        break;
    }
    obj->f_e78 = 0;
    obj->f_e7c = 0;
    obj->f_e80 = 0;
    func_0204524c();
}
