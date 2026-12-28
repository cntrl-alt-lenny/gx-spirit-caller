/* Os_WaitForVBlank: spin a short delay, then kick OS_WaitIrq(1,1). STYLE-A
 * epilogue (legacy mwcc 1.2/sp2p3). */
extern void WaitByLoop(int count);
extern void OS_WaitIrq(int clear, unsigned int mask);
void Os_WaitForVBlank(void){
    WaitByLoop(1);
    OS_WaitIrq(1, 1);
}
