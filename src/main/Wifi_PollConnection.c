/* Wifi_PollConnection: same shape as Layer_GetMappingOfEngine.
 *
 *     stmdb sp!, {r3, lr}
 *     bl    Dwc_StepConnection
 *     bl    Dwc_CheckConnectionCompletion
 *     ldmia sp!, {r3, pc}
 */

extern void Dwc_StepConnection(void);
extern int Dwc_CheckConnectionCompletion(void);

/* Every caller passes the Wifi_GetSession() object; it is not used here. */
struct WifiSession;
int Wifi_PollConnection(struct WifiSession *p) {
    Dwc_StepConnection();
    return Dwc_CheckConnectionCompletion();
}
