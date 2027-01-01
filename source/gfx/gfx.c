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

#include "gfx.h"

#include "../util/fixedpoint.h"
#include "../util/math.h"
#include "../util/utils.h"

#include <utils/util.h>
#include <memory_map.h>

#include <string.h>
#include <stdarg.h>


#if USE_BITMAP_FONT
# if defined(BITMAP_FONT_FIGO1)
#  include "fonts/fontFigo1.h"
# elif defined(BITMAP_FONT_IBMVGAMODIFIED)
#  include "fonts/fontIBMVGAModified.h"
# elif defined(BITMAP_FONT_A1)
#  include "fonts/fontA1.h"
# endif
#endif

#if SDF_FONT
// So, currently characters, especially when at a very large size, will
// render with very rounded corners. I can think of two good solutions
// for this, (and a couple that aren't good):
// 1. I've heard Multi-channel sdfs can help to solve this, but that is
// a lot more computation then needed, especially if I'm not using EDTs.
// As far as I can tell, these are mostly for an 'expanded feature set'
// over single channel sdfs. I also can't tell exactly, but the sharp
// corner benefits that I'm looking for might not work in this case. It
// seems like MSDFs are made for gpu/shader environments, so even more
// computation then I want. It's likely just not a good solution.
//
// 2. scale up the bitmap font, then make the sdf out of the scaled up
// version. Looking into it, it is trivial to scale up an 8x8 bitmap
// font, so there's the hard part gone. The theory is as follows:
// by scaling up the font to 16x16 or maybe even 32x32(?) it would have
// much sharper and detailed corners that the sdf would have a better
// time, 'grabbing on to', (sorry if this doesn't make any sense).
//
// 3. I could force the bitmap font (or even maybe even the generation?)
// to 'respect' corners more. I could try to make more pronounced corners
// in the font itself, but I doubt this would work. Maybe I cam detect
// corners in the generation and attempt to add special cases/behavior
// to force them to display what I want them to.

void gfxRenderSDF() {
	for (int i = 0; i < NUM_CHARS; i++) {
		for (int y = 0; y < SDF_SIZE; y++) {
			const int vy = ((y - SDF_PADDING) * BITMAP_FONT_SIZE / INNER_SIZE);

			for (int x = 0; x < SDF_SIZE; x++) {
				const int vx = ((x - SDF_PADDING) * BITMAP_FONT_SIZE / INNER_SIZE);

				bool inside = false;

				if (vx >= 0 && vx < BITMAP_FONT_SIZE && vy >= 0 && vy < BITMAP_FONT_SIZE)
					inside = (_font[i][vy] >> vx) & 1;

				u32 minDistance = 1000000;

				for (int sy = 0; sy < SDF_SIZE; sy++) {
					const int svy = ((sy - SDF_PADDING) * BITMAP_FONT_SIZE / INNER_SIZE);

					for (int sx = 0; sx < SDF_SIZE; sx++) {
						const int svx = ((sx - SDF_PADDING) * BITMAP_FONT_SIZE / INNER_SIZE);

						bool sinside = false;

						if (svx >= 0 && svx < BITMAP_FONT_SIZE && svy >= 0 && svy < BITMAP_FONT_SIZE)
							sinside = (_font[i][svy] >> svx) & 1;

						if (sinside != inside) {
							const s32 dx     = x - sx;
							const s32 dy     = y - sy;
							const u64 distSq = dx*dx + dy*dy;
							if (distSq < minDistance) minDistance = distSq;
						}
					}
				}
				const u64 dist   = 1 + sqrt64(minDistance * 256);
				const u32 index  = SDF_SIZE*SDF_SIZE*i + SDF_SIZE*y + x;
				const int offset = (int)dist - 8;
				((u8*)SDF_BUFFER)[index] = inside ? CLAMPMAX(128 + offset, 255) : CLAMPMIN(128 - offset, 0);
			}
		}
	}
}

static sdfAtlas_t atlases[MAX_ATLASES];
static u32 atlasCount   = 0;
static u8* atlasPointer = (u8*) SDF_BUFFER + SZ_32K;

