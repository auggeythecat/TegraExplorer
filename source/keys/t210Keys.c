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

#include "t210Keys.h"

#include <string.h>

#include <sec/tsec.h>
#include <sec/se.h>

#include "../gfx/colors.h"
#include "../util/error.h"
#include "TSECKeygen.h"

#define KEY_STRUCT t210Keys
#include "keyCommon.h"

t210Keys_t t210Keys = {};

typedef struct _TSECKeys_t
{
    u8 tsec[SE_KEY_128_SIZE];
    u8 tsecRoot[SE_KEY_128_SIZE];
    u8 tmp[SE_KEY_128_SIZE];
} TSECKeys_t;

void t210Derive_tsecroot() {
    tsec_ctxt_t TSECContext = {};
    TSECKeys_t  TSECKeys    = {};

    TSECContext.fw   = (u8*)source_keys_TSECKeygen;
    TSECContext.size = ARRAY_SIZE(source_keys_TSECKeygen);
    TSECContext.type = TSEC_FW_TYPE_NEW;

    u32 retries = 0;
    while (tsec_query(&TSECKeys, &TSECContext) < 0) {
        memset(&TSECKeys, 0x00, 0x20);

        retries++;

        // I don't quite understand why hekate does this yet, but I will add it just to be safe.
        if (retries >= 25) {
            drawError(TE_ERROR_KEY_DERIVATION_ERISTA_KEYGEN_FAILED);
            return;
        }
    }

    memcpy(GET_KEY(tsecroot), TSECKeys.tsecRoot, SE_KEY_128_SIZE);
}

void t210Derive_master00() {
    VALIDATE_KEYS(tsecroot)

    // Master key 00 encrypted with TSEC root key.
    const u8 masterKey00KekSource[SE_KEY_128_SIZE] = {
        0x34, 0x7B, 0x59, 0x9A, 0x1B, 0xFC, 0xB0, 0x25, 0xBF, 0xF0, 0xA6, 0x54, 0x14, 0x66, 0x70, 0x74,
    };

    const u8 masterKey00Source[SE_KEY_128_SIZE] = {
        0xD8, 0xA2, 0x41, 0x0A, 0xC6, 0xC5, 0x90, 0x01, 0xC6, 0x1D, 0x6A, 0x26, 0x7C, 0x51, 0x3F, 0x3C,
    };

    u8 masterKey00Kek[SE_KEY_128_SIZE] = {};

    se_aes_key_set(KEYSLOT_TSEC_ROOT, GET_KEY(tsecroot), SE_KEY_128_SIZE);

    se_aes_crypt_ecb(KEYSLOT_TSEC_ROOT, DECRYPT, masterKey00Kek, masterKey00KekSource, SE_AES_BLOCK_SIZE);

    se_aes_key_set(KEYSLOT_MASTER_KEK, masterKey00Kek, SE_KEY_128_SIZE);

    se_aes_unwrap_key(KEYSLOT_MASTER, KEYSLOT_MASTER_KEK, masterKey00Source);

    u8 masterKey00[SE_KEY_128_SIZE] = {};

    se_aes_key_get(KEYSLOT_MASTER, masterKey00, SE_KEY_128_SIZE);

    memcpy(GET_KEY(master00), masterKey00, ARRAY_SIZE(masterKey00));
}

void t210Derive_device00() {
    /* TODO: */
}

void t210Derive_bis00() {
    /* TODO: */
}

void t210Derive_bis01() {
    /* TODO: */
}

void t210Derive_bis02() {
    /* TODO: */
}

void t210Derive_bis03() {
    /* TODO: */
}

#undef KEY_STRUCT