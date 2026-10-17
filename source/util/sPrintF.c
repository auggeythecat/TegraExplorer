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

/*
* Copyright (c) 2018 naehrwert
* Copyright (c) 2019-2024 CTCaer
*
* This program is free software; you can redistribute it and/or modify it
* under the terms and conditions of the GNU General Public License,
* version 2, as published by the Free Software Foundation.
*
* This program is distributed in the hope it will be useful, but WITHOUT
* ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
* FITNESS FOR A PARTICULAR PURPOSE.  See the GNU General Public License for
* more details.
*
* You should have received a copy of the GNU General Public License
* along with this program.  If not, see <http://www.gnu.org/licenses/>.
*/

#include "sPrintF.h"

#include <stdarg.h>
#include <string.h>

#include <utils/types.h>

char **soutBuf;

static void _sPutC(const char c) {
	**soutBuf = c;
	*soutBuf += 1;
}

static void _sPutSpace(const int fcnt) {
	if (fcnt <= 0)
		return;

	for (int i = 0; i < fcnt; i++)
		_sPutC(' ');
}

static void _sPutS(const char *s, const char fill, int fcnt) {
	if (fcnt) {
		fcnt = fcnt - strlen(s);

		// Left padding. Check if padding is not space based (dot counts as such).
		if (fill != '.')
			_sPutSpace(fcnt);
	}

	for (; *s; s++)
		_sPutC(*s);

	// Right padding. Check if padding is space based (dot counts as such).
	if (fill == '.')
		_sPutSpace(fcnt);
}

static void _sPutN(u32 v, const int base, const char fill, const int fcnt) {
	static const char digits[] = "0123456789ABCDEF";

	char *p;
	char buf[65]; // Number char size + leftover for padding.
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

	p = buf + 64;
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

	_sPutS(p, 0, 0);
}

/*
 * Padding:
 *  Numbers:
 *    %3d:   Fill: ' ', Count: 3.
 *    % 3d:  Fill: ' ', Count: 3.
 *    %* d:  Fill: ' ', Count: *.
 *    %.3d:  Fill: '.', Count: 3.
 *    %23d:  Fill: '2', Count: 3.
 *    %*.d:  Fill: '.', Count: *.
 *    % 23d: Fill: ' ', Count: 23.
 *    %223d: Fill: '2', Count: 23.
 *
 *  Strings, Fill: ' ':
 *   %3s:    Count: 5,   Left.
 *   %23s:   Count: 5,   Left.
 *   %223s:  Count: 25,  Left.
 *   %*s:    Count: *,   Invalid.
 *   %* s:   Count: *,  Left.
 *   %.3s:   Count: 5,   Right.
 *   %.23s:  Count: 25,  Right.
 *   %.223s: Count: 225, Right.
 *   %*.s:   Count: *,   Right.
 */

// TODO: Return the string size?

void sVPrintF(char *outBuf, const char *fmt, va_list ap) {
	int fill, fcnt;

	soutBuf = &outBuf;

	while (*fmt) {
		if (*fmt == '%') {
			fmt++;
			fill = 0;
			fcnt = 0;

			// Check for padding. Number or space based.
			if ((*fmt >= '0' && *fmt <= '9') || *fmt == ' ' || *fmt == '.' || *fmt == '*') {
				fcnt = *fmt; // Padding size or padding type.
				fmt++;

				if (*fmt >= '0' && *fmt <= '9') {
					// Padding size exists. Previous char was type.
					fill = fcnt;
					fcnt = *fmt - '0';
					fmt++;
parsePaddingDec:
					// Parse padding size extra digits.
					if (*fmt >= '0' && *fmt <= '9') {
						fcnt = fcnt * 10 + *fmt - '0';
						fmt++;
						goto parsePaddingDec;
					}
				} else if (fcnt == '*') {
				    fcnt = va_arg(ap, u32);
				    fill = *fmt++;
				} else {
					// No padding type, use space. (Max padding size is 9).
					fill = ' ';
					fcnt -= '0';
				}
			}

			switch (*fmt) {
			case 'c':
				char c = va_arg(ap, u32);
				if (c != '\0')
					_sPutC(c);
				break;

			case 'd':
				_sPutN(va_arg(ap, u32), 10, fill, fcnt);
				break;

			case 's':
				_sPutS(va_arg(ap, char *), fill, fcnt);
				break;

			case 'p':
			case 'P':
			case 'x':
			case 'X':
				_sPutN(va_arg(ap, u32), 16, fill, fcnt);
				break;

			case '%':
				_sPutC('%');
				break;

			case '\0':
				goto out;

			default:
				_sPutC('%');
				_sPutC(*fmt);
				break;
			}
		} else
			_sPutC(*fmt);
		fmt++;
	}

out:
	**soutBuf = '\0';
}


void sPrintF(char *outBuf, const char *fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    sVPrintF(outBuf, fmt, ap);
    va_end(ap);
}