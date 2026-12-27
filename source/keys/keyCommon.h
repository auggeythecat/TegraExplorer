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

bool validateKey(const u8* key);

#define        GET_KEY(keyName) (teKeys.keyName)
#define DOES_KEY_EXIST(keyName) validateKey(GET_KEY(keyName))

#define VALIDATE_KEYS_1(_1)                                 { if (DOES_KEY_EXIST(_1)                                                                                                                                                                                ) drawError(TE_ERROR_KEY_DERIVATION_FAILED_PRECONDITION); }
#define VALIDATE_KEYS_2(_1, _2)                             { if (DOES_KEY_EXIST(_1) || DOES_KEY_EXIST(_2)                                                                                                                                                          ) drawError(TE_ERROR_KEY_DERIVATION_FAILED_PRECONDITION); }
#define VALIDATE_KEYS_3(_1, _2, _3)                         { if (DOES_KEY_EXIST(_1) || DOES_KEY_EXIST(_2) || DOES_KEY_EXIST(_3)                                                                                                                                    ) drawError(TE_ERROR_KEY_DERIVATION_FAILED_PRECONDITION); }
#define VALIDATE_KEYS_4(_1, _2, _3, _4)                     { if (DOES_KEY_EXIST(_1) || DOES_KEY_EXIST(_2) || DOES_KEY_EXIST(_3) || DOES_KEY_EXIST(_4)                                                                                                              ) drawError(TE_ERROR_KEY_DERIVATION_FAILED_PRECONDITION); }
#define VALIDATE_KEYS_5(_1, _2, _3, _4, _5)                 { if (DOES_KEY_EXIST(_1) || DOES_KEY_EXIST(_2) || DOES_KEY_EXIST(_3) || DOES_KEY_EXIST(_4) || DOES_KEY_EXIST(_5)                                                                                        ) drawError(TE_ERROR_KEY_DERIVATION_FAILED_PRECONDITION); }
#define VALIDATE_KEYS_6(_1, _2, _3, _4, _5, _6)             { if (DOES_KEY_EXIST(_1) || DOES_KEY_EXIST(_2) || DOES_KEY_EXIST(_3) || DOES_KEY_EXIST(_4) || DOES_KEY_EXIST(_5) || DOES_KEY_EXIST(_6)                                                                  ) drawError(TE_ERROR_KEY_DERIVATION_FAILED_PRECONDITION); }
#define VALIDATE_KEYS_7(_1, _2, _3, _4, _5, _6, _7)         { if (DOES_KEY_EXIST(_1) || DOES_KEY_EXIST(_2) || DOES_KEY_EXIST(_3) || DOES_KEY_EXIST(_4) || DOES_KEY_EXIST(_5) || DOES_KEY_EXIST(_6) || DOES_KEY_EXIST(_7)                                            ) drawError(TE_ERROR_KEY_DERIVATION_FAILED_PRECONDITION); }
#define VALIDATE_KEYS_8(_1, _2, _3, _4, _5, _6, _7, _8)     { if (DOES_KEY_EXIST(_1) || DOES_KEY_EXIST(_2) || DOES_KEY_EXIST(_3) || DOES_KEY_EXIST(_4) || DOES_KEY_EXIST(_5) || DOES_KEY_EXIST(_6) || DOES_KEY_EXIST(_7) || DOES_KEY_EXIST(_8)                      ) drawError(TE_ERROR_KEY_DERIVATION_FAILED_PRECONDITION); }
#define VALIDATE_KEYS_9(_1, _2, _3, _4, _5, _6, _7, _8, _9) { if (DOES_KEY_EXIST(_1) || DOES_KEY_EXIST(_2) || DOES_KEY_EXIST(_3) || DOES_KEY_EXIST(_4) || DOES_KEY_EXIST(_5) || DOES_KEY_EXIST(_6) || DOES_KEY_EXIST(_7) || DOES_KEY_EXIST(_8) || DOES_KEY_EXIST(_9)) drawError(TE_ERROR_KEY_DERIVATION_FAILED_PRECONDITION); }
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
