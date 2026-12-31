#ifndef GAME_CARTRIDGE_STATE_H_
#define GAME_CARTRIDGE_STATE_H_

struct CartridgeTaskThread;

/* added to every ROM address in CARDi_ReadRom */
extern int gCartridgeRomOffset;    /* the end of gCartridgeState, so of the thread's stack */
extern int gCartridgePulledOut;
extern int (*gCardPulledOutCallback)(void);
extern int gCardEnabled;
extern int data_021a9860;
extern int gCtrdgPulledOut;
extern int (*gCtrdgPulledOutCallback)(int);
extern int gCtrdgEnabled;
extern int gCtrdgInitialized;
extern struct CartridgeTaskThread gCtrdgTaskThreadMemory;

#endif /* GAME_CARTRIDGE_STATE_H_ */
