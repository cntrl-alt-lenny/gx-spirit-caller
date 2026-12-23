/* SOCLi_ConsumeCallBack: thunk — `SOCLi_ConsumeCPSBuffer(*(int *)(p + 0x4))`. */

extern int SOCLi_ConsumeCPSBuffer(int v);

int SOCLi_ConsumeCallBack(int *p) {
    return SOCLi_ConsumeCPSBuffer(*(int *)((char *)p + 0x4));
}
