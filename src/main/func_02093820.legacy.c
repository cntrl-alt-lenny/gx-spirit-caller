/* func_02093820: spin a short delay, then kick OS_WaitIrq(1,1). STYLE-A
 * epilogue (legacy mwcc 1.2/sp2p3). */
extern void WaitByLoop(int count);
extern void OS_WaitIrq(int clear, int mask);
void func_02093820(void){
    WaitByLoop(1);
    OS_WaitIrq(1, 1);
}
