/* Card_HasMark: test bit a1 of the byte table indexed by Card_GetIndex(a0). */
extern unsigned char data_02105eb8[];
extern int Card_GetIndex(int);
int Card_HasMark(int a0, int a1){
    return (data_02105eb8[Card_GetIndex(a0)] & (1 << a1)) ? 1 : 0;
}
