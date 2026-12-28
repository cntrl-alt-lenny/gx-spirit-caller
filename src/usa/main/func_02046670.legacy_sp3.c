extern void Dwc_StepConnection(void);
extern int Dwc_IsLinkLost(void);
extern void Dwc_SetError(int error, int code);
extern void Dwc_CloseConnection(void);

/* EUR also builds an error code here; this version always reports error 8 with code 0. */
int Dwc_HandleLinkLoss(void) {
    Dwc_StepConnection();
    if (Dwc_IsLinkLost() == 0) {
        return 0;
    }
    Dwc_SetError(8, 0);
    Dwc_CloseConnection();
    return 1;
}
