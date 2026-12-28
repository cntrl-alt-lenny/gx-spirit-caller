/* 0 if one of the fields that matching needs is missing on this server, else the value of the field
 * under gDwcMatchPidKey. The last argument of GsServer_GetIntField is the value for a missing field; the
 * reservation is read a second time with 0 for it. */

extern unsigned char gDwcMatchPidKey[];
extern unsigned char gDwcMatchNumPlayersKey[];
extern unsigned char data_020ff994[];
extern unsigned char gDwcMatchTypeKey[];
extern unsigned char gDwcMatchReservationKey[];
extern unsigned char data_020ff9b8[];
struct GsServer;
extern int GsServer_GetIntField(struct GsServer *server, const unsigned char *name, int fallback);

int DwcMatch_CheckServerFields(void *self) {
    if (GsServer_GetIntField(self, gDwcMatchNumPlayersKey, -1) == -1) return 0;
    if (GsServer_GetIntField(self, data_020ff994, -1) == -1) return 0;
    if (GsServer_GetIntField(self, gDwcMatchTypeKey, -1) == -1) return 0;
    if (GsServer_GetIntField(self, gDwcMatchReservationKey, -1) == -1) {
        if (GsServer_GetIntField(self, gDwcMatchReservationKey, 0) == 0) return 0;
    }
    if (GsServer_GetIntField(self, data_020ff9b8, -1) == -1) return 0;
    return GsServer_GetIntField(self, gDwcMatchPidKey, 0);
}
