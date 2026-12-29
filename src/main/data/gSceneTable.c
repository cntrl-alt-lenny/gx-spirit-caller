#include "game/scene.h"

extern int Scene_RunGameReset(void);
extern int Ov004_RunWirelessScene(void);
extern int Duel_RunSelectScene(void);
extern int Duel_RunScene(void);
extern int Ov006_RunDeckEditScene(void);
extern int Ov006_RunSideExchangeScene(void);
extern int Ov006_RunTradeListScene(void);
extern int Ov006_RunDeckTuneScene(void);
extern int Ov006_RunRecipeViewScene(void);
extern int Ov006_RunLimitListScene(void);
extern int Ov006_RunCardListScene(void);
extern int Ov001_RunLogoScene(void);
extern int Scene_RunSoundTest(void);
extern int Ov011_RunMapScene(void);
extern int Ov012_RunRoomScene(void);
extern int Ov013_RunAcademyScene(void);
extern int Ov011_RunScriptScene(void);
extern int Ov008_RunPackShopScene(void);
extern int Ov010_RunTutorialScene(void);
extern int Ov010_RunPuzzleScene(void);
extern int Ov015_RunMailScene(void);
extern int Ov015_RunSendMailScene(void);
extern int Ov009_RunPasswordScene(void);
extern int Ov018_RunTitleScene(void);
extern int Ov021_RunCreditsScene(void);
extern int Ov022_RunGameOverScene(void);
extern int Ov019_RunDuelistListScene(void);
extern int Ov014_RunCharaMakeScene(void);
extern int Ov020_RunQuizScene(void);
extern int Ov020_RunQuizCheckScene(void);
extern int Ov016_RunFriendMenuScene(void);
extern int Ov017_RunClosetScene(void);
extern int Ov007_RunEffectViewerScene(void);
extern int Ov004_RunWifiScene(void);
extern int Ov004_RunWifiSettingsScene(void);
extern int Scene_RunFriendFill(void);
extern int Ov006_RunClearSaveScene(void);
extern int Scene_RunSaveReset(void);
extern int Scene_RunSave(void);
extern int Scene_RunLoad(void);
extern int Scene_RunGetAllCards(void);
extern int Scene_RunCardFlags(void);
extern int Scene_RunLanguageSwitch(void);

extern char data_020c3fb8[];
extern char data_020c4158[];
extern unsigned char gSceneNameWireless[];
extern char data_020c41c8[];
extern char data_020c3fe4[];
extern char data_020c4050[];
extern char data_020c4068[];
extern char data_020c40d8[];
extern unsigned char gSceneNameDeckTune[];
extern unsigned char gSceneNameRecipeView[];
extern char data_020c4074[];
extern char data_020c40f8[];
extern char data_020c3fa8[];
extern unsigned char gSceneNameSoundTest[];
extern char data_020c3fd0[];
extern char data_020c3ffc[];
extern char data_020c4044[];
extern char data_020c4080[];
extern char data_020c408c[];
extern unsigned char gSceneNameTutorial[];
extern char data_020c4098[];
extern char data_020c3fb0[];
extern char data_020c4020[];
extern char data_020c402c[];
extern char data_020c3fd8[];
extern char data_020c4038[];
extern char data_020c4168[];
extern char data_020c41dc[];
extern char data_020c405c[];
extern char data_020c3ff0[];
extern char data_020c41f0[];
extern char data_020c4108[];
extern unsigned char gSceneNameCloset[];
extern char data_020c41b8[];
extern char data_020c4014[];
extern char data_020c4008[];
extern char data_020c40a8[];
extern unsigned char gSceneNameSaveOnClear[];
extern char data_020c40c8[];
extern char data_020c3fc8[];
extern char data_020c3fc0[];
extern unsigned char gSceneNameGetAllCards[];
extern unsigned char gSceneNameCardFlags[];
extern char data_020c40b8[];

SceneEntry gSceneTable[] = {
    { Scene_Run, -1, -1, data_020c3fb8 },
    { Scene_RunGameReset, -1, -1, data_020c4158 },
    { Ov004_RunWirelessScene, 4, 1, (const char *)gSceneNameWireless },
    { Duel_RunSelectScene, -1, -1, data_020c41c8 },
    { Duel_RunScene, -1, -1, data_020c3fe4 },
    { Ov006_RunDeckEditScene, 5, 6, data_020c4050 },
    { Ov006_RunSideExchangeScene, 5, 6, data_020c4068 },
    { Ov006_RunTradeListScene, 5, 6, data_020c40d8 },
    { Ov006_RunDeckTuneScene, 5, 6, (const char *)gSceneNameDeckTune },
    { Ov006_RunRecipeViewScene, 5, 6, (const char *)gSceneNameRecipeView },
    { Ov006_RunLimitListScene, 5, 6, data_020c4074 },
    { Ov006_RunCardListScene, 5, 6, data_020c40f8 },
    { Ov001_RunLogoScene, 0, 1, data_020c3fa8 },
    { Scene_RunSoundTest, -1, -1, (const char *)gSceneNameSoundTest },
    { Ov011_RunMapScene, 11, 1, data_020c3fd0 },
    { Ov012_RunRoomScene, 12, 1, data_020c3ffc },
    { Ov013_RunAcademyScene, 13, 1, data_020c4044 },
    { Ov011_RunScriptScene, 11, 1, data_020c4080 },
    { Ov008_RunPackShopScene, 8, -1, data_020c408c },
    { Ov010_RunTutorialScene, 5, 10, (const char *)gSceneNameTutorial },
    { Ov010_RunPuzzleScene, 5, 10, data_020c4098 },
    { Ov015_RunMailScene, 5, 15, data_020c3fb0 },
    { Ov015_RunSendMailScene, 5, 15, data_020c4020 },
    { Ov009_RunPasswordScene, 9, -1, data_020c402c },
    { Ov018_RunTitleScene, 18, -1, data_020c3fd8 },
    { Ov021_RunCreditsScene, 21, -1, data_020c4038 },
    { Ov022_RunGameOverScene, 22, -1, data_020c4168 },
    { Ov019_RunDuelistListScene, 5, 19, data_020c41dc },
    { Ov014_RunCharaMakeScene, 5, 14, data_020c405c },
    { Ov020_RunQuizScene, 20, -1, data_020c3ff0 },
    { Ov020_RunQuizCheckScene, 20, -1, data_020c41f0 },
    { Ov016_RunFriendMenuScene, 5, 16, data_020c4108 },
    { Ov017_RunClosetScene, 5, 17, (const char *)gSceneNameCloset },
    { Ov007_RunEffectViewerScene, 5, 7, data_020c41b8 },
    { Ov004_RunWifiScene, 4, 1, data_020c4014 },
    { Ov004_RunWifiSettingsScene, 4, 1, data_020c4008 },
    { Scene_RunFriendFill, -1, -1, data_020c40a8 },
    { Ov006_RunClearSaveScene, 5, 6, (const char *)gSceneNameSaveOnClear },
    { Scene_RunSaveReset, -1, -1, data_020c40c8 },
    { Scene_RunSave, -1, -1, data_020c3fc8 },
    { Scene_RunLoad, -1, -1, data_020c3fc0 },
    { Scene_RunGetAllCards, -1, -1, (const char *)gSceneNameGetAllCards },
    { Scene_RunCardFlags, -1, -1, (const char *)gSceneNameCardFlags },
    { Scene_RunLanguageSwitch, -1, -1, data_020c40b8 },
};
