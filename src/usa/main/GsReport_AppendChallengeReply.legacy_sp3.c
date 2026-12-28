#include <runtime/string.h>

#include "../game/datagrams.h"

/* Answers a challenge of the server: appends the text, encrypted with the secret key, as Base64 of
 * it filled up with zero bytes to whole groups of 3, so decoding can give extra zeros. `size`
 * counts the final zero of the text; without one, or above 65, nothing is written. */
void GsReport_AppendChallengeReply(GsReport *report, GsReportBuffer *buffer, char *challenge, int size) {
    char text[0x48];
    int keyLength;

    if (size < 1) {
        return;
    }
    if (size > 65) {
        return;
    }
    if (challenge[size - 1] != 0) {
        return;
    }
    strcpy(text, challenge);
    keyLength = Runtime_GetStringLength(report->secretKey);
    GsReport_EncryptBytes(report->secretKey, keyLength, text, size - 1);
    GsReport_EncodeBase64(text, size - 1, buffer->data + buffer->len);
    buffer->len = Runtime_GetStringLength(buffer->data + buffer->len) + 1 + buffer->len;
}
