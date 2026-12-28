/* gCardTextPageFramesAndTypes: the pictures of an animation, one for every four ticks; -1 shows none
 * (CardText_DrawPageIndicator). Behind them stand the names of the types of monsters; no code that uses these is
 * known. */
extern char gCardFileNameGod[];    /* "god" */
extern char gMonsterTypeNameDino[];    /* "dino" */
extern char gMonsterTypeNameRock[];    /* "rock" */
extern char gMonsterTypeName_Bird[];    /* "bird" */
extern char gMonsterTypeName_Aqua[];    /* "aqua" */
extern char gMonsterTypeNameFish[];    /* "fish" */
extern char gMonsterTypeNamePlant[];    /* "plant" */
extern char gMonsterTypeName_Angel[];    /* "angel" */
extern char gMonsterTypeNameFrame[];    /* "frame" */
extern char gMonsterTypeNameDevil[];    /* "devil" */
extern char gMonsterTypeName_Beast[];    /* "beast" */
extern char gMonsterTypeNameBeastW[];    /* "beastw" */
extern char gMonsterTypeNameWizard[];    /* "wizard" */
extern char gMonsterTypeNameDragon[];    /* "dragon" */
extern char gMonsterTypeNameUndead[];    /* "undead" */
extern char gMonsterTypeName_Kairyu[];    /* "kairyu" */
extern char gMonsterTypeNameInsect[];    /* "insect" */
extern char gMonsterTypeNameWarrior[];    /* "warrior" */
extern char gMonsterTypeName_Thunder[];    /* "thunder" */
extern char gMonsterTypeNameReptile[];    /* "reptile" */
extern char gMonsterTypeNameMachine[];    /* "machine" */

typedef struct {
    int frames[20];
    const char *types[21];
} FramesAndTypes;

const FramesAndTypes gCardTextPageFramesAndTypes = {
    { 0, 0, 0, 0, 1, 2, 3, 4, 5, -1, -1, 5, 4, 3, 2, 1, 0, 0, 0, 0 },
    {
        gMonsterTypeNameDragon,
        gMonsterTypeNameUndead,
        gMonsterTypeNameDevil,
        gMonsterTypeNameFrame,
        gMonsterTypeName_Kairyu,
        gMonsterTypeNameRock,
        gMonsterTypeNameMachine,
        gMonsterTypeNameFish,
        gMonsterTypeNameDino,
        gMonsterTypeNameInsect,
        gMonsterTypeName_Beast,
        gMonsterTypeNameBeastW,
        gMonsterTypeNamePlant,
        gMonsterTypeName_Aqua,
        gMonsterTypeNameWarrior,
        gMonsterTypeName_Bird,
        gMonsterTypeName_Angel,
        gMonsterTypeNameWizard,
        gMonsterTypeName_Thunder,
        gMonsterTypeNameReptile,
        gCardFileNameGod,
    },
};
