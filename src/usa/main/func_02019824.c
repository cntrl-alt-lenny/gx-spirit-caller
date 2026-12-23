typedef struct {
    signed char field0;
    signed char field1;
    signed char field2;
    signed char field3;
    signed char field4;
    signed char field5;
    signed char field6;
} CharParam;

extern const CharParam data_020b5a8c[];
extern void *GetSystemWork(void);
extern int func_020195d0(int id);
extern int func_0201a13c(int v);

int func_02019824(int id) {
    const CharParam *p = &data_020b5a8c[id];
    int a;

    GetSystemWork();
    a = func_020195d0(id);
    return p->field4 + a * 2 + func_0201a13c(8);
}
