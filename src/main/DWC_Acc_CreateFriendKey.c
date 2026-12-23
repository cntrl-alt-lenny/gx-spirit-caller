/* DWC_Acc_CreateFriendKey: build a small stack record {self, arg1}, hash 8 bytes of it,
 * mask the result to 7 bits, and return a 64-bit (self, hash) pair.
 *   MATHi_CRC8InitTable(work, 7);                 // seed/init 'work' (size 0x100)
 *   h = MATH_CalcCRC8(work, &rec, 8) & 0x7f;
 *   return ((u64)h << 32) | (u32)self;      // r0=self, r1=h
 * (Flagged reg-alloc-walled in ship-as-.s; best-effort reshape.) */

typedef struct {
    void *self;   /* sp[0] */
    int   arg1;   /* sp[4] */
} rec_t;

extern void         MATHi_CRC8InitTable(void *work, int k);
extern unsigned int MATH_CalcCRC8(void *work, void *data, int len);

unsigned long long DWC_Acc_CreateFriendKey(void *self, int arg1) {
    unsigned char work[0x100];
    rec_t rec;
    rec.self = self;
    rec.arg1 = arg1;
    MATHi_CRC8InitTable(work, 7);
    {
        unsigned int h = MATH_CalcCRC8(work, &rec, 8) & 0x7f;
        return ((unsigned long long)h << 32) | (unsigned int)(unsigned long)self;
    }
}
