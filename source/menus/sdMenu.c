/*—————————————————————————————————————————————————————————————————————————————
 — Copyright (c) 2026 auggiethecat!                                           —
 —                                                                            —
 — All code was handwritten without the assistance of a Large Language Model. —
 —                                                                            —
 — This program is free software; you can redistribute it and/or modify it    —
 — under the terms and conditions of the GNU General Public License,          —
 — version 2, as published by the Free Software Foundation.                   —
 —                                                                            —
 — This program is distributed in the hope it will be useful, but WITHOUT     —
 — ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or      —
 — FITNESS FOR A PARTICULAR PURPOSE.  See the GNU General Public License for  —
 — more details.                                                              —
 —                                                                            —
 — You should have received a copy of the GNU General Public License          —
 — along with this program.  If not, see <http://www.gnu.org/licenses/>.      —
 —————————————————————————————————————————————————————————————————————————————*/

#include "sdMenu.h"

#include <libs/fatfs/ff.h>
#include <mem/heap.h>
#include <storage/sd.h>
#include <string.h>
#include <utils/sprintf.h>
#include <utils/types.h>

#include "../gfx/menu.h"
#include "../gfx/gfx.h"
#include "../util/vector.h"
#include "../util/utils.h"
#include "../util/sPrintF.h"
#include "../util/math.h"


const char* fileSizes[4] = {
    FILESIZE_POSTFIX_BYTE    ,
    FILESIZE_POSTFIX_KILOBYTE,
    FILESIZE_POSTFIX_MEGABYTE,
    FILESIZE_POSTFIX_GIGABYTE,
};

static vector_t _listDirs(const char* path) {
    int res = 0;
    DIR dir;
    FILINFO fno;

    FILINFO* files = newVec(FILINFO, 16);
    if (!files) return NULL;

    sd_mount();

    res = f_opendir(&dir, path);
    if (res)
        goto out;

    for (;;) {
        res = f_readdir(&dir, &fno);
        if (res || !fno.fname[0])
            break;

        vecPushBack(files, fno);
    }

    f_closedir(&dir);
    sd_unmount();
    return files;
out:
    f_closedir(&dir);
    vecFree(files);
    sd_unmount();
    return NULL;
}

void pushsdMenu(char* path) {
    FILINFO* files = _listDirs(path);
    if (!files) return;

    const u32 fileCount = vecGetCount(files);

    menuEntry_t* entries = (menuEntry_t*)malloc((fileCount + 4) * sizeof(menuEntry_t));
    if (!entries) goto out;

    u32 i = 0;
    entries[i++] = ENT_SEPARATOR();
    entries[i++] = ENT_BACK(COLOR_ORANGE, "<- Back");
    entries[i++] = ENT_HANDLER(COLOR_LIGHT_GREY, "Special function button", powerOff);

    for (u32 j = 0; j < vecGetCount(files); i++, j++) {
        const bool isDir = files[j].fattrib & AM_DIR ? true : false;
        char fullPath[FF_MAX_LFN + 10]; // I think sd:/ wouldn't be counted, but I'm just going to add 10 to be safe.
        sPrintF(fullPath, "%s%s/", path, files[j].fname);

        // TODO: unsafe!
        char* caption = malloc(SCREEN_WIDTH / gfxCon.fntsz);
        if (isDir) {
            sPrintF(caption, "%c%c%s", '|', GFX_CHAR_FOLDER, files[j].fname);
            if (strlen(caption) >= SDMENU_MAX_CHARS-SDMENU_FILESIZE_MAX_LENGTH) {
                caption[SDMENU_MAX_CHARS-SDMENU_FILESIZE_MAX_LENGTH-3] = '.';
                caption[SDMENU_MAX_CHARS-SDMENU_FILESIZE_MAX_LENGTH-2] = '.';
                caption[SDMENU_MAX_CHARS-SDMENU_FILESIZE_MAX_LENGTH-1] = '.';
                caption[SDMENU_MAX_CHARS-SDMENU_FILESIZE_MAX_LENGTH-0] = '\0';
            }
            entries[i] = ENT_HANDLER_EX(COLOR_GREEN, caption, CAST_HANDLER(pushsdMenu), fullPath);
        } else {
            char fileNameBuf[256];
            sPrintF(fileNameBuf, "%c%c%s", '|', GFX_CHAR_FILE, files[j].fname);

            if (strlen(fileNameBuf) >= SDMENU_MAX_CHARS-SDMENU_FILESIZE_MAX_LENGTH) {
                fileNameBuf[SDMENU_MAX_CHARS-SDMENU_FILESIZE_MAX_LENGTH-3] = '.';
                fileNameBuf[SDMENU_MAX_CHARS-SDMENU_FILESIZE_MAX_LENGTH-2] = '.';
                fileNameBuf[SDMENU_MAX_CHARS-SDMENU_FILESIZE_MAX_LENGTH-1] = '.';
                fileNameBuf[SDMENU_MAX_CHARS-SDMENU_FILESIZE_MAX_LENGTH-0] = '\0';
            }

            const u32 numLength = log10Approximation(files[j].fsize);
            const u32 fileSize = (s32)(files[j].fsize / uintPow(10, numLength));

            // x / (10^log_10(x))

            char fileSizeBuf[SDMENU_FILESIZE_MAX_LENGTH];

            sPrintF(fileSizeBuf, "%d%s%c", fileSize, fileSizes[numLength / 3], '|');

            sPrintF(caption, "%*.s %* s", SDMENU_FILENAME_MAX_LENGTH, fileNameBuf, SDMENU_FILESIZE_MAX_LENGTH-1, fileSizeBuf);

            entries[i] = ENT_HANDLER_EX(COLOR_BLUE, caption, CAST_HANDLER(powerOff), fullPath);
            entries[i].captionStatic = false;
        }
    }

    entries[i] = ENT_END();

    const menu_t sdMenu = {
        .title       = "SD Menu",
        .entries     = entries,
        .count       = i,
        .cursorIndex = 1,
        .x     = 0,    .y = 0,
        .w     = SDMENU_WIDTH,
        .h     = SCREEN_HEIGHT,

        .isOverlay   = false,
        .renderDirty = true,
        .titleStatic = true,
        .fullHeight  = true
    };

    pushMenu(sdMenu);

out:
    vecFree(files);
}