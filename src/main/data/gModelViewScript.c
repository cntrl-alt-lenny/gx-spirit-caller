/* gModelViewScript: the script that Ov006_OpenModelView opens. */
#include "game/script_player.h"

extern char data_020fd4b8[];
extern char data_020fd504[];
extern char data_020fd56c[];
extern char data_020fd59c[];
extern char data_020fd5b8[];
extern char data_020fd5f8[];
extern char data_020fd680[];
extern char data_020fd920[];

struct {
    unsigned int begin;
    ScriptPart parts[8];
    unsigned int end;
} gModelViewScript = {
    SCRIPT_BEGIN,
    {
        { data_020fd4b8, 1 },
        { data_020fd504, 2 },
        { data_020fd56c, 6 },
        { data_020fd59c, 6 },
        { data_020fd5b8, 6 },
        { data_020fd5f8, 6 },
        { data_020fd680, 3 },
        { data_020fd920, 3 },
    },
    SCRIPT_END,
};
