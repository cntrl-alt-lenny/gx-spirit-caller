extern int strncmp(void *left, void *right, int count);
extern void GsData_HandleAuthReply(void *self, int offset);
extern void GsData_HandleProfileIdReply(void *self, int offset);
extern void GsData_HandleGetDataReply(void *self, int offset);
extern void GsData_HandleSetDataReply(void *self, int offset);

extern char gGsDataAuthReplyKey[];
extern char gGsDataProfileIdReplyKey[];
extern char gGsDataGetReplyTag[];
extern char gGsDataSetReplyKey[];

void GsData_DispatchReply(char *self, int offset) {
    self[offset] = 0;

    if (strncmp(self, gGsDataAuthReplyKey, 8) == 0) {
        GsData_HandleAuthReply(self, offset);
        return;
    }
    if (strncmp(self, gGsDataProfileIdReplyKey, 9) == 0) {
        GsData_HandleProfileIdReply(self, offset);
        return;
    }
    if (strncmp(self, gGsDataProfileIdReplyKey, 9) == 0) {
        GsData_HandleProfileIdReply(self, offset);
        return;
    }
    if (strncmp(self, gGsDataGetReplyTag, 8) == 0) {
        GsData_HandleGetDataReply(self, offset);
        return;
    }
    {
        int r = strncmp(self, gGsDataSetReplyKey, 8);
        if (r != 0) {
            return;
        }
    }
    GsData_HandleSetDataReply(self, offset);
}
