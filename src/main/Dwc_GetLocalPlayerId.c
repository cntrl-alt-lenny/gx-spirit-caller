/* Dwc_GetLocalPlayerId: returns `data->p ? (unsigned char)data->p->b_2c : 0`.
 *
 *     ldr r0, .L_02046adc
 *     ldr r0, [r0, #0x0]
 *     cmp r0, #0x0
 *     ldrneb r0, [r0, #0x2c]
 *     moveq r0, #0x0
 *     bx  lr
 */

typedef struct {
    char          _pad[0x2c];
    unsigned char b_2c;
} state_0219daec_inner_t;

extern state_0219daec_inner_t *gDwcControl;

int Dwc_GetLocalPlayerId(void) {
    return gDwcControl ? gDwcControl->b_2c : 0;
}
