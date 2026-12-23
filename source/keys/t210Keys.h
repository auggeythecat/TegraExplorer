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

#ifndef _T210KEYS_H
#define _T210KEYS_H

#include <sec/se_t210.h>
#include <utils/types.h>

typedef struct _t210Keys_t {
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

    u8 device00[SE_KEY_128_SIZE];
    u8 master00[SE_KEY_128_SIZE];

    // Note: this doesn't specify the prod or dev version,
    // since it will only need one of those in any case. Not both.
    u8 tsecroot[SE_KEY_128_SIZE];
} t210Keys_t;

void t210Derive_tsecroot();

void t210Derive_master00();
void t210Derive_device00();
void t210Derive_bis00();
void t210Derive_bis01();
void t210Derive_bis02();
void t210Derive_bis03();

#define KEYSLOT_TSEC_ROOT  13
#define KEYSLOT_MASTER_KEK 13
#define KEYSLOT_MASTER     13

#endif //_T210KEYS_H
