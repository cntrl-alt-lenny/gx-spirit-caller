extern int DwcMatch_CopySlashField(char *out, char *path, int count);
extern unsigned int strtoul(const char *str, char **endptr, int base);
extern int DwcMatch_HandleMatchCommand(int command, int profileId, int address, int port,
                                       int *data, int count);

/* A match command sent as a buddy message: the command's byte, then its values as numbers with '/'
 * between them. */
void DwcMatch_HandleBuddyCommand(int unused, int profileId, char *command) {
    char text[16];
    int values[128];
    int count;

    for (count = 0; count < 128; count++) {
        if (DwcMatch_CopySlashField(text, command + 1, count) == -1) {
            break;
        }
        values[count] = strtoul(text, 0, 10);
    }
    DwcMatch_HandleMatchCommand(*(unsigned char *)command, profileId, 0, 0, values, count);
}
