/* Errors 0 and 15 report success and failure to the callback. Other errors are stored. */

typedef void (*WhSentFunc)(int succeeded);

typedef struct {
    char            _pad0[0x2];
    unsigned short  error;       /* +0x2 */
    char            _pad1[0x1c];
    WhSentFunc      onSent;      /* +0x20 */
} WhSendAnswer;

extern void Wh_SetError(unsigned int error);

void Wh_OnDataSent(WhSendAnswer *answer) {
    unsigned short error = answer->error;
    if (error != 0 && error != 0xf) {
        Wh_SetError(error);
        return;
    }
    if (answer->onSent == 0) return;
    answer->onSent(error == 0 ? 1 : 0);
}
