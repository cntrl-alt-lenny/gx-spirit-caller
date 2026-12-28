/* gStaffRollPairGameScript: the script of the pair game with the 3D cards in the credits (Ov021_DealCards). */
#include "game/script_player.h"

extern char data_020c73c0[];
extern char data_020c73f0[];
extern char data_020c7458[];
extern char data_020c7488[];
extern char data_020c74f4[];
extern char data_020c750c[];
extern char data_020c753c[];
extern char data_020c7558[];
extern char data_020c7568[];
extern char data_020c75cc[];
extern char data_020c75f8[];
extern char data_020c785c[];
extern char data_020c7870[];
extern char data_020c7880[];
extern char data_020c7890[];
extern char data_020c78a0[];
extern char data_020c78b0[];

struct {
    unsigned int begin;
    ScriptPart parts[25];
    unsigned int end;
} gStaffRollPairGameScript = {
    SCRIPT_BEGIN,
    {
        { data_020c73c0, 1 },
        { data_020c73f0, 2 },
        { data_020c7458, 6 },
        { data_020c7488, 5 },
        { data_020c74f4, 3 },
        { data_020c750c, 3 },
        { data_020c753c, 3 },
        { data_020c7558, 3 },
        { data_020c7568, 3 },
        { data_020c75cc, 3 },
        { data_020c75f8, 3 },
        { data_020c75f8, 3 },
        { data_020c75f8, 3 },
        { data_020c75f8, 3 },
        { data_020c75f8, 3 },
        { data_020c75f8, 3 },
        { data_020c75f8, 3 },
        { data_020c75f8, 3 },
        { data_020c75f8, 3 },
        { data_020c785c, 3 },
        { data_020c7870, 3 },
        { data_020c7880, 3 },
        { data_020c7890, 3 },
        { data_020c78a0, 3 },
        { data_020c78b0, 3 },
    },
    SCRIPT_END,
};
