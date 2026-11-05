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

#include "biskey.h"

#include <soc/fuse.h>
#include <soc/hw_init.h>
#include <soc/t210.h>

#include "sec/se.h"

// I don't want to store this anywhere...
#define SECURE_DATA_SOURCE               (u8[]){ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }
#define SECURE_DATA_COUNTERS_CALIBRATION (u8[]){ 0x3C, 0xD5, 0x92, 0xEC, 0x68, 0x31, 0x4A, 0x06, 0xD4, 0x1B, 0x0C, 0xD9, 0xF6, 0x2E, 0xD9, 0xE9 }
#define SECURE_DATA_TWEAK_CALIBRATION    (u8[]){ 0xAC, 0xCA, 0x9A, 0xCA, 0xFF, 0x2E, 0xB9, 0x22, 0xCC, 0x1F, 0x4F, 0xAD, 0xDD, 0x77, 0x21, 0x1E }

static u32 _getCalibrationSecureData(u8* out, bool calibrationBinary) {
    // TODO: thought out keyslot management.
    se_aes_crypt_ctr(6, out, SECURE_DATA_SOURCE, SE_KEY_128_SIZE, SECURE_DATA_COUNTERS_CALIBRATION);

    if (!calibrationBinary) {
        const u8* const tweak = SECURE_DATA_TWEAK_CALIBRATION;

        for (u8 i = 0; i < SE_KEY_128_SIZE; ++i) {
            out[i] ^= tweak[i];
        }
    }
}

#define BOOTROM_REVISION_THRESHOLD 127
static u32 _getFuseBootROMRevision() {
    // Read fuse data, get chip ID, normalize output between 0-1, set bit 12 if it's a mariko, do effectively nothing if not.
    return FUSE(FUSE_SOC_SPEEDO_1_CALIB) | (hw_get_chip_id() == GP_HIDREV_MAJOR_T210B01 ? BIT(12) : 0);
}

static u32 _generateSpecificAESKey() {

}

