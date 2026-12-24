/* WcmInitOption: write the constant 0x00AAA082 into the global singleton's
 * field at byte offset 0x2264.
 *
 *   ldr base; ldr [base]; add #0x2000; str #0xaaa082 -> [.,#0x264]
 *   -> (*gWcmWork)->field_2264 = 0xaaa082;
 */

typedef struct {
    char _pad[0x2264];
    int field_2264;   /* +0x2264 */
} Singleton3;

extern Singleton3 *gWcmWork;

void WcmInitOption(void) {
    gWcmWork->field_2264 = 0xaaa082;
}
