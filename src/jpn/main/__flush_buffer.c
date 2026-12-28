#include "../game/standard_file.h"
extern void __convert_from_newlines(char *buffer, int *length);
extern void __prep_buffer(volatile StandardFile *p);

int __flush_buffer(StandardFile *stream, unsigned int *out) {
    int buffered = stream->position - stream->buffer;

    if (buffered != 0) {
        int result;

        stream->count = buffered;
        if (stream->binary == 0) {
            __convert_from_newlines(stream->buffer, &stream->count);
        }
        result = stream->writeBuffer(stream->handle, stream->buffer, &stream->writeCount, stream->unk48);
        if (out != 0) {
            *out = stream->count;
        }
        if (result != 0) {
            return result;
        }
        stream->offset += stream->count;
    }
    __prep_buffer(stream);
    return 0;
}
