/* game/match_record.h: the record of a Wi-Fi match (DWC), which DwcMatch_GetWork returns.
 *
 * All numbers here are those of USA and JPN. In EUR 8 more bytes follow the array at 0xf4, so every
 * member from 0x174 on lies 8 bytes higher there (0x174 is 0x17c in EUR). Members without a known
 * use are named after their place.
 * region_sync: this region's own header (EUR's record is longer). */
#ifndef GAME_MATCH_RECORD_H_
#define GAME_MATCH_RECORD_H_

typedef struct {
    void *unk0;                     /* 0x0 */
    void *unk4;                     /* 0x4 */
    int unk8;                       /* 0x8 */
    unsigned char unkc;             /* 0xc */
    unsigned char count;            /* 0xd */
    unsigned char unke;             /* 0xe */
    unsigned char unkf;             /* 0xf */
    void *unk10;                    /* 0x10 */
    unsigned char unk14;            /* 0x14 */
    unsigned char mode;             /* 0x15 */
    unsigned char unk16;            /* 0x16 */
    unsigned char unk17;            /* 0x17 */
    unsigned char unk18;            /* 0x18 */
    unsigned char unk19;            /* 0x19 */
    unsigned short unk1a;           /* 0x1a */
    int unk1c;                      /* 0x1c */
    int unk20;                      /* 0x20 */
    int unk24[32];                  /* 0x24 */
    unsigned short unka4[32];       /* 0xa4 */
    int unke4;                      /* 0xe4 */
    int unke8;                      /* 0xe8 */
    unsigned long long unkec;       /* 0xec */
    int unkf4[32];                  /* 0xf4 */
    unsigned char unk174;           /* 0x174 */
    unsigned char unk175;           /* 0x175 */
    unsigned short unk176;          /* 0x176 */
    int unk178;                     /* 0x178 */
    unsigned long long unk17c;      /* 0x17c */
    unsigned long long unk184;      /* 0x184 */
    unsigned char unk18c;           /* 0x18c */
    unsigned char unk18d;           /* 0x18d */
    unsigned short unk18e;          /* 0x18e */
    int unk190;                     /* 0x190 */
    int unk194;                     /* 0x194 */
    int state;                      /* 0x198 */
    unsigned char unk19c;           /* 0x19c */
    unsigned char unk19d;           /* 0x19d */
    unsigned char relaxFriendChecks;           /* 0x19e */
    unsigned char unk19f;           /* 0x19f */
    unsigned char unk1a0;           /* 0x1a0 */
    unsigned char unk1a1;           /* 0x1a1 */
    unsigned char unk1a2;           /* 0x1a2 */
    unsigned char unk1a3;           /* 0x1a3 */
    unsigned char unk1a4;           /* 0x1a4 */
    unsigned char unk1a5;           /* 0x1a5 */
    unsigned char closeRequested;           /* 0x1a6 */
    unsigned char unk1a7;           /* 0x1a7 */
    unsigned short unk1a8;          /* 0x1a8 */
    unsigned short unk1aa;          /* 0x1aa */
    unsigned short unk1ac;          /* 0x1ac */
    unsigned short unk1ae;          /* 0x1ae */
    int unk1b0;                     /* 0x1b0 */
    int unk1b4;                     /* 0x1b4 */
    unsigned long long unk1b8;      /* 0x1b8 */
    int unk1c0;                     /* 0x1c0 */
    unsigned long long unk1c4;      /* 0x1c4 */
    int unk1cc;                     /* 0x1cc */
    int unk1d0;                     /* 0x1d0 */
    int unk1d4;                     /* 0x1d4 */
    int unk1d8;                     /* 0x1d8 */
    int unk1dc;                     /* 0x1dc */
    int unk1e0;                     /* 0x1e0 */
    int unk1e4;                     /* 0x1e4 */
    unsigned long long unk1e8;      /* 0x1e8 */
    unsigned long long unk1f0;      /* 0x1f0 */
    int unk1f8;                     /* 0x1f8 */
    int unk1fc;                     /* 0x1fc */
    int unk200;                     /* 0x200 */
    int unk204;                     /* 0x204 */
    int unk208[32];                 /* 0x208 */
    unsigned short unk288[32];      /* 0x288 */
    unsigned char unk2c8[32];       /* 0x2c8 */
    int unk2e8;                     /* 0x2e8 */
    int unk2ec;                     /* 0x2ec */
    int unk2f0;                     /* 0x2f0 */
    int unk2f4;                     /* 0x2f4 */
    int unk2f8;                     /* 0x2f8 */
    char pad2fc[0x40];
    int unk33c;                     /* 0x33c */
    int unk340;                     /* 0x340 */
    int unk344;                     /* 0x344 */
    int unk348[31];                 /* 0x348 */
    unsigned char unk3c4;           /* 0x3c4 */
    unsigned char unk3c5;           /* 0x3c5 */
    unsigned short unk3c6;          /* 0x3c6 */
    int unk3c8;                     /* 0x3c8 */
    int unk3cc[32];                 /* 0x3cc */
    void *unk44c;                   /* 0x44c */
    int unk450;                     /* 0x450 */
    unsigned long long unk454;      /* 0x454 */
    int unk45c;                     /* 0x45c */
    int unk460;                     /* 0x460 */
    void *unk464;                   /* 0x464 */
    int unk468;                     /* 0x468 */
    int unk46c;                     /* 0x46c */
    int unk470;                     /* 0x470 */
    void *unk474;                   /* 0x474 */
    int unk478;                     /* 0x478 */
} MatchRecord;

extern void *DwcMatch_GetWork(void);
#define DwcMatch_GetWork() ((MatchRecord *)DwcMatch_GetWork())      /* seen as this record */

#endif /* GAME_MATCH_RECORD_H_ */
