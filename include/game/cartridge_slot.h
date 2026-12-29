/* game/cartridge_slot.h: the slot for Game Boy Advance cartridges (CTRDG_...).
 *
 * What the slot held at start-up is kept in memory that both processors share. Offsets are from
 * this game's code, the names are ours. */
#ifndef GAME_CARTRIDGE_SLOT_H_
#define GAME_CARTRIDGE_SLOT_H_

#include "game/types.h"

/* Filled by Cartridge_WaitForLock, for CTRDGi_UnlockByProcessor. */
typedef struct {
    int wasLocked;              /* 0x0: this processor had the slot already */
    int irq;                    /* 0x4: from OS_DisableIrq */
} CartridgeLock;

/* The two waiting times in the memory control register, as they were. */
typedef struct {
    int first;                  /* 0x0: bits 2 and 3 */
    int second;                 /* 0x4: bit 4 */
} CartridgeAccessCycle;

/* gCtrdgInitState */
typedef struct {
    unsigned short infoIsReady; /* 0x0: set by CTRDGi_CallbackForInitModuleInfo */
    unsigned short lockId;      /* 0x2 */
} CartridgeWork;

/* The cartridge found at start-up. */
typedef struct {
    unsigned short moduleId;    /* 0x0: 0xffff for an empty slot */
    unsigned char unk02[3];     /* 0x2: the header's unkb5 */
    unsigned char isCartridge : 1; /* 0x5 (guess): the game code counts */
    unsigned char wasPulledOut : 1; /* the slot did not show the same codes later */
    unsigned char unk05_2 : 6;
    unsigned short makerCode;   /* 0x6 */
    unsigned int gameCode;      /* 0x8 */
} CartridgeInfo;

/* The start of a cartridge. The codes and the fixed value are public knowledge. */
typedef struct {
    unsigned char unk00[0xac];
    unsigned int gameCode;      /* 0xac */
    unsigned short makerCode;   /* 0xb0 */
    unsigned char fixedValue;   /* 0xb2: CARTRIDGE_FIXED_VALUE in every game */
    unsigned char unkb3[2];
    unsigned char unkb5[3];
    unsigned char unkb8[6];
    unsigned short moduleId;    /* 0xbe */
} CartridgeHeader;              /* 0xc0 bytes */

#define CARTRIDGE_FIXED_VALUE 0x96
#define CARTRIDGE_INFO ((CartridgeInfo *)0x027ffc30)

extern CartridgeWork gCtrdgInitState;

void Cartridge_WaitForLock(int lockId, CartridgeLock *lock);
void CTRDGi_UnlockByProcessor(int lockId, int *lock);
void CTRDGi_ChangeLatestAccessCycle(int *previous);
int CTRDGi_RestoreAccessCycle(CartridgeAccessCycle *previous);
int Cartridge_CheckIdentity(void);        /* the slot still shows the codes from start-up */
void Cartridge_SendFifoWord(int word);
void WaitByLoop(int count);

extern void CTRDG_Enable(int enabled);
extern void CTRDG_Init(void);
extern void CTRDG_TerminateForPulledOut(void);
extern void CTRDGi_CallbackForSetPhi(void);
extern void CTRDGi_PulledOutCallback(int unused, int value);
extern void *Cartridge_GetHeaderCopy(void);
extern unsigned int Cartridge_GetNonOptionBit(void);
extern void Cartridge_InitLock(void);
extern void Cartridge_InitSharedInfo(void);
extern void OSi_ReadCardRom32(u32 source, void *destination, int size);

extern int gCtrdgSharedInfoInitDone;    /* Cartridge_InitSharedInfo has run */
extern CartridgeHeader gCtrdgHeaderBuffer;
extern unsigned char gCartridgeHeader_Logo[];    /* gCtrdgHeaderBuffer from byte 4 */

#endif /* GAME_CARTRIDGE_SLOT_H_ */
