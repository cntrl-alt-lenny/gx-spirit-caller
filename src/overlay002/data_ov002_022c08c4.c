/* data_ov002_022c08c4: the effects that start by themselves, for a card on the field.
 * Sorted by card number; func_ov002_02257464 searches it. */
#include "game/ov002_card_tables.h"

extern CardFunction func_ov002_021e75a8;
extern CardFunction func_ov002_021e76b4;
extern CardFunction func_ov002_021e7748;
extern CardFunction func_ov002_021e77fc;
extern CardFunction func_ov002_021e7868;
extern CardFunction func_ov002_021e8a18;
extern CardFunction func_ov002_021e8bc4;
extern CardFunction func_ov002_021e8cb4;
extern CardFunction func_ov002_021e8dd4;
extern CardFunction func_ov002_021e8fcc;
extern CardFunction func_ov002_021e96a0;
extern CardFunction func_ov002_021e97bc;
extern CardFunction func_ov002_021e9860;
extern CardFunction func_ov002_021e99a4;
extern CardFunction func_ov002_021e9a44;
extern CardFunction func_ov002_021e9ac4;
extern CardFunction func_ov002_021e9e58;
extern CardFunction func_ov002_021ea044;
extern CardFunction func_ov002_021ea1b4;
extern CardFunction func_ov002_021eac30;
extern CardFunction Ov002_FitsSlotEctoplasmer;
extern CardFunction func_ov002_021ead68;
extern CardFunction Ov002_FitsSlotCyberRaider;
extern CardFunction func_ov002_021eb300;
extern CardFunction func_ov002_021eb704;
extern CardFunction func_ov002_021eb8c8;
extern CardFunction func_ov002_021eb964;
extern CardFunction func_ov002_021eba34;
extern CardFunction func_ov002_021ebe88;
extern CardFunction func_ov002_021ec1a4;
extern CardFunction Ov002_FitsSlotGearfriedTheIronKnight;
extern CardFunction func_ov002_021ed090;
extern CardFunction func_ov002_021ed138;
extern CardFunction func_ov002_021ed604;
extern CardFunction Ov002_FitsSlotAncientLamp;
extern CardFunction func_ov002_021edc38;
extern CardFunction func_ov002_021edce8;
extern CardFunction Ov002_FitsSlotBlindDestruction;
extern CardFunction Ov002_FitsSlotGuardianSphinx;
extern CardFunction func_ov002_021ee9fc;
extern CardFunction Ov002_FitsSlotTheLastWarriorFromAnotherPlanet;
extern CardFunction func_ov002_021eef88;
extern CardFunction func_ov002_021ef5a0;
extern CardFunction func_ov002_021f0028;
extern CardFunction func_ov002_021f020c;
extern CardFunction func_ov002_021f0624;
extern CardFunction func_ov002_021f0a54;
extern CardFunction func_ov002_021f0eb4;
extern CardFunction func_ov002_021f1170;
extern CardFunction func_ov002_021f11f4;
extern CardFunction func_ov002_021f15a8;
extern CardFunction func_ov002_021f162c;
extern CardFunction func_ov002_021f16d4;
extern CardFunction func_ov002_021f1898;
extern CardFunction func_ov002_021f192c;
extern CardFunction func_ov002_021f198c;
extern CardFunction func_ov002_021f1ad8;
extern CardFunction func_ov002_021f1bac;
extern CardFunction Ov002_FitsSlotDarkScorpionChickTheYellow;
extern CardFunction func_ov002_021f1dc8;
extern CardFunction func_ov002_021f2710;
extern CardFunction func_ov002_021f2bbc;
extern CardFunction func_ov002_021f2ca8;
extern CardFunction func_ov002_021f49d0;
extern CardFunction func_ov002_021f4a84;
extern CardFunction func_ov002_021f4df4;
extern CardFunction func_ov002_021f4ea8;
extern CardFunction func_ov002_021f4ed0;
extern CardFunction func_ov002_021f5090;
extern CardFunction func_ov002_021f51b8;
extern CardFunction func_ov002_021f51dc;
extern CardFunction Ov002_StartJigenBakudan;
extern CardFunction func_ov002_021f5824;
extern CardFunction func_ov002_021f634c;
extern CardFunction func_ov002_021f677c;
extern CardFunction func_ov002_021f67d0;
extern CardFunction func_ov002_021f7798;
extern CardFunction func_ov002_021f781c;
extern CardFunction Ov002_StartDarkRoomOfNightmare;
extern CardFunction func_ov002_021f8180;
extern CardFunction func_ov002_021f862c;
extern CardFunction func_ov002_021f8760;
extern CardFunction Ov002_StartHeartOfTheUnderdog;
extern CardFunction Ov002_StartDarkMagicianOfChaos;
extern CardFunction Ov002_StartSkullDescoveryKnight;
extern CardFunction func_ov002_021f92d0;
extern CardFunction func_ov002_021f9434;
extern CardFunction func_ov002_021f95f8;
extern CardFunction func_ov002_021f980c;
extern CardFunction Ov002_StartSilentMagicianLV4;
extern CardFunction func_ov002_021fa77c;
extern CardFunction func_ov002_021faa6c;
extern CardFunction func_ov002_021facbc;
extern CardFunction func_ov002_021fb114;
extern CardFunction func_ov002_021fb21c;
extern CardFunction func_ov002_021fb640;
extern CardFunction func_ov002_021fbba8;
extern CardFunction func_ov002_021ff320;
extern CardFunction func_ov002_021ff3bc;
extern CardFunction func_ov002_021ff400;
extern CardFunction func_ov002_021ff500;
extern CardFunction func_ov002_021ff690;
extern CardFunction func_ov002_021ff87c;
extern CardFunction func_ov002_021ff954;
extern CardFunction func_ov002_021ff9a8;
extern CardFunction Ov002_CanActivateJigenBakudan;
extern CardFunction func_ov002_02200084;
extern CardFunction func_ov002_022000e4;
extern CardFunction func_ov002_022003c4;
extern CardFunction func_ov002_02200748;
extern CardFunction Ov002_CanActivateAppropriate;
extern CardFunction Ov002_CanActivateInspection;
extern CardFunction func_ov002_022021b8;
extern CardFunction Ov002_CanActivateTheEyeOfTruth;
extern CardFunction Ov002_CanActivateSliferTheSkyDragon;
extern CardFunction Ov002_CanActivateTheWingedDragonOfRa;
extern CardFunction Ov002_CanActivateKingTigerWanghu;
extern CardFunction Ov002_CanActivateKineticSoldier;
extern CardFunction Ov002_CanActivateFairyBox;
extern CardFunction func_ov002_02202c8c;
extern CardFunction func_ov002_022036a8;
extern CardFunction func_ov002_022036f0;
extern CardFunction Ov002_CanActivateDestinyBoard;
extern CardFunction func_ov002_02203930;
extern CardFunction func_ov002_02203aec;
extern CardFunction func_ov002_02203e2c;
extern CardFunction Ov002_CanActivateLifeAbsorbingMachine;
extern CardFunction func_ov002_0220419c;
extern CardFunction func_ov002_022046c4;
extern CardFunction Ov002_CanActivateSpiritsInvitation;
extern CardFunction func_ov002_02204b68;
extern CardFunction func_ov002_02204c88;
extern CardFunction func_ov002_02204cb8;
extern CardFunction Ov002_CanActivateMirageOfNightmare;
extern CardFunction Ov002_CanActivateOrdealOfATraveler;
extern CardFunction func_ov002_02205278;
extern CardFunction func_ov002_02205508;
extern CardFunction Ov002_CanActivateGravekeepersAssailant;
extern CardFunction func_ov002_022055fc;
extern CardFunction func_ov002_022056ac;
extern CardFunction func_ov002_02205cfc;
extern CardFunction func_ov002_02205dc8;
extern CardFunction Ov002_CanActivateShinatoKingOfAHigherPlane;
extern CardFunction func_ov002_02206d10;
extern CardFunction func_ov002_0220717c;
extern CardFunction func_ov002_02207250;
extern CardFunction func_ov002_022072d0;
extern CardFunction func_ov002_0220736c;
extern CardFunction func_ov002_0220767c;
extern CardFunction func_ov002_02207984;
extern CardFunction func_ov002_02207a70;
extern CardFunction func_ov002_02208004;
extern CardFunction Ov002_CanActivateSkullDescoveryKnight;
extern CardFunction func_ov002_022084e0;
extern CardFunction func_ov002_022085a0;
extern CardFunction Ov002_CanActivateTheFirstSarcophagus;
extern CardFunction Ov002_CanActivateHumanWaveTactics;
extern CardFunction func_ov002_0220888c;
extern CardFunction func_ov002_02208a5c;
extern CardFunction func_ov002_02208b68;
extern CardFunction func_ov002_02208bb0;
extern CardFunction func_ov002_02208bd4;
extern CardFunction func_ov002_02208bfc;
extern CardFunction func_ov002_02208f00;
extern CardFunction func_ov002_02208f74;
extern CardFunction Ov002_CanActivateOjamaKing;
extern CardFunction func_ov002_02209130;
extern CardFunction func_ov002_02209340;
extern CardFunction Ov002_CanActivateSilentSwordsmanLV5;
extern CardFunction Ov002_CanActivateSilentMagicianLV4;
extern CardFunction func_ov002_02209e50;
extern CardFunction func_ov002_0220a434;
extern CardFunction func_ov002_0220a744;
extern CardFunction Ov002_CanActivateElementalHeroBubbleman;
extern CardFunction func_ov002_0220aeb0;
extern CardFunction Ov002_CanActivateDesFrog;
extern CardFunction func_ov002_0220b258;
extern CardFunction func_ov002_0220b5e0;
extern CardFunction func_ov002_0220b840;
extern CardFunction func_ov002_0220ba94;
extern CardFunction func_ov002_0220bafc;
extern CardFunction func_ov002_0220c474;
extern CardFunction func_ov002_0220c4e8;
extern CardFunction func_ov002_0220c5fc;
extern CardFunction Ov002_CanActivateElementalHeroErikshieler;
extern CardFunction func_ov002_0220cdb0;
extern CardFunction func_ov002_0220ce90;
extern CardFunction func_ov002_0220d070;
extern CardFunction func_ov002_0220d43c;
extern CardFunction func_ov002_0220d5f4;
extern CardFunction func_ov002_0220d638;
extern CardFunction Ov002_CanActivateCyberdarkKeel;
extern CardFunction func_ov002_0220d974;
extern CardFunction func_ov002_0220daa0;
extern CardFunction func_ov002_0220db18;
extern CardFunction func_ov002_0220e74c;
extern CardFunction func_ov002_0220e75c;
extern CardFunction func_ov002_02210104;
extern CardFunction func_ov002_0221074c;
extern CardFunction func_ov002_02210810;
extern CardFunction func_ov002_02211174;
extern CardFunction func_ov002_022112f8;
extern CardFunction Ov002_ResolveCastleOfDarkIllusions;
extern CardFunction func_ov002_022115cc;
extern CardFunction func_ov002_02211708;
extern CardFunction func_ov002_022117e0;
extern CardFunction func_ov002_02211808;
extern CardFunction func_ov002_02211824;
extern CardFunction func_ov002_022119bc;
extern CardFunction func_ov002_02211a74;
extern CardFunction func_ov002_02211b64;
extern CardFunction func_ov002_022123fc;
extern CardFunction func_ov002_022128a4;
extern CardFunction func_ov002_02212954;
extern CardFunction Ov002_ResolveTheBistroButcher;
extern CardFunction func_ov002_02212b58;
extern CardFunction func_ov002_02212bc4;
extern CardFunction func_ov002_02212c64;
extern CardFunction func_ov002_02212ce8;
extern CardFunction func_ov002_02212d98;
extern CardFunction func_ov002_02212e8c;
extern CardFunction Ov002_ResolveMorphingJar;
extern CardFunction func_ov002_02212fbc;
extern CardFunction Ov002_ResolveHirosShadowScout;
extern CardFunction func_ov002_02213188;
extern CardFunction func_ov002_02213244;
extern CardFunction func_ov002_02213f9c;
extern CardFunction Ov002_ResolveJigenBakudan;
extern CardFunction func_ov002_02214394;
extern CardFunction func_ov002_022145ec;
extern CardFunction func_ov002_02214720;
extern CardFunction Ov002_ResolveCyberRaider;
extern CardFunction Ov002_ResolveParasiteParacide;
extern CardFunction Ov002_ResolveLittleWinguard;
extern CardFunction Ov002_ResolveDrillBug;
extern CardFunction func_ov002_02214c58;
extern CardFunction func_ov002_02214cb8;
extern CardFunction Ov002_ResolveCopycat;
extern CardFunction func_ov002_022153bc;
extern CardFunction Ov002_ResolveEctoplasmer;
extern CardFunction func_ov002_02216180;
extern CardFunction func_ov002_02216424;
extern CardFunction func_ov002_0221669c;
extern CardFunction func_ov002_02216dd0;
extern CardFunction func_ov002_0221716c;
extern CardFunction func_ov002_022172f0;
extern CardFunction func_ov002_02217638;
extern CardFunction func_ov002_02217b30;
extern CardFunction Ov002_ResolveCyberJar;
extern CardFunction func_ov002_02218068;
extern CardFunction func_ov002_022183b8;
extern CardFunction func_ov002_02218740;
extern CardFunction Ov002_ResolveForcedRequisition;
extern CardFunction Ov002_ResolveInspection;
extern CardFunction Ov002_ResolveMorphingJar2;
extern CardFunction func_ov002_02219f7c;
extern CardFunction func_ov002_0221a118;
extern CardFunction func_ov002_0221ad08;
extern CardFunction Ov002_ResolveTheWingedDragonOfRa;
extern CardFunction func_ov002_0221af10;
extern CardFunction func_ov002_0221af90;
extern CardFunction func_ov002_0221b5ac;
extern CardFunction Ov002_ResolveSlateWarrior;
extern CardFunction func_ov002_0221b6d4;
extern CardFunction Ov002_ResolveMucusYolk;
extern CardFunction Ov002_ResolveRigrasLeever;
extern CardFunction Ov002_ResolveRocketWarrior;
extern CardFunction Ov002_ResolveFairyBox;
extern CardFunction func_ov002_0221d288;
extern CardFunction func_ov002_0221d934;
extern CardFunction func_ov002_0221e194;
extern CardFunction func_ov002_0221e650;
extern CardFunction func_ov002_0221eda8;
extern CardFunction Ov002_ResolveDestinyBoard;
extern CardFunction func_ov002_02220038;
extern CardFunction func_ov002_02220100;
extern CardFunction func_ov002_02220340;
extern CardFunction Ov002_ResolveGilasaurus;
extern CardFunction func_ov002_0222054c;
extern CardFunction func_ov002_022205f8;
extern CardFunction Ov002_ResolveBlindDestruction;
extern CardFunction Ov002_ResolveLifeAbsorbingMachine;
extern CardFunction func_ov002_02221d4c;
extern CardFunction func_ov002_02221ed0;
extern CardFunction func_ov002_02221f9c;
extern CardFunction func_ov002_02221fc0;
extern CardFunction Ov002_ResolveFiberJar;
extern CardFunction func_ov002_02222cac;
extern CardFunction Ov002_ResolveOminousFortunetelling;
extern CardFunction Ov002_ResolveSpiritsInvitation;
extern CardFunction func_ov002_02223b74;
extern CardFunction func_ov002_02223d48;
extern CardFunction Ov002_ResolveGuardianSphinx;
extern CardFunction func_ov002_02223e2c;
extern CardFunction func_ov002_02223f18;
extern CardFunction Ov002_ResolveDonZaloog;
extern CardFunction Ov002_ResolveMirageOfNightmare;
extern CardFunction Ov002_ResolveOrdealOfATraveler;
extern CardFunction func_ov002_022245d8;
extern CardFunction Ov002_ResolveNeedleWall;
extern CardFunction func_ov002_02225274;
extern CardFunction func_ov002_02225420;
extern CardFunction func_ov002_0222548c;
extern CardFunction func_ov002_0222623c;
extern CardFunction func_ov002_02226838;
extern CardFunction func_ov002_02226be0;
extern CardFunction func_ov002_02226cd0;
extern CardFunction func_ov002_02226d00;
extern CardFunction func_ov002_02227c4c;
extern CardFunction func_ov002_02227ce8;
extern CardFunction Ov002_ResolveCliffTheTrapRemover;
extern CardFunction Ov002_ResolveApprenticeMagician;
extern CardFunction func_ov002_02227e0c;
extern CardFunction Ov002_ResolveSenriEye;
extern CardFunction func_ov002_02228418;
extern CardFunction func_ov002_022284b4;
extern CardFunction Ov002_ResolveDarkScorpionChickTheYellow;
extern CardFunction func_ov002_02229574;
extern CardFunction Ov002_ResolveDarkScorpionGorgTheStrong;
extern CardFunction Ov002_ResolveDarkScorpionMeanaeTheThorn;
extern CardFunction func_ov002_0222a3e0;
extern CardFunction Ov002_ResolveSasukeSamurai3;
extern CardFunction func_ov002_0222a9d0;
extern CardFunction Ov002_ResolveStumbling;
extern CardFunction func_ov002_0222b030;
extern CardFunction Ov002_ResolveTowerOfBabel;
extern CardFunction func_ov002_0222b8b8;
extern CardFunction func_ov002_0222b954;
extern CardFunction func_ov002_0222ba38;
extern CardFunction func_ov002_0222c00c;
extern CardFunction Ov002_ResolveDangerousMachineTYPE6;
extern CardFunction func_ov002_0222c48c;
extern CardFunction Ov002_ResolveWeaponChange;
extern CardFunction func_ov002_0222ce30;
extern CardFunction Ov002_ResolveSkullDescoveryKnight;
extern CardFunction func_ov002_0222cfbc;
extern CardFunction func_ov002_0222d1a0;
extern CardFunction func_ov002_0222d230;
extern CardFunction func_ov002_0222d39c;
extern CardFunction Ov002_ResolveTheFirstSarcophagus;
extern CardFunction Ov002_ResolveHumanWaveTactics;
extern CardFunction func_ov002_0222e5e4;
extern CardFunction func_ov002_0222edb0;
extern CardFunction func_ov002_0222edd8;
extern CardFunction func_ov002_0222f43c;
extern CardFunction Ov002_ResolveGreed;
extern CardFunction Ov002_ResolveSilentMagicianLV4;
extern CardFunction Ov002_ResolveMysticSwordsmanLV6;
extern CardFunction Ov002_ResolveSasukeSamurai4;
extern CardFunction Ov002_ResolveThestalosTheFirestormMonarch;
extern CardFunction func_ov002_0222fea4;
extern CardFunction func_ov002_0222ff24;
extern CardFunction func_ov002_0222ffc0;
extern CardFunction func_ov002_02230c18;
extern CardFunction func_ov002_02230cdc;
extern CardFunction func_ov002_02231250;
extern CardFunction func_ov002_022316a8;
extern CardFunction func_ov002_02231a3c;
extern CardFunction func_ov002_02231b88;
extern CardFunction func_ov002_02231dec;
extern CardFunction func_ov002_022321e0;
extern CardFunction func_ov002_02232b60;
extern CardFunction func_ov002_02232c84;
extern CardFunction Ov002_ResolveDesFrog;
extern CardFunction Ov002_ResolvePrepareToStrikeBack;
extern CardFunction func_ov002_022339f4;
extern CardFunction func_ov002_0223405c;
extern CardFunction func_ov002_022344a0;
extern CardFunction Ov002_ResolveWhiteHornsD;
extern CardFunction func_ov002_02235948;
extern CardFunction func_ov002_02235a78;
extern CardFunction func_ov002_02235b74;
extern CardFunction func_ov002_02235d78;
extern CardFunction func_ov002_02235e0c;
extern CardFunction Ov002_ResolveElementalHeroErikshieler;
extern CardFunction func_ov002_02236cc4;
extern CardFunction func_ov002_02236d58;
extern CardFunction Ov002_ResolveDestinyHeroDreadmaster;
extern CardFunction func_ov002_02237994;
extern CardFunction func_ov002_02237bc0;
extern CardFunction func_ov002_02237d38;
extern CardFunction func_ov002_02237d60;
extern CardFunction func_ov002_02237e00;
extern CardFunction Ov002_ResolveChimeratechOverdragon;
extern CardFunction func_ov002_02238578;
extern CardFunction func_ov002_02238684;
extern CardFunction func_ov002_0223876c;
extern CardFunction func_ov002_02238820;
extern CardFunction func_ov002_02238cb4;
extern CardFunction func_ov002_022391d8;
extern CardFunction Ov002_ResolveElementalHeroAirman;
extern CardFunction func_ov002_022395e8;
extern CardFunction func_ov002_0223965c;
extern CardFunction func_ov002_0223976c;
extern CardFunction Ov002_ResolveCyberdarkKeel;
extern CardFunction func_ov002_02239d94;
extern CardFunction Ov002_ResolveAncientGearFist;
extern CardFunction func_ov002_0223a118;
extern CardFunction Ov002_ResolveLightLaser;
extern CardFunction Ov002_CanActivateFutureFusion;
extern CardFunction func_ov002_0223d1ec;
extern CardFunction func_ov002_0223f684;
extern CardFunction func_ov002_0223fa20;
extern CardFunction func_ov002_0223fd2c;
extern CardFunction func_ov002_0223fdb4;
extern CardFunction Ov002_ChoosePenguinSoldier;
extern CardFunction func_ov002_02240650;
extern CardFunction func_ov002_02240cec;
extern CardFunction func_ov002_022414ec;
extern CardFunction func_ov002_02241a14;
extern CardFunction func_ov002_02241bc4;
extern CardFunction func_ov002_022427ec;
extern CardFunction func_ov002_02242c40;
extern CardFunction func_ov002_02242e0c;
extern CardFunction func_ov002_02242e30;
extern CardFunction func_ov002_02242e50;
extern CardFunction func_ov002_022435a8;
extern CardFunction func_ov002_022437b4;
extern CardFunction func_ov002_022438e0;
extern CardFunction func_ov002_02243ae4;
extern CardFunction Ov002_ChooseOjamaKing;
extern CardFunction func_ov002_022440d8;
extern CardFunction func_ov002_02244284;
extern CardFunction func_ov002_022447d4;
extern CardFunction func_ov002_02244a74;
extern CardFunction Ov002_ChooseCyberdarkKeel;
extern CardFunction func_ov002_0225745c;

