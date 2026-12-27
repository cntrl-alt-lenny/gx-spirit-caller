#include <nitro/types.h>
extern char data_020ffb30[], data_020ffb60[], data_020ffb6c[], data_020ffc24[], data_020ffc34[], data_020ffc40[], data_020ffc50[];
extern int Gpi_AppendInt(void *context, void *dst, int unused2);
extern int Gpi_AppendString(void *context, void *buffer, char *text);
extern void Gpi_SetErrorString(void *context, char *message);
extern void Gpi_CopyString(char *dst, char *src, int capacity);
typedef struct State {
    char pad0[0x108];
    int busy;
    char pad1[0x8c];
    int value;
    char pad2[0x3c];
    int status;
} State;
int Gp_RequestBuddy(State **self, int mode, char *path) {
    State *state;
    char a[0x401];
    char *p;
    if (self == 0 || (state = *self) == 0) return 2;
    if (state->busy != 0) return 0;
    if (state->status == 4) {
        Gpi_SetErrorString(self, data_020ffb30);
        return 2;
    }
    if (path == 0) {
        Gpi_SetErrorString(self, data_020ffc24);
        return 2;
    }
    Gpi_CopyString(a, path, 0x401);
    if (*a) {
        p = a;
        do {
            if (*p == '\\') *p = '/';
        } while (*++p);
    }
    Gpi_AppendString(self, (char *)state + 0x1f4, data_020ffc34);
    Gpi_AppendString(self, (char *)state + 0x1f4, data_020ffb60);
    Gpi_AppendInt(self, (char *)state + 0x1f4, state->value);
    Gpi_AppendString(self, (char *)state + 0x1f4, data_020ffc40);
    Gpi_AppendInt(self, (char *)state + 0x1f4, mode);
    Gpi_AppendString(self, (char *)state + 0x1f4, data_020ffc50);
    Gpi_AppendString(self, (char *)state + 0x1f4, a);
    Gpi_AppendString(self, (char *)state + 0x1f4, data_020ffb6c);
    return 0;
}
