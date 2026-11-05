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

#ifndef _SDMENU_H
#define _SDMENU_H

#include "../util/utils.h"

// TODO: Decide on how I should format this.
#define FILESIZE_POSTFIX_BYTE     "B" // or "B",   or "  B", or " B", or something else
#define FILESIZE_POSTFIX_KILOBYTE "K" // or "KiB", or "KiB", or "KB", or something else
#define FILESIZE_POSTFIX_MEGABYTE "M" // or "MiB", or "MiB", or "MB", or something else
#define FILESIZE_POSTFIX_GIGABYTE "G" // or "GiB", or "GiB", or "GB", or something else

#define SDMENU_WIDTH     (SCREEN_WIDTH / 2)
#define SDMENU_MAX_CHARS (SDMENU_WIDTH / (gfxCon.fntsz))

#define SDMENU_FILENAME_PREFIX  ("|")
#define SDMENU_FILESIZE_POSTFIX ("|")

#define SDMENU_FILENAME_LENGTH(x)  (TE_SIZE_OF_STRING(SDMENU_FILENAME_PREFIX) + TE_SIZE_OF(char) + strlen(x))
#define SDMENU_FILENAME_MAX_LENGTH (SDMENU_MAX_CHARS - SDMENU_FILESIZE_MAX_LENGTH)

#define SDMENU_FILESIZE_LENGTH(x)  (log10Approximation(x) + TE_SIZE_OF_STRING(FILESIZE_POSTFIX_GIGABYTE) + TE_SIZE_OF_CHAR(SDMENU_FILESIZE_POSTFIX))
#define SDMENU_FILESIZE_MAX_LENGTH (TE_SIZE_OF_CHAR(' ') + TE_SIZE_OF_STRING("1024") + TE_SIZE_OF_STRING(FILESIZE_POSTFIX_GIGABYTE) + TE_SIZE_OF_STRING(SDMENU_FILESIZE_POSTFIX))
// TODO: Can 1000+ be displayed? ^


void pushsdMenu(char* path);

#endif //_SDMENU_H