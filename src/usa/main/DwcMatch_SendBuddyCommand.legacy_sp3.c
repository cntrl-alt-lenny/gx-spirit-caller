/* DwcMatch_SendBuddyCommand: send a match command to a player as a buddy message: the fixed start
 * ("GPCM3vMAT"), the command as one byte, then `message` if there is one. */

#include <nitro/os_format.h>

extern int Runtime_GetStringLength(const char *s);
extern void MI_CpuCopyBytes(const void *src, void *dst, int n);
struct GpConnection;
extern int Gp_SendBuddyMessage(struct GpConnection **pp, int profileId, char *buf);
extern char gDwcMatchCommandHeaderFormat[];
extern char gDwcMatchGpcmTag[];
extern char gDwcMatchMatTag[];

int DwcMatch_SendBuddyCommand(void *gpConnection, int command, int profileId, char *message) {
    char buf[0x200];
    char *buf1 = buf + 1;
    int n;
    char *appendPos;

    n = OS_SNPrintf(buf, 0x200, gDwcMatchCommandHeaderFormat, gDwcMatchGpcmTag, 3, gDwcMatchMatTag);
    buf[n] = (unsigned char)command;
    buf1[n] = 0;
    appendPos = buf1 + n;

    if (message != 0) {
        int len2 = Runtime_GetStringLength(message);
        MI_CpuCopyBytes(message, appendPos, len2);
        appendPos[len2] = 0;
    }

    return Gp_SendBuddyMessage(gpConnection, profileId, buf);
}
