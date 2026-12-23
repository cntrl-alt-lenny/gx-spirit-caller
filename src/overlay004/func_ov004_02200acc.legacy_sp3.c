#include "ov004_wifi.h"

typedef struct {
    int unk_00;
    int unk_04;
    TaskFunc func;
} Task;

void func_ov004_02200acc(void *task, TaskFunc func)
{
    ((Task *)task)->func = func;
}
