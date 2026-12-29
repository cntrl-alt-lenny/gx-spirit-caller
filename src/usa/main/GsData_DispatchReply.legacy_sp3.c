#include <runtime/string_compare.h>
extern void GsData_HandleAuthReply(void *self, int offset);
extern void GsData_HandleProfileIdReply(void *self, int offset);
extern void GsData_HandleGetDataReply(char *s, int unused1);
extern void GsData_HandleSetDataReply(char *s, int unused1);

extern char gGsDataAuthReplyKey[];
extern char gGsDataProfileIdReplyKey[];
extern char gGsDataGetReplyTag[];
extern char gGsDataSetReplyKey[];

void GsData_DispatchReply(char *self, int offset) {
    self[offset] = 0;

    if (strncmp((const unsigned char *)self, (const unsigned char *)gGsDataAuthReplyKey, 8) == 0) {
        GsData_HandleAuthReply(self, offset);
        return;
    }
    if (!strncmp((const unsigned char *)self, (const unsigned char *)gGsDataProfileIdReplyKey, 9)) {
        GsData_HandleProfileIdReply(self, offset);
        return;
    }
    if (!strncmp((const unsigned char *)self, (const unsigned char *)gGsDataProfileIdReplyKey, 9)) {
        GsData_HandleProfileIdReply(self, offset);
        return;
    }
    if (strncmp((const unsigned char *)self, (const unsigned char *)gGsDataGetReplyTag, 8) == 0) {
        GsData_HandleGetDataReply(self, offset);
        return;
    }
    {
        int r = strncmp((const unsigned char *)self, (const unsigned char *)gGsDataSetReplyKey, 8);
        if (r != 0) {
            return;
        }
    }
    GsData_HandleSetDataReply(self, offset);
}
