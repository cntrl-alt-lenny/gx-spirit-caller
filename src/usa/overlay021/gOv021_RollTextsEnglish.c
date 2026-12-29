#include "../game/ov021_core.h"

extern char gOv021_RollTextE00[], gOv021_RollTextE01[], gOv021_RollTextE02[], gOv021_RollTextE03[];
extern char gOv021_RollTextE04[], gOv021_RollTextE05[], gOv021_RollTextE06[], gOv021_RollTextE07[];
extern char gOv021_RollTextE08[], gOv021_RollTextE09[], gOv021_RollText10[], gOv021_RollText11[];
extern char gOv021_RollTextE12[], gOv021_RollTextE13[], gOv021_RollText14[], gOv021_RollTextE15[];
extern char gOv021_RollTextE16[], gOv021_RollTextE17[], gOv021_RollText18[], gOv021_RollTextE20[];
extern char gOv021_RollTextE21[], gOv021_RollTextE22[], gOv021_RollTextE23[], gOv021_RollTextE24[];
extern char gOv021_RollTextE25[], gOv021_RollTextE26[], gOv021_RollTextE27[], gOv021_RollTextE28[];
extern char gOv021_RollTextE29[], gOv021_RollTextE30[], gOv021_RollTextE31[], gOv021_RollTextE32[];
extern char gOv021_RollTextE33[], gOv021_RollTextE34[], gOv021_RollTextE35[], gOv021_RollTextE36[];
extern char gOv021_RollTextE37[], gOv021_RollTextE38[], gOv021_RollTextE39[], gOv021_RollTextE40[];
extern char gOv021_RollTextE41[], gOv021_RollTextE42[], gOv021_RollTextE43[], gOv021_RollTextE44[];
extern char gOv021_RollTextE45[], gOv021_RollTextE46[], gOv021_RollTextE47[], gOv021_RollTextE48[];
extern char gOv021_RollTextE49[], gOv021_RollTextE50[], gOv021_RollTextE51[], gOv021_RollTextE52[];
extern char gOv021_RollTextE53[], gOv021_RollTextE54[], gOv021_RollTextE55[], gOv021_RollTextE56[];
extern char gOv021_RollTextE57[], gOv021_RollTextE58[], gOv021_RollTextE59[], gOv021_RollTextE60[];
extern char gOv021_RollTextE61[], gOv021_RollTextE62[], gOv021_RollTextE63[], gOv021_RollTextE64[];
extern char gOv021_RollTextE65[], gOv021_RollTextE66[], gOv021_RollTextE67[], gOv021_RollTextE68[];
extern char gOv021_RollTextE69[], gOv021_RollTextE70[], gOv021_RollTextE71[], gOv021_RollTextE72[];
extern char gOv021_RollTextE73[], gOv021_RollTextE74[], gOv021_RollTextE75[], gOv021_RollTextE76[];
extern char gOv021_RollTextE77[], gOv021_RollTextE78[], gOv021_RollTextE79[];

/* The texts of the credits outside Japan: 0 to 19 are headings, the others names. The Japanese
 * table has the same order. */
char *gOv021_RollTextsEnglish[ROLL_TEXTS] = {
    gOv021_RollTextE00, gOv021_RollTextE01, gOv021_RollTextE02, gOv021_RollTextE03,
    gOv021_RollTextE04, gOv021_RollTextE05, gOv021_RollTextE06, gOv021_RollTextE07,
    gOv021_RollTextE08, gOv021_RollTextE09, gOv021_RollText10, gOv021_RollText11,
    gOv021_RollTextE12, gOv021_RollTextE13, gOv021_RollText14, gOv021_RollTextE15,
    gOv021_RollTextE16, gOv021_RollTextE17, gOv021_RollText18, gOv021_RollText14,
    gOv021_RollTextE20, gOv021_RollTextE21, gOv021_RollTextE22, gOv021_RollTextE23,
    gOv021_RollTextE24, gOv021_RollTextE25, gOv021_RollTextE26, gOv021_RollTextE27,
    gOv021_RollTextE28, gOv021_RollTextE29, gOv021_RollTextE30, gOv021_RollTextE31,
    gOv021_RollTextE32, gOv021_RollTextE33, gOv021_RollTextE34, gOv021_RollTextE35,
    gOv021_RollTextE36, gOv021_RollTextE37, gOv021_RollTextE38, gOv021_RollTextE39,
    gOv021_RollTextE40, gOv021_RollTextE41, gOv021_RollTextE42, gOv021_RollTextE43,
    gOv021_RollTextE44, gOv021_RollTextE45, gOv021_RollTextE46, gOv021_RollTextE47,
    gOv021_RollTextE48, gOv021_RollTextE49, gOv021_RollTextE50, gOv021_RollTextE51,
    gOv021_RollTextE52, gOv021_RollTextE53, gOv021_RollTextE54, gOv021_RollTextE55,
    gOv021_RollTextE56, gOv021_RollTextE57, gOv021_RollTextE58, gOv021_RollTextE59,
    gOv021_RollTextE60, gOv021_RollTextE61, gOv021_RollTextE62, gOv021_RollTextE63,
    gOv021_RollTextE64, gOv021_RollTextE65, gOv021_RollTextE66, gOv021_RollTextE67,
    gOv021_RollTextE68, gOv021_RollTextE69, gOv021_RollTextE70, gOv021_RollTextE71,
    gOv021_RollTextE72, gOv021_RollTextE73, gOv021_RollTextE74, gOv021_RollTextE75,
    gOv021_RollTextE76, gOv021_RollTextE77, gOv021_RollTextE78, gOv021_RollTextE79,
};
