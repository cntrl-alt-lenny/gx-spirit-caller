#include "game/ov015_core.h"

extern const char gOv015_PathMailIndex[], gOv015_PathMailSubject[], gOv015_PathMailText[];

const char *gOv015_MailFiles[MAIL_FILES] = {
    gOv015_PathMailIndex,
    gOv015_PathMailSubject,
    gOv015_PathMailText,
};
