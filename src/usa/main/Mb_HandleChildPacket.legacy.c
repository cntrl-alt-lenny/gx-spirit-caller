#include "../game/download_play.h"

typedef struct {
    MbReply reply;
    unsigned char rest[16];
} ReplyBuffer;

/* A child can repeat a reply while waiting for the parent to accept, download or boot. */
void Mb_HandleChildPacket(WmReceivedEntry *entry, unsigned int child) {
    ReplyBuffer buffer;
    MbRequest request;
    unsigned int state, index;
    MbRequest *data;
    unsigned char type;
    unsigned int game;

    if (child == 0) {
        return;
    }
    if (child > MB_CHILD_COUNT) {
        return;
    }
    data = (MbRequest *)Mb_DecodeChildPacket(entry->data, &buffer.reply, child);
    type = buffer.reply.type;
    index = child - 1;
    state = gMbWork->childStates[index];
    switch (type) {
    case MB_REPLY_NOTHING:
        break;
    case MB_REPLY_REQUEST_PIECE:
        if (state == MB_CHILD_CONNECTED) {
            int i;

            if (data == 0) {
                return;
            }
            MI_CpuCopyBytes(data, &request, MB_REQUEST_SIZE);
            i = child - 1;
            gMbWork->gameIds[i] = request.gameId;
            gMbWork->unk148a[i] = request.unk1a;
            MI_CpuCopyBytes(&request.player, &gMbWork->children[i], sizeof(MbPlayer));
            gMbWork->children[i].number = (unsigned char)child;
            Mb_SetChildState(child, MB_CHILD_ASKING, &request.player);
        }
        if (state == MB_CHILD_ASKING) {
            unsigned char playerCount = 0;

            game = data->gameIndex;
            if (game >= MB_GAME_COUNT || MB_GAME(game).isActive == 0 ||
                gMbWork->gameIds[index] != MB_GAME(game).program->gameId) {
                gMbWork->childRequests[index] = MB_REQUEST_REFUSE;
            } else {
                unsigned short joined = MB_GAME(game).joinedAids;
                unsigned char i;

                for (i = 0; i < MB_CHILD_COUNT + 1; i++) {
                    if ((1 << i) & joined) {
                        playerCount++;
                    }
                }
                if (playerCount >= MB_GAME(game).program->maxPlayers) {
                    gMbWork->childRequests[index] = MB_REQUEST_NONE;
                    Mb_SetChildState(child, MB_CHILD_GAME_FULL, 0);
                    return;
                }
            }
            switch (gMbWork->childRequests[index]) {
            case MB_REQUEST_ACCEPT:
                if (gMbWork->acceptedAids & (1 << child)) {
                    return;
                }
                gMbWork->acceptedCount++;
                index = child - 1;
                gMbWork->acceptedAids |= 1 << child;
                gMbWork->childGames[index] = game;
                MB_GAME(game).joinedAids |= 1 << child;
                MB_GAME(game).changedAids |= 1 << child;
                gMbWork->childRequests[index] = MB_REQUEST_NONE;
                Mb_SetChildState(child, MB_CHILD_ACCEPTED, 0);
                return;
            case MB_REQUEST_REFUSE:
                gMbWork->childRequests[index] = MB_REQUEST_NONE;
                Mb_SetChildState(child, MB_CHILD_REFUSED, 0);
                return;
            }
        }
        return;
    case MB_REPLY_LAYOUT_RECEIVED:
        if (state == MB_CHILD_ACCEPTED) {
            Mb_SetChildState(child, MB_CHILD_WAITING, 0);
            return;
        }
        if (state == MB_CHILD_WAITING) {
            if (gMbWork->childRequests[index] != MB_REQUEST_DOWNLOAD) {
                return;
            }
            game = ((unsigned char *)gMbWork->childGames)[index];
            MB_GAME(game).downloadingAids |= 1 << child;
            MB_GAME(game).currentBlock = 0;
            gMbWork->childRequests[index] = MB_REQUEST_NONE;
            Mb_SetChildState(child, MB_CHILD_DOWNLOADING, 0);
        }
        return;
    case MB_REPLY_WANTED_BLOCK: {
        unsigned char requestedGame;

        if (state != MB_CHILD_DOWNLOADING) {
            return;
        }
        requestedGame = gMbWork->childGames[index];
        if (requestedGame == (unsigned char)MB_NO_GAME) {
            return;
        }
        MB_GAME(requestedGame).wantedBlock =
            Mb_GetLargerValue(MB_GAME(requestedGame).wantedBlock, buffer.reply.body.block);
        gMbRequestedGameMask |= 1 << requestedGame;
        return;
    }
    case MB_REPLY_FINISHED:
        if (state == MB_CHILD_DOWNLOADING) {
            game = ((unsigned char *)gMbWork->childGames)[index];
            if (game == (unsigned char)MB_NO_GAME) {
                return;
            }
            MB_GAME(game).downloadingAids &= ~(1 << child);
            Mb_SetChildState(child, MB_CHILD_DOWNLOADED, 0);
            return;
        }
        if (state == MB_CHILD_DOWNLOADED) {
            if (gMbWork->childRequests[index] != MB_REQUEST_BOOT) {
                return;
            }
            gMbWork->childRequests[index] = MB_REQUEST_NONE;
            Mb_SetChildState(child, MB_CHILD_BOOTING, 0);
        }
    }
}
