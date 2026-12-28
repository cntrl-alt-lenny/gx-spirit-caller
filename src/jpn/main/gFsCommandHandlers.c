/* gFsCommandHandlers: the file system's own function for each command (FSi_TranslateCommand). */
#include <nitro/fs_inner.h>

extern FSCommandFunction Fs_HandleCloseFile;
extern FSCommandFunction Fs_HandleOpenDirect;
extern FSCommandFunction Fs_HandleOpenById;
extern FSCommandFunction Fs_BuildPath;
extern FSCommandFunction Fs_FindPathComponents;
extern FSCommandFunction Fs_ReadDirectoryEntry;
extern FSCommandFunction Fs_SeekDirectory;
extern FSCommandFunction Fs_HandleWrite;
extern FSCommandFunction Fs_HandleRead;

FSCommandFunction *const gFsCommandHandlers[9] = {
    Fs_HandleRead,
    Fs_HandleWrite,
    Fs_SeekDirectory,
    Fs_ReadDirectoryEntry,
    Fs_FindPathComponents,
    Fs_BuildPath,
    Fs_HandleOpenById,
    Fs_HandleOpenDirect,
    Fs_HandleCloseFile,
};
