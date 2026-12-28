extern unsigned int SysWork_GetTime(void);
extern int Time_GetSlotBit(int time);

void Time_ComputeCurrentSlotBit(void) {
    Time_GetSlotBit(SysWork_GetTime());
}
