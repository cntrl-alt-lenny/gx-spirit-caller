/* Writes the paths of the four files of a person. PERSON_BY_LANGUAGE has files for Japanese and others. */
#include <nitro/os_format.h>

#include "../game/ov000_story.h"

char gOv000_SuffixE[4] = "e";
char gOv000_SuffixJ[4] = "j";

void Ov000_WritePortraitPaths(int person, char **paths) {
    PortraitFormats formats = gOv000_PortraitFormats;
    int i;

    if (person < 0) {
        person = 0;
    } else if (person > LAST_PERSON) {
        person = 0;
    }
    if (person == PERSON_BY_LANGUAGE) {
        for (i = 0; i < 4; i++) {
            OS_SPrintf(paths[i], formats.byLanguage[i], person,
                gSave.language ? gOv000_SuffixE : gOv000_SuffixJ);
        }
    } else {
        for (i = 0; i < 4; i++) {
            OS_SPrintf(paths[i], formats.normal[i], person);
        }
    }
}
