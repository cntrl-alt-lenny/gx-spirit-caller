/* Ov011_GetGoalStep: sign-extend low byte of int at gOv011_Map+0x284.
 *
 *     ldr r0, .L = gOv011_Map
 *     ldr r0, [r0, #0x284]
 *     mov r0, r0, lsl #0x18
 *     mov r0, r0, asr #0x18
 *     bx  lr
 *
 * The `lsl #24; asr #24` is mwcc's idiom for `(signed char)(int)x` —
 * sign-extending the low 8 bits of a 32-bit word. The field is
 * stored full-width (ldr, not ldrb) but only the low byte carries
 * meaning.
 */

typedef struct {
    char _pad[0x284];
    int word;
} ov011_state_284_t;

extern ov011_state_284_t gOv011_Map;

int Ov011_GetGoalStep(void) {
    return (signed char)gOv011_Map.word;
}
