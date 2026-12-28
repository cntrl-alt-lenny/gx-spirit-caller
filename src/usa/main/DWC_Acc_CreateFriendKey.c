typedef struct {
    int profileId;   /* sp[0] */
    unsigned int gameCode;   /* sp[4] */
} rec_t;

extern void MATHi_CRC8InitTable(unsigned char *table, int poly);
extern int MATH_CalcCRC8(unsigned char *table, const void *data, int size);

unsigned long long DWC_Acc_CreateFriendKey(int profileId, unsigned int gameCode) {
    unsigned char work[0x100];
    rec_t rec;
    rec.profileId = profileId;
    rec.gameCode = gameCode;
    MATHi_CRC8InitTable(work, 7);
    {
        unsigned int h = MATH_CalcCRC8(work, &rec, 8) & 0x7f;
        return ((unsigned long long)h << 32) | (unsigned int)profileId;
    }
}