static u8* _gfxGetAtlas(const u32 size) {
	for (u32 i = 0; i < atlasCount; i++) {
		if (atlases[i].size == size) return atlases[i].data;
	}

	if (atlasCount < MAX_ATLASES) {
		const u32 atlasSize = NUM_CHARS * (size*size);

		u8* startPtr  = (u8*)atlasPointer;
		atlasPointer += (atlasSize + 3) & ~3;

		atlases[atlasCount++] = (sdfAtlas_t) { .size = size, .data = startPtr };
		return startPtr;
	}
	return NULL;
}

// TODO: Fix corner rounding.
void gfxBakeAtlas(const u32 fontSize) {
	u8 *atlasBuf = _gfxGetAtlas(fontSize);
	if (!atlasBuf) return;

	// Fine-tuned number
	const sfp16_t scaleFactor = SFP16FROMINT(1) + (SFP16FROMINT(1) / 100);

	for (int i = 0; i < NUM_CHARS; i++) {
		const u8* charSDFBase = &((u8*)SDF_BUFFER)[i * (SDF_SIZE * SDF_SIZE)];

		for (u32 py = 0; py < fontSize; py++) {
			const sfp16_t normY       = sfp16Div(SFP16FROMINT(py), SFP16FROMINT(fontSize - 1));
			const sfp16_t scaledNormY = SFP16HALF + sfp16Mul(normY - SFP16HALF, sfp16Div(SFP16FROMINT(1), scaleFactor));
			const sfp16_t yPos        = sfp16Mul(scaledNormY, SFP16FROMINT(SDF_SIZE - 1));

			for (u32 px = 0; px < fontSize; px++) {
				const sfp16_t normX       = sfp16Div(SFP16FROMINT(px), SFP16FROMINT(fontSize - 1));
				const sfp16_t scaledNormX = SFP16HALF + sfp16Mul(normX - SFP16HALF, sfp16Div(SFP16FROMINT(1), scaleFactor));
				const sfp16_t xPos        = sfp16Mul(scaledNormX, SFP16FROMINT(SDF_SIZE - 1));

				const int ix = SFP16GETINT(xPos);
				const int iy = SFP16GETINT(yPos);
				const int fx = SFP16GETDEC(xPos);
				const int fy = SFP16GETDEC(yPos);

				int cix = ix + 1;
				int ciy = iy + 1;
				if (ciy >= SDF_SIZE) ciy = SDF_SIZE - 1;
				if (cix >= SDF_SIZE) cix = SDF_SIZE - 1;

				const int s00 = charSDFBase[ iy * SDF_SIZE +  ix];
				const int s10 = charSDFBase[ iy * SDF_SIZE + cix];
				const int s01 = charSDFBase[ciy * SDF_SIZE +  ix];
				const int s11 = charSDFBase[ciy * SDF_SIZE + cix];

				const int top = s00 + (((s10 - s00) * fx) >> 16);
				const int bot = s01 + (((s11 - s01) * fx) >> 16);
				const int sam = top + (((bot - top) * fy) >> 16);

				const u32 index = i * (fontSize * fontSize) + (py * fontSize) + px;

				const int alpha = CLAMP((sam - 128) * 255, 0, 255);

				atlasBuf[index] = (u8)alpha;
			}
		}
	}
}
#endif

gfxCtxt_t gfxCtxt;
gfxCon_t gfxCon;

extern gfxCtxt_t gfx_ctxt TE_ALIAS("gfxCtxt");
extern gfxCon_t  gfx_con  TE_ALIAS("gfxCon");

static bool gfxConInitDone = false;

void gfxInitCtxt(u32 *fb, const u32 width, const u32 height, const u32 stride) {
	gfxCtxt.fb     = fb;
	gfxCtxt.width  = width;
	gfxCtxt.height = height;
	gfxCtxt.stride = stride;
}

// gfx_con is required by bdk, so I'm just going to copy-paste it.
void gfxConInit() {
	gfxCon.gfxCtxt   = &gfxCtxt;
	gfxCon.fntsz     = 16;
	gfxCon.x         = 0;
	gfxCon.y         = 0;
	gfxCon.savedx    = 0;
	gfxCon.savedy    = 0;
	gfxCon.fgcol     = COLOR_BLUE;
	gfxCon.fillbg    = FILLBG;
	gfxCon.bgcol     = COLOR_BG;
	gfxCon.mute      = 0;

	gfxConInitDone   = true;

#if SDF_FONT
	gfxRenderSDF();
	gfxBakeAtlas(gfxCon.fntsz);
#endif
}

