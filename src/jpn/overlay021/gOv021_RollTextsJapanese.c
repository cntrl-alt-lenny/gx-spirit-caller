#include "../game/ov021_core.h"

extern char gOv021_RollTextJ00[], gOv021_RollTextJ01[], gOv021_RollTextJ02[], gOv021_RollTextJ03[];
extern char gOv021_RollTextJ04[], gOv021_RollTextJ05[], gOv021_RollTextJ06[], gOv021_RollTextJ07[];
extern char gOv021_RollTextJ08[], gOv021_RollTextJ09[], gOv021_RollText10[], gOv021_RollText11[];
extern char gOv021_RollTextJ12[], gOv021_RollTextJ13[], gOv021_RollText14[], gOv021_RollTextJ15[];
extern char gOv021_RollTextJ16[], gOv021_RollTextJ17[], gOv021_RollText18[], gOv021_RollTextJ20[];
extern char gOv021_RollTextJ21[], gOv021_RollTextJ22[], gOv021_RollTextJ23[], gOv021_RollTextJ24[];
extern char gOv021_RollTextJ25[], gOv021_RollTextJ26[], gOv021_RollTextJ27[], gOv021_RollTextJ28[];
extern char gOv021_RollTextJ29[], gOv021_RollTextJ30[], gOv021_RollTextJ31[], gOv021_RollTextJ32[];
extern char gOv021_RollTextJ33[], gOv021_RollTextJ34[], gOv021_RollTextJ35[], gOv021_RollTextJ36[];
extern char gOv021_RollTextJ37[], gOv021_RollTextJ38[], gOv021_RollTextJ39[], gOv021_RollTextJ40[];
extern char gOv021_RollTextJ41[], gOv021_RollTextJ42[], gOv021_RollTextJ43[], gOv021_RollTextJ44[];
extern char gOv021_RollTextJ45[], gOv021_RollTextJ46[], gOv021_RollTextJ47[], gOv021_RollTextJ48[];
extern char gOv021_RollTextJ49[], gOv021_RollTextJ50[], gOv021_RollTextJ51[], gOv021_RollTextJ52[];
extern char gOv021_RollTextJ53[], gOv021_RollTextJ54[], gOv021_RollTextJ55[], gOv021_RollTextJ56[];
extern char gOv021_RollTextJ57[], gOv021_RollTextJ58[], gOv021_RollTextJ59[], gOv021_RollTextJ60[];
extern char gOv021_RollTextJ61[], gOv021_RollTextJ62[], gOv021_RollTextJ63[], gOv021_RollTextJ64[];
extern char gOv021_RollTextJ65[], gOv021_RollTextJ66[], gOv021_RollTextJ67[], gOv021_RollTextJ68[];
extern char gOv021_RollTextJ69[], gOv021_RollTextJ70[], gOv021_RollTextJ71[], gOv021_RollTextJ72[];
extern char gOv021_RollTextJ73[], gOv021_RollTextJ74[], gOv021_RollTextJ75[], gOv021_RollTextJ76[];
extern char gOv021_RollTextJ77[], gOv021_RollTextJ78[], gOv021_RollTextJ79[];

/* The texts of the credits in the Japanese version, in the order of gOv021_RollTextsEnglish. */
char *gOv021_RollTextsJapanese[ROLL_TEXTS] = {
    gOv021_RollTextJ00, gOv021_RollTextJ01, gOv021_RollTextJ02, gOv021_RollTextJ03,
    gOv021_RollTextJ04, gOv021_RollTextJ05, gOv021_RollTextJ06, gOv021_RollTextJ07,
    gOv021_RollTextJ08, gOv021_RollTextJ09, gOv021_RollText10, gOv021_RollText11,
    gOv021_RollTextJ12, gOv021_RollTextJ13, gOv021_RollText14, gOv021_RollTextJ15,
    gOv021_RollTextJ16, gOv021_RollTextJ17, gOv021_RollText18, gOv021_RollText14,
    gOv021_RollTextJ20, gOv021_RollTextJ21, gOv021_RollTextJ22, gOv021_RollTextJ23,
    gOv021_RollTextJ24, gOv021_RollTextJ25, gOv021_RollTextJ26, gOv021_RollTextJ27,
    gOv021_RollTextJ28, gOv021_RollTextJ29, gOv021_RollTextJ30, gOv021_RollTextJ31,
    gOv021_RollTextJ32, gOv021_RollTextJ33, gOv021_RollTextJ34, gOv021_RollTextJ35,
    gOv021_RollTextJ36, gOv021_RollTextJ37, gOv021_RollTextJ38, gOv021_RollTextJ39,
    gOv021_RollTextJ40, gOv021_RollTextJ41, gOv021_RollTextJ42, gOv021_RollTextJ43,
    gOv021_RollTextJ44, gOv021_RollTextJ45, gOv021_RollTextJ46, gOv021_RollTextJ47,
    gOv021_RollTextJ48, gOv021_RollTextJ49, gOv021_RollTextJ50, gOv021_RollTextJ51,
    gOv021_RollTextJ52, gOv021_RollTextJ53, gOv021_RollTextJ54, gOv021_RollTextJ55,
    gOv021_RollTextJ56, gOv021_RollTextJ57, gOv021_RollTextJ58, gOv021_RollTextJ59,
    gOv021_RollTextJ60, gOv021_RollTextJ61, gOv021_RollTextJ62, gOv021_RollTextJ63,
    gOv021_RollTextJ64, gOv021_RollTextJ65, gOv021_RollTextJ66, gOv021_RollTextJ67,
    gOv021_RollTextJ68, gOv021_RollTextJ69, gOv021_RollTextJ70, gOv021_RollTextJ71,
    gOv021_RollTextJ72, gOv021_RollTextJ73, gOv021_RollTextJ74, gOv021_RollTextJ75,
    gOv021_RollTextJ76, gOv021_RollTextJ77, gOv021_RollTextJ78, gOv021_RollTextJ79,
};
