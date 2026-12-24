/* MapPlace_Close: clear the bits returned by MapPlace_GetBit(a0) in the system-work
 * flag word at +0x8f4. */
extern int *GetSystemWork(void);
extern int MapPlace_GetBit(int);
void MapPlace_Close(int a0){
    int *sys = GetSystemWork();
    *(int *)((char *)sys + 0x8f4) &= ~MapPlace_GetBit(a0);
}
