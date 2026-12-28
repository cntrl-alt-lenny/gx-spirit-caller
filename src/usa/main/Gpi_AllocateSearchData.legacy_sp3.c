#include <runtime/string.h>
#include "../game/buddy_service.h"

extern char gGpiOutOfMemoryText[];

int Gpi_AllocateSearchData(GpConnection **connection, GpSearch **out, int type) {
    GpSearch *search = (GpSearch *)GsMem_Alloc(sizeof(GpSearch));

    if (search == 0) {
        Gpi_SetErrorString(connection, gGpiOutOfMemoryText);
        return GP_OUT_OF_MEMORY;
    }
    memset(search, 0, sizeof(GpSearch));
    search->type = type;
    search->socket = -1;
    search->inputBuffer.buffer = 0;
    search->inputBuffer.len = 0;
    search->inputBuffer.pos = 0;
    search->inputBuffer.capacity = 0;
    search->outputBuffer.len = 0;
    search->outputBuffer.pos = 0;
    search->outputBuffer.capacity = 0x1000;
    search->outputBuffer.buffer = (char *)GsMem_Alloc(search->outputBuffer.capacity + 1);
    if (search->outputBuffer.buffer != 0) {
        search->processing = 0;
        search->remove = 0;
        *out = search;
        return GP_NO_ERROR;
    }
    Gpi_SetErrorString(connection, gGpiOutOfMemoryText);
    return GP_OUT_OF_MEMORY;
}
