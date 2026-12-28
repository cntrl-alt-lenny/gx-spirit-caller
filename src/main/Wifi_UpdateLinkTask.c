/* Wifi_UpdateLinkTask: if (self->f30) helper1; else { helper2(self, 0x400); h3; h4; }.
 *
 *     push {r3, lr}
 *     ldr r1, [r0, #0x30]; cmp r1, #0; beq L_else
 *     bl Task_EndNode(self); pop
 *     L_else: mov r1, #0x400; bl Wifi_SendQueuedMessages(self, 0x400)
 *     bl Wifi_GetSession; bl Wifi_UpdateSession; pop
 */
struct F02034548 {
    char pad[0x30];
    int f30;
};

extern void Task_EndNode(struct F02034548 *node);
extern void Wifi_SendQueuedMessages(struct F02034548 *self, int n);
struct WifiSession;                 /* game/wifi_session.h */
extern struct WifiSession *Wifi_GetSession(void);
extern void Wifi_UpdateSession(struct WifiSession *session);

void Wifi_UpdateLinkTask(struct F02034548 *self) {
    if (self->f30 != 0) {
        Task_EndNode(self);
        return;
    }
    Wifi_SendQueuedMessages(self, 0x400);
    Wifi_UpdateSession(Wifi_GetSession());
}
