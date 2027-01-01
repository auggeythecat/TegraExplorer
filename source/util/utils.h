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

#ifndef _UTILS_H
#define _UTILS_H

#include <utils/types.h>

#define AMS_PAYLOAD_PATH    "sd:/atmosphere/reboot_payload.bin"
#define HEKATE_PAYLOAD_PATH "sd:/bootloader/update.bin"

#define IS_ERISTA() (hw_get_chip_id() == GP_HIDREV_MAJOR_T210   )
#define IS_MARIKO() (hw_get_chip_id() == GP_HIDREV_MAJOR_T210B01)

#define IS_PROD() (fuse_read_hw_state() == FUSE_NX_HW_STATE_PROD)
#define  IS_DEV() (fuse_read_hw_state() == FUSE_NX_HW_STATE_DEV )

void powerOff();
void rebootRCM();
void rebootFuseBypass();
void rebootOFW();

void launchPayload(const char* path);
void launchHekate();
void launchAtmosphere();

u32 fuseReadBootROMRevision();

#define TE_UNUSED(x) (void)(x)

#define TE_UNREACHABLE  __builtin_unreachable();
#define TE_NORETURN     __attribute__((noreturn))

#define TE_OPTIMIZE_O3  __attribute__((optimize("O3")))
#define TE_OPTIMIZE_O2  __attribute__((optimize("O2")))
#define TE_OPTIMIZE_O1  __attribute__((optimize("O1")))
#define TE_OPTIMIZE_O0  __attribute__((optimize("O0")))
#define TE_OPTIMIZE_Os  __attribute__((optimize("Os")))
#define TE_OPTIMIZE_Oz  __attribute__((optimize("Oz")))

#define TE_TARGET_ARM   __attribute__((target("arm")))
#define TE_TARGET_THUMB __attribute__((target("thumb")))

#define TE_ALIAS(name) __attribute__((alias(name)))

#define TE_VALUE_TO_STRING(x) (#x)
#define TE_MACRO_VALUE(x)     (TE_VALUE_TO_STRING(x))

#define TE_TOKEN_PASTE_2_IMPL(a, b   ) a##b
#define      TE_TOKEN_PASTE_2(a, b   ) TE_TOKEN_PASTE_2_IMPL(a, b   )
#define TE_TOKEN_PASTE_3_IMPL(a, b, c) a##b##c
#define      TE_TOKEN_PASTE_3(a, b, c) TE_TOKEN_PASTE_3_IMPL(a, b, c)

#define TE_STATIC_ASSERT(x, error) (_Static_assert((x), error))

#define TE_SIZE_OF(x)        (sizeof(x))
#define TE_SIZE_OF_CHAR(c)   (TE_SIZE_OF(c)>>2)
#define TE_SIZE_OF_STRING(s) (TE_SIZE_OF(s)-1)

#define TE_BUILTIN_CLZ(x) (__builtin_clz(x))
#define TE_BUILTIN_CTZ(x) (__builtin_ctz(x))
#endif //_UTILS_H