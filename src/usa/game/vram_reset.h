#ifndef GAME_VRAM_RESET_H_
#define GAME_VRAM_RESET_H_

/* Release video memory banks and return their previous assignment. */

extern int GX_ResetBankForSubBGExtPltt(void);
extern int GX_ResetBankForSubOBJExtPltt(void);
extern int Vram_ResetBgBanks(void);
extern int Vram_ResetBgExtPaletteBanks(void);
extern int Vram_ResetClearImageBanks(void);
extern int Vram_ResetObjBanks(void);
extern int Vram_ResetObjExtPaletteBanks(void);
extern int Vram_ResetSubBgBanks(void);
extern int Vram_ResetSubObjBanks(void);
extern int Vram_ResetTextureBanks(void);
extern int Vram_ResetTexturePaletteBanks(void);
extern unsigned short resetBankForX_(unsigned short *p);

#endif /* GAME_VRAM_RESET_H_ */
