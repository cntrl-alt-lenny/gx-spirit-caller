struct LinkSendList;                /* game/wifi_session.h */

extern int Link_ReadKind(void);
extern int Wireless_Send(int channel, void *buffer, int size);
extern struct LinkSendList *SendQueue_GetCurrent(void);
extern void *SendQueue_AllocCleared(struct LinkSendList *list, int size);
extern void MI_CpuCopyBytes(const void *src, void *dst, unsigned int size);
extern int Dwc_GetLocalPlayerId(void);
extern void Link_DoNothingAfterSend(int result, int id, unsigned short channel,
                                    unsigned short sender);
extern int Link_QueueSend(struct LinkSendList *list, unsigned short channel, int sender, int flags,
                          int size, void *data,
                          void (*done)(int, int, unsigned short, unsigned short));

int Link_Send(int channel, void *data, int size) {
    int mode = Link_ReadKind();

    switch (mode) {
    case 1:
        return Wireless_Send(channel, data, size);
    case 2: {
        struct LinkSendList *work = SendQueue_GetCurrent();
        void *buffer = SendQueue_AllocCleared(work, size);
        struct LinkSendList *c;
        int d, result;

        MI_CpuCopyBytes(data, buffer, size);

        c = SendQueue_GetCurrent();
        d = Dwc_GetLocalPlayerId();
        result = Link_QueueSend(c, channel, d, 0, size, buffer, Link_DoNothingAfterSend);
        return result != -1;
    }
    }
    return 0;
}