void gfxConSetCol(const u32 fgcol, const int fillbg, const u32 bgcol) {
    gfxCon.fgcol  = fgcol;
    gfxCon.fillbg = fillbg;
    gfxCon.bgcol  = bgcol;
}

void gfxConSetFontSize(const u32 fontSize) {
    gfxCon.fntsz = fontSize;
#if SDF_FONT
    gfxBakeAtlas(fontSize);
#endif
}

void gfxConGetPos(u32 *x, u32 *y) {
    *y = gfxCon.y;
    *x = gfxCon.x;
}

void gfxConSetPos(const u32 x, const u32 y) {
    gfxCon.y = y;
    gfxCon.x = x;
}

#if SDF_FONT
void TE_TARGET_ARM gfxPutC(const char c) {
    if unlikely(c <= 31 || c >= 130) {
        if (c == '\n') {
            gfxCon.x = 0;
            gfxCon.y += gfxCon.fntsz;
            if (gfxCon.y > gfxCtxt.height - gfxCon.fntsz)
                gfxCon.y = 0;
        }
        return;
    }
    const u32 sz = gfxCon.fntsz;

    u8 * restrict data = &_gfxGetAtlas(sz)[(c - 32) * (sz * sz)];
    u32* restrict fb   = gfxCtxt.fb + gfxCon.x + (gfxCon.y * gfxCtxt.stride);

    const u32 mask  = 0x00FF00FF;

    const u32 fg    = gfxCon.fgcol;
    const u32 fg_rb =  fg       & mask;
    const u32 fg_ag = (fg >> 8) & mask;

    const u32 bg    = gfxCon.bgcol;
    const u32 bg_rb =  bg       & mask;
    const u32 bg_ag = (bg >> 8) & mask;

    for (u32 y = 0; y < sz; y++) {
        for (u32 x = 0; x < sz; x++) {
            const u8 alpha = *data++;

                 if (alpha == 0)   { *fb++ = bg; }
            else if (alpha == 255) { *fb++ = fg; }
            else {
                const u32 rb = ((bg_rb + (((fg_rb - bg_rb) * alpha) >> 8)) & mask)     ;
                const u32 ag = ((bg_ag + (((fg_ag - bg_ag) * alpha) >> 8)) & mask) << 8;

                *fb++ = rb | ag;
            }
        }
        fb += gfxCtxt.stride - sz;
    }
    gfxCon.x += sz;
}
#endif

// TODO: gfxPutC for no sdf.

void gfxPutS(const char *s) {
    if (!s || !gfxConInitDone || gfxCon.mute)
        return;

    for (; *s; s++)
        gfxPutC(*s);
}

void gfxPutSSmall(const char *s) {
    if (!s || !gfxConInitDone || gfxCon.mute)
        return;

    gfxConSetFontSize(8);

    for (; *s; s++)
        gfxPutC(*s);
}

void gfxCPutS(const u32 color, const char *s) {
    gfxCon.fgcol = color;
    gfxPutS(s);
    gfxPutC('\n');
    gfxCon.fgcol = COLOR_DEFAULT;
}

void gfxPutSLimit(const char *s, u32 charLimit) {
    if (!s || !gfxConInitDone || gfxCon.mute)
        return;

    for (u32 i = 0; *s && i < charLimit; s++, i++)
        gfxPutC(*s);
}

static void _gfxPutN(u32 v, const int base, const char fill, const int fcnt) {
    static const char digits[] = "0123456789ABCDEF";

    char buf[65];
    int c = fcnt;
    bool negative = false;

    if (base != 10 && base != 16)
        return;

    // Account for negative numbers.
    if (base == 10 && v & 0x80000000) {
        negative = true;
        v = (int)v * -1;
        c--;
    }

    char *p = buf + 64;
    *p = 0;
    do {
        c--;
        *--p = digits[v % base];
        v /= base;
    } while (v);

    if (negative)
        *--p = '-';

    if (fill != 0) {
        while (c > 0 && p > buf) {
            *--p = fill;
            c--;
        }
    }

    gfxPutS(p);
}