const CardEffect data_ov002_022c08c4[477] = {
    { 0x0fce, func_ov002_02211174, 0, func_ov002_0225745c, 0, 0 },
    { 0x0ff9, Ov002_ResolveCastleOfDarkIllusions, 0, func_ov002_0225745c, 0, 0 },
    { 0x0ffa, func_ov002_022115cc, func_ov002_021e75a8, func_ov002_0225745c, 0, func_ov002_0223f684 },
    { 0x1005, func_ov002_02212b58, func_ov002_021e76b4, 0, 0, func_ov002_0223f684 },
    { 0x100c, func_ov002_02211708, 0, func_ov002_0225745c, 0, func_ov002_0223fa20 },
    { 0x1018, func_ov002_022117e0, 0, 0, 0, 0 },
    { 0x101e, func_ov002_0220e74c, func_ov002_021e7748, 0, 0, func_ov002_0223f684 },
    { 0x1048, func_ov002_02211808, 0, func_ov002_0225745c, 0, 0 },
    { 0x104c, func_ov002_02210104, 0, 0, 0, 0 },
    { 0x1051, func_ov002_02211824, 0, func_ov002_0225745c, 0, 0 },
    { 0x1082, func_ov002_0221074c, 0, 0, 0, 0 },
    { 0x1086, func_ov002_022115cc, func_ov002_021e75a8, func_ov002_0225745c, 0, func_ov002_0223f684 },
    { 0x10a6, func_ov002_022119bc, 0, 0, 0, 0 },
    { 0x10b0, func_ov002_02210104, 0, func_ov002_0225745c, 0, 0 },
    { 0x1147, func_ov002_022123fc, func_ov002_021e8bc4, func_ov002_021ff87c, func_ov002_021f4ea8, func_ov002_0223fdb4 },
    { 0x1152, func_ov002_02211708, 0, func_ov002_0225745c, 0, func_ov002_0223fa20 },
    { 0x1174, func_ov002_022128a4, 0, func_ov002_0225745c, func_ov002_021f4ed0, 0 },
    { 0x117b, func_ov002_022115cc, func_ov002_021e8cb4, func_ov002_0225745c, 0, func_ov002_0223f684 },
    { 0x118a, func_ov002_02210104, 0, 0, 0, 0 },
    { 0x1190, func_ov002_02210104, 0, func_ov002_0225745c, func_ov002_021f5090, 0 },
    { 0x1197, func_ov002_02212954, 0, 0, 0, 0 },
    { 0x119a, func_ov002_0220e74c, func_ov002_021e8dd4, 0, 0, func_ov002_0223f684 },
    { 0x119b, func_ov002_0220e74c, func_ov002_021e99a4, func_ov002_0225745c, 0, func_ov002_0223f684 },
    { 0x11b1, Ov002_ResolveTheBistroButcher, 0, 0, 0, 0 },
    { 0x11c2, func_ov002_0221074c, 0, func_ov002_0225745c, 0, 0 },
    { 0x11c3, func_ov002_02212b58, func_ov002_021e9a44, func_ov002_0225745c, 0, func_ov002_0223f684 },
    { 0x11c9, func_ov002_02210104, 0, 0, 0, 0 },
    { 0x11cf, func_ov002_02212bc4, 0, func_ov002_021ff954, func_ov002_021f51b8, 0 },
    { 0x11d8, func_ov002_02212c64, 0, func_ov002_0225745c, 0, 0 },
    { 0x11ea, func_ov002_02212ce8, func_ov002_021f15a8, 0, func_ov002_021f4a84, func_ov002_0223f684 },
    { 0x11ed, func_ov002_02212d98, 0, func_ov002_0225745c, 0, 0 },
    { 0x11f0, func_ov002_02212e8c, func_ov002_021ea044, func_ov002_0225745c, 0, func_ov002_0223fdb4 },
    { 0x11f5, Ov002_ResolveMorphingJar, 0, func_ov002_0225745c, 0, 0 },
    { 0x1200, func_ov002_02212fbc, func_ov002_021e9a44, func_ov002_0225745c, 0, Ov002_ChoosePenguinSoldier },
    { 0x1209, Ov002_ResolveHirosShadowScout, 0, func_ov002_0225745c, 0, 0 },
    { 0x120e, func_ov002_02213188, 0, 0, 0, 0 },
    { 0x1227, func_ov002_02213244, func_ov002_021e7868, func_ov002_021ff9a8, func_ov002_021f51dc, func_ov002_0223f684 },
    { 0x1280, func_ov002_02213f9c, func_ov002_021eac30, func_ov002_0225745c, 0, func_ov002_02240650 },
    { 0x1282, Ov002_ResolveJigenBakudan, 0, Ov002_CanActivateJigenBakudan, Ov002_StartJigenBakudan, 0 },
    { 0x1286, func_ov002_02214394, 0, func_ov002_02200084, 0, 0 },
    { 0x128a, func_ov002_02213f9c, func_ov002_021e77fc, 0, 0, func_ov002_02240650 },
    { 0x128e, func_ov002_02227c4c, 0, 0, 0, 0 },
    { 0x1293, func_ov002_022145ec, 0, 0, func_ov002_021f4a84, 0 },
    { 0x1298, Ov002_ResolveCyberRaider, Ov002_FitsSlotCyberRaider, 0, func_ov002_021f5824, func_ov002_0223f684 },
    { 0x129a, func_ov002_02210104, 0, 0, 0, 0 },
    { 0x12a0, func_ov002_022245d8, 0, func_ov002_02209130, 0, 0 },
    { 0x12a1, Ov002_ResolveParasiteParacide, 0, func_ov002_0225745c, 0, 0 },
    { 0x12a3, Ov002_ResolveLittleWinguard, 0, 0, func_ov002_021f4a84, 0 },
    { 0x12a7, Ov002_ResolveDrillBug, 0, func_ov002_021ff500, func_ov002_021f4a84, 0 },
    { 0x12a9, func_ov002_02214c58, func_ov002_021e97bc, func_ov002_0225745c, 0, func_ov002_0223f684 },
    { 0x12ac, func_ov002_02220038, 0, 0, 0, 0 },
    { 0x12b1, func_ov002_0220e75c, Ov002_FitsSlotTheLastWarriorFromAnotherPlanet, 0, 0, 0 },
    { 0x12b4, func_ov002_02214cb8, 0, 0, 0, 0 },
    { 0x12bb, Ov002_ResolveCopycat, func_ov002_021eb300, func_ov002_0225745c, 0, func_ov002_0223f684 },
    { 0x12dc, Ov002_ResolveEctoplasmer, Ov002_FitsSlotEctoplasmer, 0, 0, 0 },
    { 0x130c, func_ov002_022117e0, 0, 0, 0, 0 },
    { 0x130f, func_ov002_0221716c, func_ov002_021f198c, func_ov002_0225745c, 0, 0 },
    { 0x1310, func_ov002_022172f0, 0, 0, 0, 0 },
    { 0x1322, func_ov002_02210104, 0, 0, 0, 0 },
    { 0x1331, Ov002_ResolveCyberJar, 0, func_ov002_0225745c, 0, 0 },
    { 0x1334, func_ov002_022112f8, 0, 0, func_ov002_021f4a84, 0 },
    { 0x133b, func_ov002_02218740, 0, func_ov002_0225745c, func_ov002_021f4ed0, 0 },
    { 0x1341, func_ov002_022112f8, 0, 0, func_ov002_021f4a84, 0 },
    { 0x1353, func_ov002_0221074c, 0, Ov002_CanActivateAppropriate, 0, 0 },
    { 0x1354, Ov002_ResolveForcedRequisition, 0, 0, 0, 0 },
    { 0x1355, func_ov002_02210104, 0, 0, 0, 0 },
    { 0x1367, Ov002_ResolveInspection, 0, Ov002_CanActivateInspection, func_ov002_021f49d0, 0 },
    { 0x1369, Ov002_ResolveMorphingJar2, 0, func_ov002_0225745c, 0, 0 },
    { 0x136a, func_ov002_022183b8, 0, func_ov002_0225745c, 0, 0 },
    { 0x1370, func_ov002_02219f7c, 0, func_ov002_022021b8, 0, 0 },
    { 0x137b, func_ov002_02210104, 0, Ov002_CanActivateTheEyeOfTruth, 0, 0 },
    { 0x1387, func_ov002_0221ad08, 0, Ov002_CanActivateSliferTheSkyDragon, 0, 0 },
    { 0x1388, Ov002_ResolveTheWingedDragonOfRa, func_ov002_021e99a4, Ov002_CanActivateTheWingedDragonOfRa, func_ov002_021f781c, func_ov002_02241bc4 },
    { 0x1398, func_ov002_0221ad08, 0, Ov002_CanActivateKingTigerWanghu, 0, 0 },
    { 0x139f, func_ov002_0221074c, 0, 0, 0, 0 },
    { 0x13aa, func_ov002_0221b5ac, 0, Ov002_CanActivateKineticSoldier, 0, 0 },
    { 0x13ab, func_ov002_02216dd0, func_ov002_021e7868, func_ov002_0225745c, 0, func_ov002_0223f684 },
    { 0x13ad, Ov002_ResolveSlateWarrior, 0, func_ov002_0225745c, 0, 0 },
    { 0x13b0, func_ov002_02216dd0, func_ov002_021ec1a4, func_ov002_0225745c, 0, func_ov002_0223f684 },
    { 0x13b1, func_ov002_0221b6d4, 0, 0, 0, 0 },
    { 0x13b2, Ov002_ResolveMucusYolk, 0, 0, 0, 0 },
    { 0x13b4, Ov002_ResolveRigrasLeever, 0, func_ov002_0225745c, 0, 0 },
    { 0x13b5, func_ov002_0220e75c, func_ov002_021eb8c8, 0, 0, 0 },
    { 0x13bd, func_ov002_0222623c, 0, func_ov002_0225745c, 0, 0 },
    { 0x13c3, func_ov002_0220e75c, Ov002_FitsSlotGearfriedTheIronKnight, func_ov002_0225745c, 0, 0 },
    { 0x13cb, Ov002_ResolveRocketWarrior, 0, 0, 0, 0 },
    { 0x13f0, func_ov002_02210104, 0, func_ov002_02203e2c, 0, 0 },
    { 0x13f3, func_ov002_02210104, 0, func_ov002_02203e2c, 0, 0 },
    { 0x13f9, Ov002_ResolveFairyBox, 0, Ov002_CanActivateFairyBox, 0, 0 },
    { 0x13ff, func_ov002_022245d8, 0, 0, 0, 0 },
    { 0x1403, func_ov002_0221074c, 0, func_ov002_02202c8c, func_ov002_021f4a84, 0 },
    { 0x1412, func_ov002_0221d934, func_ov002_021ed090, func_ov002_0225745c, 0, func_ov002_0223f684 },
    { 0x1413, func_ov002_0220e75c, func_ov002_021ed138, func_ov002_0225745c, 0, 0 },
    { 0x142c, func_ov002_02210104, 0, 0, 0, 0 },
    { 0x143e, func_ov002_0221e650, 0, 0, func_ov002_021f4df4, 0 },
    { 0x1441, func_ov002_0222ba38, 0, 0, 0, 0 },
    { 0x144e, func_ov002_02210104, 0, func_ov002_0225745c, func_ov002_021f677c, 0 },
    { 0x144f, func_ov002_02210104, 0, func_ov002_0225745c, func_ov002_021f67d0, 0 },
    { 0x1450, func_ov002_0221eda8, 0, func_ov002_022036a8, 0, 0 },
    { 0x1451, func_ov002_0221eda8, 0, func_ov002_022036f0, 0, 0 },
    { 0x1454, func_ov002_0221eda8, 0, 0, 0, 0 },
    { 0x1468, Ov002_ResolveDestinyBoard, 0, Ov002_CanActivateDestinyBoard, 0, 0 },
    { 0x1476, func_ov002_022205f8, Ov002_FitsSlotAncientLamp, func_ov002_02203930, func_ov002_021f4a84, func_ov002_0223f684 },
    { 0x147a, func_ov002_02220038, 0, 0, 0, 0 },
    { 0x1480, func_ov002_02216424, 0, func_ov002_02200748, func_ov002_021f4a84, func_ov002_02240cec },
    { 0x1481, func_ov002_02220100, func_ov002_021f1170, func_ov002_0225745c, 0, 0 },
    { 0x1485, func_ov002_02220340, func_ov002_021eb300, 0, func_ov002_021f4a84, func_ov002_0223f684 },
    { 0x1487, func_ov002_02220340, func_ov002_021eb300, 0, func_ov002_021f4a84, func_ov002_0223f684 },
    { 0x1488, Ov002_ResolveGilasaurus, 0, 0, 0, 0 },
    { 0x1489, func_ov002_0222054c, func_ov002_021edc38, func_ov002_0225745c, 0, func_ov002_022427ec },
    { 0x148a, func_ov002_022205f8, func_ov002_021edce8, 0, 0, func_ov002_0223f684 },
    { 0x148b, func_ov002_02211708, 0, func_ov002_0225745c, 0, func_ov002_022414ec },
    { 0x1494, Ov002_ResolveBlindDestruction, Ov002_FitsSlotBlindDestruction, 0, 0, 0 },
    { 0x14ac, func_ov002_02213f9c, func_ov002_021e77fc, 0, 0, func_ov002_02240650 },
    { 0x14b2, func_ov002_02210104, 0, func_ov002_02203e2c, 0, 0 },
    { 0x14b4, func_ov002_02217b30, func_ov002_021f198c, 0, 0, 0 },
    { 0x14bb, func_ov002_02220340, func_ov002_021e97bc, 0, 0, func_ov002_0223f684 },
    { 0x14c0, Ov002_ResolveLifeAbsorbingMachine, 0, Ov002_CanActivateLifeAbsorbingMachine, 0, 0 },
    { 0x14c4, func_ov002_02221d4c, 0, func_ov002_021ff690, func_ov002_021f4a84, 0 },
    { 0x14c6, func_ov002_02210810, 0, func_ov002_022000e4, func_ov002_021f980c, 0 },
    { 0x14c9, func_ov002_02221ed0, func_ov002_021e97bc, func_ov002_0225745c, 0, func_ov002_02242c40 },
    { 0x14cc, func_ov002_02221f9c, 0, func_ov002_0220419c, 0, func_ov002_02242e0c },
    { 0x14cd, func_ov002_02216dd0, func_ov002_021ec1a4, func_ov002_0225745c, 0, func_ov002_0223f684 },
    { 0x14ce, func_ov002_02216dd0, func_ov002_021ec1a4, func_ov002_0225745c, 0, func_ov002_0223f684 },
    { 0x14ed, func_ov002_02210104, 0, 0, 0, 0 },
    { 0x14ef, func_ov002_0222a3e0, 0, func_ov002_0225745c, 0, func_ov002_0223fa20 },
    { 0x14f1, func_ov002_022172f0, 0, 0, 0, 0 },
    { 0x14fb, Ov002_ResolveFiberJar, 0, func_ov002_0225745c, 0, 0 },
    { 0x14fc, func_ov002_02213f9c, func_ov002_021ed604, 0, 0, func_ov002_0223f684 },
    { 0x14fd, func_ov002_02222cac, 0, 0, 0, 0 },
    { 0x14fe, func_ov002_02222cac, 0, 0, 0, 0 },
    { 0x14ff, func_ov002_02222cac, 0, 0, 0, 0 },
    { 0x1500, func_ov002_02222cac, 0, 0, 0, 0 },
    { 0x1501, func_ov002_02222cac, 0, 0, 0, 0 },
    { 0x1502, func_ov002_02222cac, 0, 0, 0, 0 },
    { 0x1503, func_ov002_02222cac, func_ov002_021eb300, func_ov002_022046c4, func_ov002_021f7798, func_ov002_02242e50 },
    { 0x1504, func_ov002_02222cac, 0, 0, 0, 0 },
    { 0x1505, func_ov002_02222cac, 0, 0, 0, 0 },
    { 0x1506, func_ov002_02222cac, 0, func_ov002_022046c4, 0, 0 },
    { 0x150d, func_ov002_02217638, 0, 0, 0, func_ov002_0223fd2c },
    { 0x1514, func_ov002_0220e74c, func_ov002_021f1898, 0, 0, func_ov002_0223f684 },
    { 0x1519, Ov002_ResolveOminousFortunetelling, 0, func_ov002_022003c4, 0, 0 },
    { 0x151a, Ov002_ResolveSpiritsInvitation, 0, Ov002_CanActivateSpiritsInvitation, 0, 0 },
    { 0x1520, func_ov002_02210104, 0, func_ov002_02207250, 0, 0 },
    { 0x1522, func_ov002_02223b74, 0, func_ov002_02204cb8, 0, 0 },
    { 0x1524, func_ov002_02223d48, 0, func_ov002_02204b68, 0, 0 },
    { 0x1525, func_ov002_02210104, 0, func_ov002_0225745c, 0, 0 },
    { 0x1526, func_ov002_02222cac, func_ov002_021eef88, func_ov002_022046c4, 0, 0 },
    { 0x1527, func_ov002_02211a74, 0, func_ov002_0225745c, 0, 0 },
    { 0x152a, func_ov002_0220e74c, func_ov002_021e7748, 0, 0, func_ov002_0223f684 },
    { 0x152b, func_ov002_0220e74c, func_ov002_021ebe88, 0, 0, func_ov002_0223f684 },
    { 0x152d, func_ov002_0221b5ac, 0, func_ov002_02204c88, 0, 0 },
    { 0x152e, Ov002_ResolveGuardianSphinx, Ov002_FitsSlotGuardianSphinx, 0, 0, 0 },
    { 0x1530, func_ov002_02223e2c, 0, func_ov002_0225745c, 0, 0 },
    { 0x1531, func_ov002_02223f18, 0, func_ov002_02204cb8, 0, 0 },
    { 0x1532, Ov002_ResolveDonZaloog, 0, 0, func_ov002_021f781c, 0 },
    { 0x1533, func_ov002_0221074c, 0, 0, 0, 0 },
    { 0x1534, func_ov002_02214720, 0, func_ov002_021ff400, 0, func_ov002_0223fa20 },
    { 0x1535, func_ov002_0221716c, func_ov002_021ee9fc, 0, 0, 0 },
    { 0x1539, Ov002_ResolveMirageOfNightmare, 0, Ov002_CanActivateMirageOfNightmare, 0, 0 },
    { 0x153f, Ov002_ResolveOrdealOfATraveler, 0, Ov002_CanActivateOrdealOfATraveler, func_ov002_021f4a84, 0 },
    { 0x1540, func_ov002_02216180, func_ov002_021f2710, func_ov002_0225745c, 0, 0 },
    { 0x1545, Ov002_ResolveNeedleWall, func_ov002_021e96a0, 0, 0, 0 },
    { 0x154b, func_ov002_0220e75c, func_ov002_021e96a0, 0, 0, 0 },
    { 0x154d, func_ov002_02220038, 0, 0, 0, 0 },
    { 0x1563, func_ov002_0221074c, 0, 0, 0, 0 },
    { 0x1564, func_ov002_022117e0, 0, 0, 0, 0 },
    { 0x156a, func_ov002_0221af90, 0, func_ov002_02205278, func_ov002_021f4df4, func_ov002_022414ec },
    { 0x1574, func_ov002_02210104, 0, 0, 0, 0 },
    { 0x1578, func_ov002_02210104, 0, 0, 0, 0 },
    { 0x157b, func_ov002_02225274, func_ov002_021e97bc, 0, 0, func_ov002_0223f684 },
    { 0x1585, func_ov002_02218068, 0, func_ov002_0225745c, 0, 0 },
    { 0x1586, func_ov002_02210104, 0, 0, 0, 0 },
    { 0x1587, func_ov002_02212b58, func_ov002_021e76b4, func_ov002_0225745c, 0, func_ov002_0223f684 },
    { 0x158b, func_ov002_02214720, 0, func_ov002_021ff400, func_ov002_021f4a84, func_ov002_0223fa20 },
    { 0x158d, func_ov002_02220340, func_ov002_021eb300, Ov002_CanActivateGravekeepersAssailant, func_ov002_021f4a84, func_ov002_0223f684 },
    { 0x158e, func_ov002_02212ce8, func_ov002_021f15a8, 0, 0, func_ov002_0223f684 },
    { 0x158f, func_ov002_02225420, 0, func_ov002_022055fc, func_ov002_021f4a84, 0 },
    { 0x1590, func_ov002_0222548c, 0, func_ov002_0225745c, 0, 0 },
    { 0x1592, func_ov002_02225420, 0, func_ov002_022056ac, func_ov002_021f4a84, 0 },
    { 0x1593, func_ov002_0222548c, 0, func_ov002_0225745c, 0, 0 },
    { 0x1595, func_ov002_022245d8, 0, func_ov002_0225745c, 0, 0 },
    { 0x1596, func_ov002_022117e0, 0, 0, 0, 0 },
    { 0x1598, func_ov002_022117e0, 0, 0, 0, 0 },
    { 0x159b, func_ov002_02210104, 0, 0, Ov002_StartDarkRoomOfNightmare, 0 },
    { 0x15b6, func_ov002_02218068, 0, func_ov002_02206d10, func_ov002_021f4a84, 0 },
    { 0x15b9, func_ov002_02226838, 0, 0, 0, 0 },
    { 0x15d0, func_ov002_02226be0, 0, func_ov002_02205cfc, func_ov002_021f8180, 0 },
    { 0x15d1, func_ov002_022117e0, 0, 0, 0, 0 },
    { 0x15d4, func_ov002_02210810, 0, func_ov002_022000e4, func_ov002_021f980c, 0 },
    { 0x15d5, func_ov002_022245d8, 0, func_ov002_021ff3bc, 0, 0 },
    { 0x15d6, func_ov002_0220e74c, func_ov002_021ea1b4, 0, 0, func_ov002_0223f684 },
    { 0x15d7, func_ov002_0220e74c, func_ov002_021ea044, 0, 0, func_ov002_0223f684 },
    { 0x15d9, func_ov002_02226cd0, 0, 0, 0, 0 },
    { 0x15dc, func_ov002_022316a8, 0, func_ov002_02205dc8, 0, 0 },
    { 0x15dd, func_ov002_02226d00, 0, func_ov002_0225745c, 0, 0 },
    { 0x15de, func_ov002_0222f43c, 0, func_ov002_022003c4, 0, func_ov002_02241a14 },
    { 0x15e0, func_ov002_02223d48, 0, func_ov002_02204b68, 0, 0 },
    { 0x160e, func_ov002_0221669c, func_ov002_021eb300, 0, 0, func_ov002_0223f684 },
    { 0x1612, Ov002_ResolveApprenticeMagician, func_ov002_021f1bac, 0, 0, func_ov002_0223f684 },
    { 0x1613, func_ov002_0220e74c, func_ov002_021e7748, func_ov002_0225745c, 0, func_ov002_0223f684 },
    { 0x1617, func_ov002_02227c4c, 0, 0, 0, 0 },
    { 0x1618, func_ov002_02227ce8, func_ov002_021f1ad8, func_ov002_0225745c, 0, 0 },
    { 0x161d, func_ov002_02210104, 0, func_ov002_0225745c, 0, 0 },
    { 0x161e, Ov002_ResolveCliffTheTrapRemover, func_ov002_021eb964, func_ov002_0225745c, func_ov002_021f781c, func_ov002_02241bc4 },
    { 0x161f, func_ov002_02227e0c, 0, func_ov002_0225745c, 0, 0 },
    { 0x1623, func_ov002_02212fbc, func_ov002_021eac30, func_ov002_0225745c, 0, func_ov002_022435a8 },
    { 0x1628, Ov002_ResolveSenriEye, 0, func_ov002_02204cb8, func_ov002_021f4df4, 0 },
    { 0x1637, func_ov002_02210104, 0, 0, 0, 0 },
    { 0x163f, func_ov002_02210104, 0, 0, 0, 0 },
    { 0x1641, func_ov002_02210104, 0, Ov002_CanActivateShinatoKingOfAHigherPlane, 0, 0 },
    { 0x1643, func_ov002_02228418, 0, func_ov002_02209130, 0, 0 },
    { 0x1644, func_ov002_02220038, 0, 0, 0, 0 },
    { 0x1645, func_ov002_02220038, 0, 0, 0, 0 },
    { 0x1647, func_ov002_022112f8, 0, func_ov002_0225745c, 0, 0 },
    { 0x164a, func_ov002_022284b4, func_ov002_021f0a54, func_ov002_0220b5e0, func_ov002_021f4a84, func_ov002_0223fa20 },
    { 0x164d, func_ov002_02220038, 0, func_ov002_02207250, 0, 0 },
    { 0x1656, Ov002_ResolveDarkScorpionChickTheYellow, Ov002_FitsSlotDarkScorpionChickTheYellow, func_ov002_0225745c, func_ov002_021f781c, func_ov002_02241bc4 },
    { 0x1657, func_ov002_022119bc, 0, 0, func_ov002_021f4a84, 0 },
    { 0x1662, func_ov002_0221074c, 0, 0, 0, 0 },
    { 0x167c, func_ov002_0220e74c, func_ov002_021f1898, 0, 0, func_ov002_0223f684 },
    { 0x1685, Ov002_ResolveDarkScorpionGorgTheStrong, func_ov002_021e76b4, func_ov002_0225745c, func_ov002_021f781c, func_ov002_02241bc4 },
    { 0x1686, Ov002_ResolveDarkScorpionMeanaeTheThorn, 0, 0, func_ov002_021f781c, 0 },
    { 0x1689, func_ov002_022112f8, 0, func_ov002_0225745c, 0, 0 },
    { 0x168b, func_ov002_022117e0, 0, 0, 0, 0 },
    { 0x1690, func_ov002_0221669c, func_ov002_021e8fcc, 0, 0, func_ov002_0223f684 },
    { 0x1694, func_ov002_02222cac, func_ov002_021ead68, func_ov002_022046c4, 0, func_ov002_02242e50 },
    { 0x169a, func_ov002_02210104, 0, 0, 0, 0 },
    { 0x169f, func_ov002_022112f8, 0, func_ov002_021ff690, func_ov002_021f4a84, 0 },
    { 0x16ab, func_ov002_02212b58, func_ov002_021f16d4, 0, 0, func_ov002_0223f684 },
    { 0x16b8, func_ov002_022115cc, func_ov002_021e75a8, func_ov002_0225745c, 0, func_ov002_0223f684 },
    { 0x16ba, func_ov002_02212b58, func_ov002_021e76b4, func_ov002_0225745c, 0, func_ov002_0223f684 },
    { 0x16bb, func_ov002_0221074c, 0, func_ov002_021ff690, func_ov002_021f4a84, 0 },
    { 0x16bc, func_ov002_022284b4, func_ov002_021f0a54, func_ov002_0220b5e0, func_ov002_021f4a84, func_ov002_0223fa20 },
    { 0x16bd, Ov002_ResolveSasukeSamurai3, 0, 0, 0, 0 },
    { 0x16c1, func_ov002_0221074c, 0, func_ov002_0220717c, func_ov002_021f862c, 0 },
    { 0x16c2, func_ov002_02216424, 0, func_ov002_0225745c, 0, func_ov002_0223fa20 },
    { 0x16c5, func_ov002_02210104, 0, func_ov002_02207250, 0, 0 },
    { 0x16c6, func_ov002_0221a118, 0, func_ov002_022072d0, 0, 0 },
    { 0x16cb, func_ov002_0222a9d0, 0, func_ov002_0220736c, func_ov002_021f8760, 0 },
    { 0x16cd, func_ov002_0221074c, 0, func_ov002_02202c8c, Ov002_StartHeartOfTheUnderdog, 0 },
    { 0x16d0, Ov002_ResolveStumbling, 0, 0, 0, 0 },
    { 0x16d5, func_ov002_0222d1a0, 0, func_ov002_021ff500, func_ov002_021f49d0, func_ov002_0223fa20 },
    { 0x16da, func_ov002_02210104, 0, 0, 0, 0 },
    { 0x16de, Ov002_ResolveTowerOfBabel, 0, 0, 0, 0 },
    { 0x16f7, func_ov002_0221074c, 0, 0, 0, 0 },
    { 0x16f8, func_ov002_02211708, 0, 0, Ov002_StartDarkMagicianOfChaos, func_ov002_0223fa20 },
    { 0x16fa, func_ov002_02210104, 0, 0, 0, 0 },
    { 0x16fb, func_ov002_0221074c, 0, 0, 0, 0 },
    { 0x16fd, func_ov002_02210810, 0, func_ov002_022000e4, func_ov002_021f980c, 0 },
    { 0x16fe, func_ov002_0222b8b8, 0, 0, 0, 0 },
    { 0x1700, func_ov002_0222b954, 0, 0, 0, 0 },
    { 0x1703, func_ov002_0222b954, 0, 0, 0, 0 },
    { 0x1704, func_ov002_02220038, 0, func_ov002_02207984, 0, 0 },
    { 0x170b, func_ov002_02210104, 0, func_ov002_02207a70, 0, 0 },
    { 0x170c, func_ov002_022112f8, 0, 0, func_ov002_021f4a84, 0 },
    { 0x170d, func_ov002_0222ba38, 0, 0, 0, 0 },
    { 0x170e, func_ov002_0222ba38, 0, 0, 0, 0 },
    { 0x171e, func_ov002_02217b30, func_ov002_021f0624, 0, 0, 0 },
    { 0x1720, func_ov002_02212c64, 0, func_ov002_02204cb8, 0, 0 },
    { 0x172a, func_ov002_02221fc0, func_ov002_021f0028, func_ov002_02207250, func_ov002_021f4a84, func_ov002_0223f684 },
    { 0x172b, func_ov002_02220038, 0, func_ov002_02207250, 0, 0 },
    { 0x172c, func_ov002_022119bc, 0, 0, 0, 0 },
    { 0x172d, func_ov002_0221b6d4, 0, 0, 0, 0 },
    { 0x1737, func_ov002_0222c00c, 0, 0, 0, 0 },
    { 0x1738, Ov002_ResolveDangerousMachineTYPE6, 0, 0, 0, 0 },
    { 0x1740, func_ov002_0221074c, 0, func_ov002_02209130, 0, 0 },
    { 0x1744, func_ov002_02212c64, 0, func_ov002_02204cb8, 0, 0 },
    { 0x1745, func_ov002_022284b4, func_ov002_021f0a54, func_ov002_0220b5e0, func_ov002_021f4a84, func_ov002_0223fa20 },
    { 0x1746, func_ov002_02223b74, 0, func_ov002_02204cb8, 0, 0 },
    { 0x1749, func_ov002_0222b954, 0, 0, 0, 0 },
    { 0x174a, func_ov002_02210104, 0, func_ov002_02207a70, 0, 0 },
    { 0x174b, func_ov002_02210104, 0, func_ov002_02207a70, 0, 0 },
    { 0x174d, func_ov002_0220e74c, func_ov002_021e99a4, 0, 0, func_ov002_0223f684 },
    { 0x1752, func_ov002_0222c48c, 0, func_ov002_02208004, 0, 0 },
    { 0x1756, func_ov002_02210104, 0, 0, 0, 0 },
    { 0x1757, func_ov002_02210104, 0, 0, 0, 0 },
    { 0x175d, Ov002_ResolveWeaponChange, func_ov002_021ed604, 0, func_ov002_021f4df4, func_ov002_0223f684 },
    { 0x1762, func_ov002_02210104, 0, 0, 0, 0 },
    { 0x176c, func_ov002_0222ce30, 0, 0, 0, 0 },
    { 0x1770, func_ov002_02210104, 0, 0, 0, 0 },
    { 0x1771, Ov002_ResolveSkullDescoveryKnight, 0, Ov002_CanActivateSkullDescoveryKnight, Ov002_StartSkullDescoveryKnight, 0 },
    { 0x1788, func_ov002_0222cfbc, 0, func_ov002_021ff400, func_ov002_021f4a84, func_ov002_022414ec },
    { 0x178a, func_ov002_0222d1a0, 0, func_ov002_021ff500, func_ov002_021f4a84, func_ov002_0223fa20 },
    { 0x178c, func_ov002_0222d1a0, 0, func_ov002_021ff500, func_ov002_021f4a84, func_ov002_0223fa20 },
    { 0x178d, func_ov002_0222d230, 0, func_ov002_022084e0, 0, 0 },
    { 0x178e, func_ov002_02221fc0, func_ov002_021f020c, func_ov002_0225745c, 0, func_ov002_0223f684 },
    { 0x1791, func_ov002_0222d39c, 0, func_ov002_022085a0, func_ov002_021f4a84, 0 },
    { 0x1792, func_ov002_02210104, 0, func_ov002_02207a70, 0, 0 },
    { 0x1795, func_ov002_02214720, 0, func_ov002_0225745c, 0, func_ov002_022438e0 },
    { 0x179a, func_ov002_0220e74c, func_ov002_021e7748, func_ov002_0225745c, 0, func_ov002_0223f684 },
    { 0x17a4, func_ov002_02210104, 0, 0, 0, 0 },
    { 0x17af, Ov002_ResolveTheFirstSarcophagus, 0, Ov002_CanActivateTheFirstSarcophagus, func_ov002_021f92d0, 0 },
    { 0x17b2, Ov002_ResolveHumanWaveTactics, 0, Ov002_CanActivateHumanWaveTactics, 0, 0 },
    { 0x17b5, func_ov002_0220e75c, func_ov002_021f0624, 0, 0, 0 },
    { 0x17b6, func_ov002_0221af10, func_ov002_021e9e58, 0, 0, 0 },
    { 0x17bc, func_ov002_0222e5e4, 0, func_ov002_0220888c, 0, 0 },
    { 0x17c7, func_ov002_02210104, 0, func_ov002_02208a5c, 0, 0 },
    { 0x17c8, func_ov002_02210104, 0, func_ov002_02208a5c, 0, 0 },
    { 0x17c9, func_ov002_02211a74, 0, 0, func_ov002_021f4df4, 0 },
    { 0x17d1, func_ov002_02211b64, 0, func_ov002_02209340, func_ov002_021f9434, 0 },
    { 0x17d2, func_ov002_02211b64, 0, func_ov002_02208b68, func_ov002_021f9434, 0 },
    { 0x17d3, func_ov002_02211b64, 0, func_ov002_02208b68, func_ov002_021f9434, 0 },
    { 0x17d5, func_ov002_0222edb0, 0, func_ov002_02208bb0, func_ov002_021f95f8, 0 },
    { 0x17d7, func_ov002_0222edd8, 0, func_ov002_02208bd4, func_ov002_021f95f8, 0 },
    { 0x17d8, func_ov002_0222edd8, 0, func_ov002_02208bd4, func_ov002_021f95f8, 0 },
    { 0x17d9, func_ov002_02211b64, 0, func_ov002_02208bfc, func_ov002_021f9434, 0 },
    { 0x17da, func_ov002_02211b64, 0, func_ov002_02208b68, func_ov002_021f9434, 0 },
    { 0x17df, func_ov002_02223d48, 0, func_ov002_02208f00, 0, 0 },
    { 0x17e0, func_ov002_02216dd0, func_ov002_021ec1a4, func_ov002_0225745c, 0, func_ov002_0223f684 },
    { 0x17e2, func_ov002_02212e8c, func_ov002_021eb964, 0, func_ov002_021f4a84, func_ov002_02243ae4 },
    { 0x17e3, func_ov002_0222a9d0, 0, func_ov002_02208f74, func_ov002_021f8760, 0 },
    { 0x17ea, func_ov002_02212e8c, func_ov002_021e99a4, func_ov002_0225745c, 0, func_ov002_0223fdb4 },
    { 0x17ec, func_ov002_02212fbc, func_ov002_021e9a44, func_ov002_0225745c, 0, func_ov002_02243ae4 },
    { 0x17ee, func_ov002_0221e194, 0, Ov002_CanActivateOjamaKing, 0, Ov002_ChooseOjamaKing },
    { 0x17f8, func_ov002_02210810, 0, func_ov002_022000e4, func_ov002_021f980c, 0 },
    { 0x1802, Ov002_ResolveGreed, 0, func_ov002_02209130, 0, 0 },
    { 0x1807, func_ov002_022145ec, 0, 0, func_ov002_021f4a84, 0 },
    { 0x180b, func_ov002_022145ec, 0, 0, func_ov002_021f4a84, 0 },
    { 0x180c, func_ov002_022145ec, 0, 0, func_ov002_021f4a84, 0 },
    { 0x1812, func_ov002_02211b64, 0, func_ov002_02209340, func_ov002_021f9434, 0 },
    { 0x1814, func_ov002_02211b64, 0, Ov002_CanActivateSilentSwordsmanLV5, func_ov002_021f9434, 0 },
    { 0x1817, Ov002_ResolveSilentMagicianLV4, 0, Ov002_CanActivateSilentMagicianLV4, Ov002_StartSilentMagicianLV4, 0 },
    { 0x1822, func_ov002_02211b64, 0, func_ov002_02209340, func_ov002_021f9434, 0 },
    { 0x1823, Ov002_ResolveMysticSwordsmanLV6, 0, func_ov002_02204b68, 0, 0 },
    { 0x1826, func_ov002_0222a9d0, 0, func_ov002_02208f74, func_ov002_021f8760, 0 },
    { 0x1829, Ov002_ResolveSasukeSamurai4, 0, 0, 0, 0 },
    { 0x182d, func_ov002_02220038, 0, 0, 0, 0 },
    { 0x182e, Ov002_ResolveThestalosTheFirestormMonarch, 0, func_ov002_022003c4, 0, 0 },
    { 0x1835, func_ov002_0222fea4, 0, 0, 0, 0 },
    { 0x1837, func_ov002_0222ff24, 0, 0, 0, 0 },
    { 0x1839, func_ov002_0222ffc0, 0, func_ov002_0225745c, 0, 0 },
    { 0x183c, func_ov002_02216424, 0, func_ov002_02200748, func_ov002_021f4a84, func_ov002_02240cec },
    { 0x183f, func_ov002_0220e74c, func_ov002_021f0eb4, 0, 0, func_ov002_0223f684 },
    { 0x185c, func_ov002_0220e75c, func_ov002_021eb704, 0, 0, 0 },
    { 0x185e, func_ov002_02211b64, 0, func_ov002_02209340, func_ov002_021f9434, 0 },
    { 0x185f, func_ov002_0220e74c, func_ov002_021f1dc8, 0, 0, func_ov002_0223f684 },
    { 0x1861, func_ov002_0222a9d0, 0, func_ov002_02208f74, func_ov002_021f8760, 0 },
    { 0x1862, func_ov002_02220038, 0, 0, 0, 0 },
    { 0x1864, func_ov002_02211708, 0, func_ov002_02209e50, func_ov002_021f4a84, func_ov002_022414ec },
    { 0x1866, func_ov002_02230c18, 0, 0, 0, 0 },
    { 0x1868, func_ov002_0220e74c, func_ov002_021e7748, 0, 0, func_ov002_0223f684 },
    { 0x186b, func_ov002_0220e74c, func_ov002_021e7748, 0, 0, func_ov002_0223f684 },
    { 0x186e, func_ov002_02212b58, func_ov002_021e76b4, 0, 0, func_ov002_0223f684 },
    { 0x1875, func_ov002_02220038, 0, 0, 0, 0 },
    { 0x1877, func_ov002_02231250, func_ov002_021e8a18, func_ov002_0225745c, 0, func_ov002_022440d8 },
    { 0x187b, func_ov002_02210104, 0, 0, 0, 0 },
    { 0x187d, func_ov002_022153bc, 0, 0, 0, 0 },
    { 0x187f, func_ov002_02214720, 0, func_ov002_021ff500, 0, func_ov002_0223fa20 },
    { 0x1891, func_ov002_02212c64, 0, func_ov002_02204cb8, 0, 0 },
    { 0x189e, func_ov002_02210810, 0, func_ov002_0220a434, func_ov002_021f980c, 0 },
    { 0x189f, func_ov002_022112f8, 0, func_ov002_0225745c, 0, 0 },
    { 0x18ae, func_ov002_02220038, 0, func_ov002_022055fc, 0, 0 },
    { 0x18b2, func_ov002_02231a3c, 0, 0, 0, 0 },
    { 0x18b5, func_ov002_02231b88, func_ov002_021e9860, func_ov002_0225745c, 0, 0 },
    { 0x18b6, func_ov002_02210104, 0, 0, 0, 0 },
    { 0x18ba, func_ov002_02212b58, func_ov002_021e76b4, 0, 0, func_ov002_0223f684 },
    { 0x18bb, func_ov002_0220e74c, func_ov002_021e7748, 0, 0, func_ov002_0223f684 },
    { 0x18be, func_ov002_0220e74c, func_ov002_021ef5a0, func_ov002_0225745c, 0, func_ov002_0223f684 },
    { 0x18bf, func_ov002_02231dec, func_ov002_021f11f4, func_ov002_0225745c, 0, func_ov002_02240650 },
    { 0x18c0, func_ov002_02231dec, func_ov002_021f11f4, func_ov002_0225745c, 0, func_ov002_02240650 },
    { 0x18c1, func_ov002_02231dec, func_ov002_021f11f4, func_ov002_0225745c, 0, func_ov002_02240650 },
    { 0x18c2, func_ov002_02231dec, func_ov002_021f11f4, func_ov002_0225745c, 0, func_ov002_02240650 },
    { 0x18c8, func_ov002_02210104, 0, func_ov002_02207a70, 0, 0 },
    { 0x18d0, func_ov002_02210104, 0, func_ov002_02207a70, 0, 0 },
    { 0x18d7, func_ov002_02210104, 0, 0, 0, 0 },
    { 0x18e0, func_ov002_022321e0, func_ov002_021eba34, func_ov002_0220a744, func_ov002_021fa77c, 0 },
    { 0x18e6, func_ov002_02226cd0, 0, 0, 0, 0 },
    { 0x18f3, func_ov002_0222c48c, 0, func_ov002_02208f00, 0, 0 },
    { 0x18f8, func_ov002_0222b8b8, 0, func_ov002_022036f0, 0, 0 },
    { 0x18f9, func_ov002_0221074c, 0, Ov002_CanActivateElementalHeroBubbleman, func_ov002_021f4a84, 0 },
    { 0x1900, func_ov002_02214cb8, 0, 0, 0, 0 },
    { 0x190a, func_ov002_02232b60, func_ov002_021f162c, func_ov002_0225745c, func_ov002_021faa6c, func_ov002_02244284 },
    { 0x1911, func_ov002_02232c84, 0, func_ov002_0220aeb0, 0, 0 },
    { 0x1913, func_ov002_0222ff24, 0, 0, 0, 0 },
    { 0x1918, Ov002_ResolveDesFrog, 0, Ov002_CanActivateDesFrog, func_ov002_021f4a84, 0 },
    { 0x191d, func_ov002_02210104, 0, 0, 0, 0 },
    { 0x1931, Ov002_ResolvePrepareToStrikeBack, 0, func_ov002_0220b258, 0, 0 },
    { 0x1938, func_ov002_022339f4, func_ov002_021f0a54, func_ov002_0220b5e0, func_ov002_021f4a84, 0 },
    { 0x193b, func_ov002_02210104, 0, func_ov002_02207a70, 0, 0 },
    { 0x1943, func_ov002_02210104, 0, func_ov002_02207a70, 0, 0 },
    { 0x194f, func_ov002_02218068, 0, func_ov002_02207250, func_ov002_021f634c, 0 },
    { 0x1954, func_ov002_0223405c, 0, func_ov002_0220b840, func_ov002_021f4a84, func_ov002_022447d4 },
    { 0x1962, func_ov002_0222ff24, 0, 0, 0, 0 },
    { 0x1963, func_ov002_02223d48, 0, func_ov002_0220ba94, 0, 0 },
    { 0x1967, func_ov002_022344a0, 0, func_ov002_0220767c, func_ov002_021f4a84, 0 },
    { 0x1971, func_ov002_02214720, 0, func_ov002_021ff400, func_ov002_021f4a84, func_ov002_0223fa20 },
    { 0x1972, func_ov002_0221d288, 0, func_ov002_0220bafc, func_ov002_021f4a84, 0 },
    { 0x197c, func_ov002_02211708, 0, 0, func_ov002_021facbc, func_ov002_0223fa20 },
    { 0x197d, func_ov002_0220e75c, func_ov002_021e9ac4, func_ov002_0225745c, 0, func_ov002_022437b4 },
    { 0x1987, func_ov002_02210104, 0, func_ov002_02207a70, 0, 0 },
    { 0x1996, Ov002_ResolveWhiteHornsD, 0, func_ov002_02200748, 0, func_ov002_02240cec },
    { 0x19a4, func_ov002_02210104, 0, func_ov002_02207250, 0, 0 },
    { 0x19a5, func_ov002_022245d8, 0, func_ov002_021ff3bc, 0, 0 },
    { 0x19a6, func_ov002_0222ba38, 0, 0, 0, 0 },
    { 0x19a7, func_ov002_02230cdc, 0, func_ov002_02205508, func_ov002_021f4a84, 0 },
    { 0x19bd, func_ov002_02214394, 0, func_ov002_02200084, 0, 0 },
    { 0x19bf, func_ov002_02235948, 0, 0, 0, 0 },
    { 0x19c0, func_ov002_02235a78, 0, func_ov002_0220c474, 0, func_ov002_02244a74 },
    { 0x19c2, func_ov002_02235b74, 0, func_ov002_0220c4e8, 0, 0 },
    { 0x19c6, func_ov002_02214cb8, 0, 0, 0, 0 },
    { 0x19c7, func_ov002_0221074c, 0, 0, 0, 0 },
    { 0x19ca, func_ov002_02212c64, 0, func_ov002_02204cb8, 0, 0 },
    { 0x19cd, func_ov002_02210104, 0, 0, 0, 0 },
    { 0x19ce, func_ov002_02210104, 0, 0, 0, 0 },
    { 0x19cf, func_ov002_02210104, 0, 0, 0, 0 },
    { 0x19d0, func_ov002_02235d78, 0, 0, 0, 0 },
    { 0x19d3, func_ov002_02235e0c, 0, func_ov002_0220c5fc, func_ov002_021fb114, 0 },
    { 0x19d4, func_ov002_0222a9d0, 0, func_ov002_0220736c, func_ov002_021f8760, 0 },
    { 0x19ef, Ov002_ResolveElementalHeroErikshieler, 0, Ov002_CanActivateElementalHeroErikshieler, 0, 0 },
    { 0x19f0, func_ov002_02236cc4, 0, 0, 0, 0 },
    { 0x19f1, func_ov002_0221669c, func_ov002_021e8fcc, 0, func_ov002_021f4a84, func_ov002_0223f684 },
    { 0x19f4, func_ov002_02236d58, func_ov002_021e7748, 0, 0, func_ov002_0223f684 },
    { 0x1a03, func_ov002_02214720, 0, func_ov002_021ff400, func_ov002_021f4a84, func_ov002_0223fa20 },
    { 0x1a05, Ov002_ResolveDestinyHeroDreadmaster, 0, 0, 0, 0 },
    { 0x1a0a, func_ov002_0220e75c, func_ov002_021f2bbc, 0, 0, 0 },
    { 0x1a0c, func_ov002_0222b8b8, 0, 0, 0, 0 },
    { 0x1a1b, func_ov002_02229574, 0, func_ov002_0225745c, 0, 0 },
    { 0x1a1c, func_ov002_02237994, func_ov002_021ea1b4, func_ov002_022072d0, func_ov002_021fb21c, func_ov002_02242e30 },
    { 0x1a1d, func_ov002_02237bc0, 0, func_ov002_0220ce90, 0, 0 },
    { 0x1a1f, func_ov002_02237d38, 0, func_ov002_0220cdb0, 0, 0 },
    { 0x1a20, func_ov002_02237d60, 0, func_ov002_02209130, 0, 0 },
    { 0x1a21, func_ov002_02237d60, 0, func_ov002_02209130, 0, 0 },
    { 0x1a22, func_ov002_02237e00, 0, 0, 0, 0 },
    { 0x1a23, func_ov002_02210104, 0, func_ov002_02207a70, 0, 0 },
    { 0x1a26, func_ov002_0222b030, 0, func_ov002_02203aec, 0, func_ov002_022414ec },
    { 0x1a28, func_ov002_022321e0, func_ov002_021f192c, 0, func_ov002_021facbc, 0 },
    { 0x1a29, func_ov002_02229574, 0, func_ov002_0225745c, 0, 0 },
    { 0x1a2a, func_ov002_02229574, 0, func_ov002_0225745c, 0, 0 },
    { 0x1a30, func_ov002_02217b30, func_ov002_021eba34, func_ov002_0220ce90, 0, 0 },
    { 0x1a37, func_ov002_022245d8, 0, func_ov002_021ff3bc, 0, 0 },
    { 0x1a40, func_ov002_02236cc4, 0, 0, 0, 0 },
    { 0x1a4e, Ov002_ResolveChimeratechOverdragon, func_ov002_021f2ca8, 0, 0, 0 },
    { 0x1a50, func_ov002_02238578, 0, 0, func_ov002_021f634c, 0 },
    { 0x1a51, func_ov002_02210104, 0, 0, 0, 0 },
    { 0x1a52, func_ov002_02214cb8, 0, func_ov002_022036a8, func_ov002_021f4a84, 0 },
    { 0x1a58, func_ov002_0222d39c, 0, func_ov002_021ff320, func_ov002_021fb640, 0 },
    { 0x1a59, func_ov002_02238684, 0, 0, func_ov002_021f4a84, 0 },
    { 0x1a63, func_ov002_0223876c, 0, func_ov002_022036f0, 0, 0 },
    { 0x1a65, func_ov002_02238820, 0, func_ov002_0220d070, 0, 0 },
    { 0x1a69, func_ov002_02210104, 0, 0, 0, 0 },
    { 0x1a6d, func_ov002_02238cb4, 0, func_ov002_0220d43c, func_ov002_021fbba8, 0 },
    { 0x1a6e, func_ov002_02238cb4, 0, func_ov002_0220d43c, func_ov002_021fbba8, 0 },
    { 0x1a6f, func_ov002_02238cb4, 0, func_ov002_0220d43c, func_ov002_021fbba8, 0 },
    { 0x1a78, func_ov002_02214cb8, 0, func_ov002_022036a8, 0, 0 },
    { 0x1a7a, func_ov002_022391d8, 0, 0, 0, 0 },
    { 0x1a7e, func_ov002_0223d1ec, 0, Ov002_CanActivateFutureFusion, 0, 0 },
    { 0x1a80, Ov002_ResolveElementalHeroAirman, func_ov002_021eba34, func_ov002_0225745c, func_ov002_021f781c, 0 },
    { 0x1a90, func_ov002_022395e8, func_ov002_021eb300, func_ov002_0225745c, func_ov002_021f4ed0, func_ov002_0223f684 },
    { 0x1a92, func_ov002_0223965c, 0, 0, 0, 0 },
    { 0x1a93, func_ov002_0222a9d0, 0, func_ov002_0220d5f4, func_ov002_021f8760, 0 },
    { 0x1a95, func_ov002_0223976c, 0, func_ov002_0220d638, 0, 0 },
    { 0x1a97, func_ov002_02221d4c, 0, func_ov002_021ff690, func_ov002_021f4a84, 0 },
    { 0x1a9e, func_ov002_0220e74c, func_ov002_021f0eb4, 0, 0, func_ov002_0223f684 },
    { 0x1a9f, func_ov002_022321e0, func_ov002_021eba34, 0, 0, 0 },
    { 0x1aae, func_ov002_02239d94, 0, 0, 0, func_ov002_0223fa20 },
    { 0x1aaf, func_ov002_02239d94, 0, 0, 0, func_ov002_0223fa20 },
    { 0x1ab0, Ov002_ResolveCyberdarkKeel, 0, Ov002_CanActivateCyberdarkKeel, 0, Ov002_ChooseCyberdarkKeel },
    { 0x1ab1, func_ov002_02239d94, 0, 0, 0, func_ov002_0223fa20 },
    { 0x1ab9, func_ov002_0220e74c, func_ov002_021ebe88, 0, 0, func_ov002_0223f684 },
    { 0x1abc, Ov002_ResolveAncientGearFist, 0, func_ov002_0220d974, 0, 0 },
    { 0x1aca, func_ov002_0223a118, 0, func_ov002_0220daa0, 0, 0 },
    { 0x1ad6, func_ov002_02211b64, 0, func_ov002_0220db18, func_ov002_021f9434, 0 },
    { 0x1ad7, func_ov002_02211b64, 0, func_ov002_0220db18, func_ov002_021f9434, 0 },
    { 0x1adc, func_ov002_02211b64, 0, func_ov002_02208b68, func_ov002_021f9434, 0 },
    { 0x1add, func_ov002_02211b64, 0, func_ov002_02208b68, func_ov002_021f9434, 0 },
    { 0x1ae0, func_ov002_02210104, 0, 0, 0, 0 },
    { 0x1ae9, func_ov002_0221074c, 0, 0, 0, 0 },
    { 0x1aea, func_ov002_0220e74c, func_ov002_021f162c, 0, 0, func_ov002_0223f684 },
    { 0x1b1a, func_ov002_0221074c, 0, 0, 0, 0 },
    { 0x1b1c, Ov002_ResolveLightLaser, 0, func_ov002_0220d974, 0, 0 },
    { 0x1b2d, func_ov002_02210104, 0, 0, 0, 0 },
    { 0x1b4c, func_ov002_02238cb4, 0, func_ov002_0220d43c, func_ov002_021fbba8, 0 },
    { 0x1b4d, func_ov002_02238cb4, 0, func_ov002_0220d43c, func_ov002_021fbba8, 0 },
    { 0x1b4e, func_ov002_02238cb4, 0, func_ov002_0220d43c, func_ov002_021fbba8, 0 },
    { 0x1b4f, func_ov002_02210104, 0, 0, 0, 0 },
    { 0x1b7f, func_ov002_02210104, 0, func_ov002_022072d0, 0, 0 },
};
