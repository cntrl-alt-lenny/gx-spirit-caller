#include "../game/profile_buffer_text.h"
#include "../game/profile_text.h"
#include "../game/network_text.h"

#include "../game/buddy_service.h"

int Gpi_ReadNextField(GpConnection **connection, char *text, int *offset, char *key, char *value) {
    int c;
    char *start;
    int n;
    int count;
    if (text == 0) {
        Assert_Fail(gGpiBufferNotNullAssert, gGpiUtilityFileName, 0, 0x199);
    }
    if (key == 0) {
        Assert_Fail(gGpiKeyNotNullAssert, gGpiUtilityFileName, 0, 0x19a);
    }
    if (value == 0) {
        Assert_Fail(gGpiAssertValueNotNull, gGpiUtilityFileName, 0, 0x19b);
    }
    start = text + *offset;
    if (*start != '\\') {
        Gpi_SetError(connection, GP_ERROR_UNEXPECTED_DATA, gGpiParseError);
        Gpi_QueueError(connection, GP_CONNECTION_FAILED, GP_FATAL);
        return GP_CONNECTION_FAILED;
    }
    c = start[1];
    text = start + 2;
    n = 0;
    while (c != '\\') {
        if (c == 0) {
            Gpi_SetError(connection, GP_ERROR_UNEXPECTED_DATA, gGpiParseError);
            Gpi_QueueError(connection, GP_CONNECTION_FAILED, GP_FATAL);
            return GP_CONNECTION_FAILED;
        }
        if (n == 0x1ff) {
            Gpi_SetError(connection, GP_ERROR_UNEXPECTED_DATA, gGpiParseError);
            Gpi_QueueError(connection, GP_CONNECTION_FAILED, GP_FATAL);
            return GP_CONNECTION_FAILED;
        }
        *key++ = c;
        c = *text++;
        n++;
    }
    *key = 0;
    count = 0;
    while ((c = *text++) != '\\' && c != 0) {
        if (count == 0x1ff) {
            Gpi_SetError(connection, GP_ERROR_UNEXPECTED_DATA, gGpiParseError);
            Gpi_QueueError(connection, GP_CONNECTION_FAILED, GP_FATAL);
            return GP_CONNECTION_FAILED;
        }
        *value++ = c;
        count++;
    }
    *value = 0;
    *offset += text - start - 1;
    return 0;
}
