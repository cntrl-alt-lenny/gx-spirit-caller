typedef struct {
    void *self;   /* sp[0] */
    int   arg1;   /* sp[4] */
} rec_t;

extern void         MATHi_CRC8InitTable(void *table, int poly);
extern unsigned int MATH_CalcCRC8(void *table, void *data, int size);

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
