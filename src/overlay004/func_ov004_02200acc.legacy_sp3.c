#include "ov004_wifi.h"

struct Obj02200acc {
    int field_0;
    int field_4;
    TaskFunc func;
};

void func_ov004_02200acc(struct Obj02200acc *obj, TaskFunc func)
{
    obj->func = func;
}
