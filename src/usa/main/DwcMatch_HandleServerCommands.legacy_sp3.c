/* DwcMatch_HandleServerCommands: carry out the commands of other consoles that came through the
 * server list, while a match is being set up or friends may still join one. data is not moved on in
 * the loop, so of several commands in one packet the first would be carried out each time. */
#include "../game/dwc_session.h"
#include <runtime/string_compare.h>

extern unsigned char gDwcMatchServerCommandMagic[];       /* "SBCM" */

extern int Dwc_GetSessionState(void);
extern int DwcMatch_HandleMatchCommand(int command, int profileId, int address, int port,
                                       int *values, int count);

void DwcMatch_HandleServerCommands(unsigned char *data, int size, void *user) {
    DwcServerCommand head;
    int values[32];
    unsigned int offset = 0;

    if (Dwc_GetSessionState() != DWC_SESSION_MATCHING) {
        if (Dwc_GetSessionState() != DWC_SESSION_MATCHED) {
            return;
        }
        if (DWC_MATCH->type != DWC_MATCH_HOST
            && DWC_MATCH->type != DWC_MATCH_JOIN) {
            return;
        }
    }
    while (offset + sizeof(head) <= size) {
        func_02094688(data, &head, sizeof(head));
        if (strncmp(head.magic, gDwcMatchServerCommandMagic, sizeof(head.magic)) != 0) {
            return;
        }
        if (head.version != DWC_MATCH_VERSION) {
            return;
        }
        func_02094688(data + sizeof(head), values, head.size);
        if (DwcMatch_HandleMatchCommand(head.command, head.profileId, head.address,
                                        head.port, values, head.size >> 2) == 0) {
            return;
        }
        offset += head.size + sizeof(head);
    }
}
