typedef struct {
    char pad[0xa88];
    int dirty;
} State_02009758;

extern unsigned int data_021058d8[];
extern State_02009758 data_02104e5c;

void PlayerTitle_Unlock(int n) {
    int idx = n / 32;
    int bit = n % 32;

    if (data_021058d8[idx] & (1 << bit)) {
        return;
    }
    data_021058d8[idx] |= 1 << bit;
    data_02104e5c.dirty = 1;
}
