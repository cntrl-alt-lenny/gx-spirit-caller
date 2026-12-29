#include "../../game/scene_labels.h"
#include "../../game/scene_names.h"
#include "../../game/scene.h"

extern int Scene_RunGameReset(void);
extern int Duel_RunSelectScene(void);
extern int Duel_RunScene(void);
extern int Ov006_RunDeckEditScene(void);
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
extern int Ov015_RunMailScene(void);
extern int Ov015_RunSendMailScene(void);
extern int Ov018_RunTitleScene(void);
extern int Ov022_RunGameOverScene(void);
extern int Ov019_RunDuelistListScene(void);
extern int Ov014_RunCharaMakeScene(void);
extern int Ov020_RunQuizScene(void);
extern int Ov020_RunQuizCheckScene(void);
extern int Ov016_RunFriendMenuScene(void);
extern int Ov017_RunClosetScene(void);
extern int Ov007_RunEffectViewerScene(void);
extern int Ov004_RunWifiSettingsScene(void);
extern int Scene_RunFriendFill(void);
extern int Ov006_RunClearSaveScene(void);
extern int Scene_RunSaveReset(void);
extern int Scene_RunSave(void);
extern int Scene_RunLoad(void);
extern int Scene_RunGetAllCards(void);
extern int Scene_RunCardFlags(void);
extern int Scene_RunLanguageSwitch(void);

SceneEntry gSceneTable[] = {
    { Scene_Run, -1, -1, gSceneNameGame },
    { Scene_RunGameReset, -1, -1, gSceneNameGameReset },
    { Ov004_RunWirelessScene, 4, 1, gSceneNameWireless },
    { Duel_RunSelectScene, -1, -1, gSceneNameDuelSelect },
    { Duel_RunScene, -1, -1, gSceneNameDuel },
    { Ov006_RunDeckEditScene, 5, 6, gSceneNameDeckEdit },
    { Ov006_RunSideExchangeScene, 5, 6, gSceneNameSideExchange },
    { Ov006_RunTradeListScene, 5, 6, gSceneNameTradeList },
    { Ov006_RunDeckTuneScene, 5, 6, gSceneNameDeckTune },
    { Ov006_RunRecipeViewScene, 5, 6, gSceneNameRecipeView },
    { Ov006_RunLimitListScene, 5, 6, gSceneNameLimitList },
    { Ov006_RunCardListScene, 5, 6, gSceneNameCardList },
    { Ov001_RunLogoScene, 0, 1, gSceneNameLogo },
    { Scene_RunSoundTest, -1, -1, gSceneNameSoundTest },
    { Ov011_RunMapScene, 11, 1, gSceneNameMap },
    { Ov012_RunRoomScene, 12, 1, gSceneNameRoom },
    { Ov013_RunAcademyScene, 13, 1, gSceneNameAcademy },
    { Ov011_RunScriptScene, 11, 1, gSceneNameScript },
    { Ov008_RunPackShopScene, 8, -1, gSceneNamePackShop },
    { Ov010_RunTutorialScene, 5, 10, gSceneNameTutorial },
    { Ov010_RunPuzzleScene, 5, 10, gSceneNamePuzzle },
    { Ov015_RunMailScene, 5, 15, gSceneNameMail },
    { Ov015_RunSendMailScene, 5, 15, gSceneNameSendMail },
    { Ov009_RunPasswordScene, 9, -1, gSceneNamePassword },
    { Ov018_RunTitleScene, 18, -1, gSceneNameTitle },
    { Ov021_RunCreditsScene, 21, -1, gSceneNameCredits },
    { Ov022_RunGameOverScene, 22, -1, gSceneNameGameOver },
    { Ov019_RunDuelistListScene, 5, 19, gSceneNameDuelistList },
    { Ov014_RunCharaMakeScene, 5, 14, gSceneNameCharaMake },
    { Ov020_RunQuizScene, 20, -1, gSceneNameQuiz },
    { Ov020_RunQuizCheckScene, 20, -1, gSceneNameQuizCheck },
    { Ov016_RunFriendMenuScene, 5, 16, gSceneNameFriendMenu },
    { Ov017_RunClosetScene, 5, 17, gSceneNameCloset },
    { Ov007_RunEffectViewerScene, 5, 7, gSceneNameEffectViewer },
    { Ov004_RunWifiScene, 4, 1, gSceneNameWifi },
    { Ov004_RunWifiSettingsScene, 4, 1, gSceneNameWifiSettings },
    { Scene_RunFriendFill, -1, -1, gSceneNameFriendFill },
    { Ov006_RunClearSaveScene, 5, 6, gSceneNameSaveOnClear },
    { Scene_RunSaveReset, -1, -1, gSceneNameSaveReset },
    { Scene_RunSave, -1, -1, gSceneNameSave },
    { Scene_RunLoad, -1, -1, gSceneNameLoad },
    { Scene_RunGetAllCards, -1, -1, gSceneNameGetAllCards },
    { Scene_RunCardFlags, -1, -1, gSceneNameCardFlags },
    { Scene_RunLanguageSwitch, -1, -1, gSceneNameLanguageSwitch },
};
