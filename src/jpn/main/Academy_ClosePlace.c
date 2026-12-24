/* Academy_ClosePlace: clear one of eight flags of the system work. They are numbered from 0x75. */
typedef struct {
    char pad0[0x900];
    unsigned int flags : 8;
    unsigned int rest : 24;
} SystemWork;

extern SystemWork *GetSystemWork(void);

void Academy_ClosePlace(int number) {
    GetSystemWork()->flags &= ~(1 << (number - 0x75));
}
