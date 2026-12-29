#ifndef GAME_GX_BANKS_H_
#define GAME_GX_BANKS_H_

extern unsigned short gGxVramLockId;
extern int gGX_LoadBgExtPlttBank;
extern int gGxBgExtPlttLoadAddress;
extern int gGxBgExtPlttStartOffset;
extern int gObjExtPlttAddress;
extern int gGxObjExtPlttBank;
extern int gGxTexPlttLoadBank;
extern unsigned short gGxVramSubBgExtPlttBank[];
extern unsigned short gVramBankState_SubObjExtPltt[];
extern int gGxSubBgExtPlttSavedBank;
extern int gGxSubObjExtPlttLoadBank;
extern unsigned short gGxArm7VramBanks[];
extern unsigned short gVramBankState_Bg[];
extern unsigned short gVramBankState_BgExtPltt[];
extern unsigned short gVramBankState_ClearImage[];
extern unsigned short gGxVramObjBank[];
extern unsigned short gVramBankState_ObjExtPltt[];
extern unsigned short gVramBankState_SubBg[];
extern unsigned short gGxVramSubObjBank[];
extern unsigned short gVramBankState_Texture[];
extern unsigned short gVramBankState_TexturePltt[];

#endif /* GAME_GX_BANKS_H_ */