void gfxVPrintF(const char *fmt, va_list ap) {
    if (!gfxConInitDone || gfxCon.mute)
        return;

    while (*fmt) {
        if (*fmt == '%') {
            fmt++;
            int fill = 0;
            int fcnt = 0;
            if ((*fmt >= '0' && *fmt <= '9') || *fmt == ' ') {
                fcnt = *fmt;
                fmt++;
                if (*fmt >= '0' && *fmt <= '9') {
                    fill = fcnt;
                    fcnt = *fmt - '0';
                    fmt++;
                } else {
                    fill = ' ';
                    fcnt -= '0';
                }
            } switch(*fmt) {
            case 'c':
                gfxPutC(va_arg(ap, u32));
                break;
            case 's':
                gfxPutS(va_arg(ap, char *));
                break;
            case 'S':
                gfxPrintF(va_arg(ap, char *));
                break;
            case 'd':
                _gfxPutN(va_arg(ap, u32), 10, fill, fcnt);
                break;
            case 'n':
                gfxPutC('\n');
                gfxCon.x = gfxCon.savedx;
                break;
            case 'N':
                gfxCon.savedx = va_arg(ap, u32);
                gfxCon.x = gfxCon.savedx;
                break;
            case 'p':
            case 'P':
            case 'x':
            case 'X':
                _gfxPutN(va_arg(ap, u32), 16, fill, fcnt);
                break;
            case 'k':
                gfxCon.fgcol = va_arg(ap, u32);
                break;
            case 'K':
                gfxCon.bgcol = va_arg(ap, u32);
                gfxCon.fillbg = 1;
                break;
            case '%':
                gfxPutC('%');
                break;
            case '\0':
                return;
            default:
                gfxPutC('%');
                gfxPutC(*fmt);
                break;
            }
        } else
            gfxPutC(*fmt);
        fmt++;
    }
}

void gfxPrintF(const char *fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    gfxVPrintF(fmt, ap);
    va_end(ap);
}

TE_ALIAS("gfxPrintF") void gfx_printf(const char *fmt, ...);

void gfxSetPixel(const u32 x, const u32 y, const u32 color) {
    gfxCtxt.fb[x + y * gfxCtxt.stride] = color;
}

void gfxLine(int x0, int y0, const int x1, const int y1, const u32 color) {
    const int dx = ABS(x1 - x0), sx = x0 < x1 ? 1 : -1;
    const int dy = ABS(y1 - y0), sy = y0 < y1 ? 1 : -1;
          int er = (dx > dy ? dx : -dy) / 2;

    while (1) {
        gfxSetPixel(x0, y0, color);
        if (x0 == x1 && y0 == y1)
            break;

        const int e2 = er;

        if (e2 >-dx) {
            er -= dy;
            x0 += sx;
        }

        if (e2 < dy) {
            er += dx;
            y0 += sy;
        }
    }
}

void gfxBoxGrey(const u32 x0, const u32 y0, const u32 x1, const u32 y1, const u8 shade) {
    for (u32 y = y0; y <= y1; y++)
        memset(gfxCtxt.fb + (y * gfxCtxt.stride), shade, (x1 - x0) * 4);
}

void gfxBoxARGB(const u32 x0, const u32 y0, const u32 x1, const u32 y1, const u32 color) {
    for (u32 x = x0; x < x1 + 1; x++)
        for (u32 y = y0; y < y1 + 1; y++)
            gfxSetPixel(x, y, color);
}

void gfxClearGrey(const u8 color) {
    memset(gfxCtxt.fb, color, gfxCtxt.width * gfxCtxt.height * 4);
}

void gfxClearPartialGrey(const u8 color, const u32 pos_y, const u32 height) {
    memset(gfxCtxt.fb + pos_y * gfxCtxt.stride, color, height * 4 * gfxCtxt.stride);
}

void gfxClearColor(const u32 color) {
    for (u32 i = 0; i < gfxCtxt.width * gfxCtxt.height; i++)
        gfxCtxt.fb[i] = color;
}