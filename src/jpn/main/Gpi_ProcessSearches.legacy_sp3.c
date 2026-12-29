#include "../game/buddy_service.h"

extern int Gpi_ProcessSearchOperation(GpConnection **connection, GpOperation *operation);
extern char gGpiOutOfMemoryText[], gGpiSearchIndexAssertText[], gGpiSearchFileName[];

/* One step of each search that is neither done nor being processed already. */
int Gpi_ProcessSearches(GpConnection **connection) {
    GpConnection *c = *connection;
    GpOperation **searches;
    GpOperation *operation;
    int count = 0;
    int i;
    int result;
    const char *message;

    if (c->numSearches > 0) {
        searches = (GpOperation **)GsMem_Alloc(c->numSearches * 4);
        if (searches == 0) {
            Gpi_SetErrorString(connection, gGpiOutOfMemoryText);
            return GP_OUT_OF_MEMORY;
        }
        operation = c->operations;
        if (operation != 0) {
            message = gGpiSearchIndexAssertText;
            do {
                if (operation->type == OPERATION_SEARCH && operation->state != SEARCH_DONE &&
                    ((GpSearch *)operation->data)->processing == 0) {
                    if (count >= c->numSearches) {
                        Assert_Fail(message, gGpiSearchFileName, 0, 0x563);
                    }
                    searches[count++] = operation;
                    ((GpSearch *)operation->data)->processing = 1;
                }
                operation = operation->next;
            } while (operation != 0);
        }
        for (i = 0; i < count; i++) {
            result = Gpi_ProcessSearchOperation(connection, searches[i]);
            if (result != GP_NO_ERROR) {
                searches[i]->result = result;
            }
        }
        for (i = 0; i < count; i++) {
            GpSearch *search = searches[i]->data;

            search->processing = 0;
            if (search->remove != 0) {
                Gpi_RemoveOperation(connection, searches[i]);
            }
        }
        GsMem_Free(searches);
    }
    return GP_NO_ERROR;
}
