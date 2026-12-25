/* ————————————————————————————————————————————————————————————————————————————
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

#include "keyTSEC.h"

#include <string.h>

#include "../util/error.h"
#include "../gfx/colors.h"
#include "keyCommon.h"

#include "TSECKeygen.h"

#include <sec/tsec.h>
#include <sec/se.h>

typedef struct _TSECKeys_t
{
    u8 TSEC[SE_KEY_128_SIZE];
    u8 TSECRoot[SE_KEY_128_SIZE];
    u8 tmp[SE_KEY_128_SIZE];
} TSECKeys_t;

void deriveKey_TSECRoot() {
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

    memcpy(GET_KEY(TSECRoot), TSECKeys.TSECRoot, SE_KEY_128_SIZE);
    memcpy(GET_KEY(TSEC)    , TSECKeys.TSEC    , SE_KEY_128_SIZE);
}