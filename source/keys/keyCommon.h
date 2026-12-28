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

#ifndef _KEYCOMMON_H
#define _KEYCOMMON_H

#include <utils/types.h>

#include "../util/utils.h"
#include "../util/varidiadicMacro.h"

#include <sec/se.h>

typedef struct _teKeys_t {
    union {
        struct {
            u8 bisTweak00[SE_KEY_128_SIZE];
            u8 bisCrypt00[SE_KEY_128_SIZE];
        };

        u8 bis00[SE_KEY_256_SIZE];
    };

    union {
        struct {
            u8 bisTweak01[SE_KEY_128_SIZE];
            u8 bisCrypt01[SE_KEY_128_SIZE];
        };

        u8 bis01[SE_KEY_256_SIZE];
    };

    union {
        struct {
            u8 bisTweak02[SE_KEY_128_SIZE];
            u8 bisCrypt02[SE_KEY_128_SIZE];
        };

        u8 bis02[SE_KEY_256_SIZE];
    };

    union {
        struct {
            u8 bisTweak03[SE_KEY_128_SIZE];
            u8 bisCrypt03[SE_KEY_128_SIZE];
        };

        u8 bis03[SE_KEY_256_SIZE];
    };

    u8 master00[SE_KEY_128_SIZE];

    // Unused on Mariko.
    u8 TSECRoot[SE_KEY_128_SIZE];
    u8 TSEC[SE_KEY_128_SIZE];
    u8 keyblobKey00[SE_KEY_128_SIZE];
    u8 console[SE_KEY_128_SIZE];

    u8 device[SE_KEY_128_SIZE];
    u8 specializedDevice[SE_KEY_128_SIZE];
} teKeys_t;

extern teKeys_t teKeys;

#define VALIDATE_KEY(keyName) (memcmp(GET_KEY(keyName), "\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00", 16) == 0)

#define    GET_KEY(keyName) teKeys.keyName
#define DERIVE_KEY(keyName) deriveKey_##keyName()

#define VALIDATE_KEYS_1(_1)                                 { if (VALIDATE_KEY(_1)                                                                                                                                                                ) DRAW_ERROR(TE_ERROR_KEY_DERIVATION_FAILED_PRECONDITION); return; }
#define VALIDATE_KEYS_2(_1, _2)                             { if (VALIDATE_KEY(_1) || VALIDATE_KEY(_2)                                                                                                                                            ) DRAW_ERROR(TE_ERROR_KEY_DERIVATION_FAILED_PRECONDITION); return; }
#define VALIDATE_KEYS_3(_1, _2, _3)                         { if (VALIDATE_KEY(_1) || VALIDATE_KEY(_2) || VALIDATE_KEY(_3)                                                                                                                        ) DRAW_ERROR(TE_ERROR_KEY_DERIVATION_FAILED_PRECONDITION); return; }
#define VALIDATE_KEYS_4(_1, _2, _3, _4)                     { if (VALIDATE_KEY(_1) || VALIDATE_KEY(_2) || VALIDATE_KEY(_3) || VALIDATE_KEY(_4)                                                                                                    ) DRAW_ERROR(TE_ERROR_KEY_DERIVATION_FAILED_PRECONDITION); return; }
#define VALIDATE_KEYS_5(_1, _2, _3, _4, _5)                 { if (VALIDATE_KEY(_1) || VALIDATE_KEY(_2) || VALIDATE_KEY(_3) || VALIDATE_KEY(_4) || VALIDATE_KEY(_5)                                                                                ) DRAW_ERROR(TE_ERROR_KEY_DERIVATION_FAILED_PRECONDITION); return; }
#define VALIDATE_KEYS_6(_1, _2, _3, _4, _5, _6)             { if (VALIDATE_KEY(_1) || VALIDATE_KEY(_2) || VALIDATE_KEY(_3) || VALIDATE_KEY(_4) || VALIDATE_KEY(_5) || VALIDATE_KEY(_6)                                                            ) DRAW_ERROR(TE_ERROR_KEY_DERIVATION_FAILED_PRECONDITION); return; }
#define VALIDATE_KEYS_7(_1, _2, _3, _4, _5, _6, _7)         { if (VALIDATE_KEY(_1) || VALIDATE_KEY(_2) || VALIDATE_KEY(_3) || VALIDATE_KEY(_4) || VALIDATE_KEY(_5) || VALIDATE_KEY(_6) || VALIDATE_KEY(_7)                                        ) DRAW_ERROR(TE_ERROR_KEY_DERIVATION_FAILED_PRECONDITION); return; }
#define VALIDATE_KEYS_8(_1, _2, _3, _4, _5, _6, _7, _8)     { if (VALIDATE_KEY(_1) || VALIDATE_KEY(_2) || VALIDATE_KEY(_3) || VALIDATE_KEY(_4) || VALIDATE_KEY(_5) || VALIDATE_KEY(_6) || VALIDATE_KEY(_7) || VALIDATE_KEY(_8)                    ) DRAW_ERROR(TE_ERROR_KEY_DERIVATION_FAILED_PRECONDITION); return; }
#define VALIDATE_KEYS_9(_1, _2, _3, _4, _5, _6, _7, _8, _9) { if (VALIDATE_KEY(_1) || VALIDATE_KEY(_2) || VALIDATE_KEY(_3) || VALIDATE_KEY(_4) || VALIDATE_KEY(_5) || VALIDATE_KEY(_6) || VALIDATE_KEY(_7) || VALIDATE_KEY(_8) || VALIDATE_KEY(_9)) DRAW_ERROR(TE_ERROR_KEY_DERIVATION_FAILED_PRECONDITION); return; }
// Surely 9 will be enough...

#define VALIDATE_KEYS(...) TE_VA_MACRO_N(VALIDATE_KEYS, __VA_ARGS__)

#define KEYSLOT_TSEC       12
#define KEYSLOT_TSEC_ROOT  13
#define KEYSLOT_MASTER_KEK 13
#define KEYSLOT_MASTER     13
#define KEYSLOT_MARIKO_KEK 12
#define KEYSLOT_SECUREBOOT 14

#define KEYSLOT_WORK       9
#define KEYSLOT_AES        8
#endif //_KEYCOMMON_H
