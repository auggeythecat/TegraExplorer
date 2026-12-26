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

#include "keyKeyblob.h"

#include <string.h>

#include <sec/se.h>

#include "keyCommon.h"

#include "../gfx/colors.h"
#include "../util/error.h"

void deriveKey_keyblob00() {
    VALIDATE_KEYS(TSEC /*, secureBoot */)

    const u8 keyblobKey00Source[SE_KEY_128_SIZE] = {
        0xDF, 0x20, 0x6F, 0x59, 0x44, 0x54, 0xEF, 0xDC, 0x70, 0x74, 0x48, 0x3B, 0x0D, 0xED, 0x9F, 0xD3,
    };

    u8 work[SE_KEY_128_SIZE] = {};

    se_aes_key_set(KEYSLOT_TSEC, GET_KEY(TSEC), SE_KEY_128_SIZE);

    se_aes_crypt_ecb(KEYSLOT_TSEC, DECRYPT, work, keyblobKey00Source, SE_KEY_128_SIZE);

    se_aes_crypt_ecb(KEYSLOT_SECUREBOOT, DECRYPT, work, work, SE_KEY_128_SIZE);

    memcpy(work, GET_KEY(keyblobKey00), SE_KEY_128_SIZE);
}
