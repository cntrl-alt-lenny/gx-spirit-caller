#ifndef NITRO_FS_QUEUE_H_
#define NITRO_FS_QUEUE_H_

/* The archive holds a sentinel link. The other links start each queued file. */
typedef struct FsQueueLink {
    struct FsQueueLink *prev;
    struct FsQueueLink *next;
} FsQueueLink;

#endif
