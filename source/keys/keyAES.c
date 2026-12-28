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

#include "keyAES.h"

#include <string.h>

#include <sec/se.h>

#include "../gfx/colors.h"
#include "../util/error.h"
#include "../util/utils.h"
#include "keyCommon.h"

void generateSpecificAESKey(u8* outKey, const u8* keySource) {
    const u8 specificAESKeySource[SE_KEY_128_SIZE] = {
        0xE2, 0xD6, 0xB8, 0x7A, 0x11, 0x9C, 0xB8, 0x80, 0xE8, 0x22, 0x88, 0x8A, 0x46, 0xFB, 0xA1, 0x95
    };

    if (fuseReadBootROMRevision() < 0xF7) {
        DRAW_ERROR(TE_ERROR_KEY_DERIVATION_BOOTROM_TOO_OLD);
        return;
    }

    VALIDATE_KEYS(device)

    se_aes_key_set(KEYSLOT_AES, GET_KEY(device), SE_KEY_128_SIZE);

    se_aes_unwrap_key(KEYSLOT_AES, KEYSLOT_AES, specificAESKeySource);

    se_aes_crypt_ecb(KEYSLOT_AES, DECRYPT, outKey, keySource, SE_KEY_256_SIZE);
}

void generateAESKEK(u8* outKEK, const u8* KEKSource) {
    /* NOTE: the source is supposed to be generated with XORing the KEK source with a seal key.
     * This is not needed in this case, (bis keys), since the relevant seal key is all zeros.
     * This should be dependent on a parameter.
     */

    const u8 AESKekSource[SE_KEY_128_SIZE] = {
        0x4D, 0x87, 0x09, 0x86, 0xC4, 0x5D, 0x20, 0x72, 0x2F, 0xBA, 0x10, 0x53, 0xDA, 0x92, 0xE8, 0xA9,
    };

    /* NOTE: This is supposed to be either the relevant device key, or the relevant master key
     * depending on a parameter. For this case, (bis keys), it's the relevant device key.
     */

    se_aes_key_set(KEYSLOT_WORK, GET_KEY(device) , SE_KEY_128_SIZE);
    se_aes_unwrap_key(KEYSLOT_WORK, KEYSLOT_WORK, AESKekSource);
    se_aes_crypt_ecb(KEYSLOT_WORK, DECRYPT, outKEK, KEKSource, SE_KEY_128_SIZE);
}

void generateAESKey(u8* outKey, const u8* accessKey, const u8* keySource) {
    const u8 AESKeySource[SE_KEY_128_SIZE] = {
        0x89, 0x61, 0x5E, 0xE0, 0x5C, 0x31, 0xB6, 0x80, 0x5F, 0xE5, 0x8F, 0x3D, 0xA2, 0x4F, 0x7A, 0xA8,
    };

    se_aes_key_set(KEYSLOT_WORK, accessKey, SE_KEY_128_SIZE);
    se_aes_unwrap_key(KEYSLOT_WORK, KEYSLOT_WORK, AESKeySource);
    se_aes_crypt_ecb(KEYSLOT_WORK, DECRYPT, outKey, keySource, SE_KEY_128_SIZE);
}

