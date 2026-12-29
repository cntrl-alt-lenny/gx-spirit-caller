/* A match command sent as a buddy message: the command's byte, then its values as numbers with '/'
 * between them. */
#include "../game/dwc_peers.h"
#include "../game/string_source.h"

void DwcMatch_HandleBuddyCommand(int unused, int profileId, char *command) {
    char text[16];
    int values[128];
    int count;

    for (count = 0; count < 128; count++) {
        if (DwcMatch_CopySlashField(text, command + 1, count) == -1) {
            break;
        }
        values[count] = strtoul(text, 0, 10);
    }
    DwcMatch_HandleMatchCommand(*(unsigned char *)command, profileId, 0, 0, values, count);
}
