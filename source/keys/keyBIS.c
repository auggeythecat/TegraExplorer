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

#include "keyBIS.h"

#include <sec/se.h>
#include <sec/tsec.h>

#include "../gfx/colors.h"
#include "../util/error.h"
#include "../util/utils.h"

#include "TSECKeygen.h"
#include "keyAES.h"
#include "keyCommon.h"

static const u8 bisKEKSource[SE_KEY_128_SIZE] = {
    0x34, 0xC1, 0xA0, 0xC4, 0x82, 0x58, 0xF8, 0xB4, 0xFA, 0x9E, 0x5E, 0x6A, 0xDA, 0xFC, 0x7E, 0x4F,
};

void deriveKey_bis00() {
    const u8 bisKey00CryptSource[SE_KEY_128_SIZE] = {
        0xF8, 0x3F, 0x38, 0x6E, 0x2C, 0xD2, 0xCA, 0x32, 0xA8, 0x9A, 0xB9, 0xAA, 0x29, 0xBF, 0xC7, 0x48
    };

    const u8 bisKey00TweakSource[SE_KEY_128_SIZE] = {
        0x7D, 0x92, 0xB0, 0x3A, 0xA8, 0xBF, 0xDE, 0xE1, 0xA7, 0x4C, 0x3B, 0x6E, 0x35, 0xCB, 0x71, 0x06
    };

    generateSpecificAESKey(GET_KEY(bisCrypt00), bisKey00CryptSource);
    generateSpecificAESKey(GET_KEY(bisTweak00), bisKey00TweakSource);
}

void deriveKey_bis01() {
    const u8 bisKey01CryptSource[SE_KEY_128_SIZE] = {
        0x41, 0x00, 0x30, 0x49, 0xDD, 0xCC, 0xC0, 0x65, 0x64, 0x7A, 0x7E, 0xB4, 0x1E, 0xED, 0x9C, 0x5F
    };

    const u8 bisKey01TweakSource[SE_KEY_128_SIZE] = {
        0x44, 0x42, 0x4E, 0xDA, 0xB4, 0x9D, 0xFC, 0xD9, 0x87, 0x77, 0x24, 0x9A, 0xDC, 0x9F, 0x7C, 0xA4
    };

    u8 bisKEK[SE_KEY_128_SIZE];

    generateAESKEK(bisKEK, bisKEKSource);

    generateAESKey(GET_KEY(bisCrypt01), bisKEK, bisKey01CryptSource);
    generateAESKey(GET_KEY(bisTweak01), bisKEK, bisKey01TweakSource);
}

void deriveKey_bis02() {
    const u8 bisKey02CryptSource[SE_KEY_128_SIZE] = {
        0x52, 0xC2, 0xE9, 0xEB, 0x09, 0xE3, 0xEE, 0x29, 0x32, 0xA1, 0x0C, 0x1F, 0xB6, 0xA0, 0x92, 0x6C
    };

    const u8 bisKey02TweakSource[SE_KEY_128_SIZE] = {
        0x4D, 0x12, 0xE1, 0x4B, 0x2A, 0x47, 0x4C, 0x1C, 0x09, 0xCB, 0x03, 0x59, 0xF0, 0x15, 0xF4, 0xE4
    };

    u8 bisKEK[SE_KEY_128_SIZE];

    generateAESKEK(bisKEK, bisKEKSource);

    generateAESKey(GET_KEY(bisCrypt02), bisKEK, bisKey02CryptSource);
    generateAESKey(GET_KEY(bisTweak02), bisKEK, bisKey02TweakSource);
}

void deriveKey_bis03() {
    const u8 bisKey03CryptSource[SE_KEY_128_SIZE] = {
        0x52, 0xC2, 0xE9, 0xEB, 0x09, 0xE3, 0xEE, 0x29, 0x32, 0xA1, 0x0C, 0x1F, 0xB6, 0xA0, 0x92, 0x6C
    };

    const u8 bisKey03TweakSource[SE_KEY_128_SIZE] = {
        0x4D, 0x12, 0xE1, 0x4B, 0x2A, 0x47, 0x4C, 0x1C, 0x09, 0xCB, 0x03, 0x59, 0xF0, 0x15, 0xF4, 0xE4
    };

    u8 bisKEK[SE_KEY_128_SIZE];

    generateAESKEK(bisKEK, bisKEKSource);

    generateAESKey(GET_KEY(bisCrypt03), bisKEK, bisKey03CryptSource);
    generateAESKey(GET_KEY(bisTweak03), bisKEK, bisKey03TweakSource);
}
