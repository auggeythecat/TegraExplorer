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

#include "keyCommon.h"
#include "../gfx/gfx.h"
#include "keyAES.h"
#include "keyBIS.h"
#include "keyDevice.h"
#include "keyKeyblob.h"
#include "keyMaster.h"
#include "keyTSEC.h"

#include "../util/error.h"
#include "soc/hw_init.h"
#include "soc/t210.h"

teKeys_t teKeys = {};

// TODO: Check keyslot access for stupid modchip firmware!

void deriveRelevantKeys() {
    if (IS_ERISTA())
        deriveKey_TSEC();

    if (IS_ERISTA())
        deriveKey_keyblob00();

    deriveKey_master00();

    if (IS_ERISTA())
        deriveKey_console();

    deriveKey_specializedDevice();
    deriveKey_device();

    deriveKey_bis00();
    deriveKey_bis01();
    deriveKey_bis02();
    deriveKey_bis03();
}

void printKey(const u8* key) {
    for (u32 i = 0; i < SE_KEY_128_SIZE; i++)
        gfxPrintF("%02x", key[i]);

    gfxPutC('\n');
}