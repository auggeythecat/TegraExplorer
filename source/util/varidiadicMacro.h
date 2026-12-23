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

// TODO: better file name.

#ifndef _VARIDIADICMACRO_H
#define _VARIDIADICMACRO_H

// Inspired by Atmosphere, and a blog post I will put here later.

#define _TE_ARG_N(...) TE_ARG_NUM_SEQUENCE(__VA_ARGS__)
#define TE_ARG_N(...) _TE_ARG_N(__VA_ARGS__, TE_REVERSED_NUM_SEQUENCE())

#define TE_ARG_NUM_SEQUENCE(                           \
      _1,  _2,  _3,  _4,  _5,  _6,  _7,  _8,  _9, _10, \
     _11, _12, _13, _14, _15, _16, _17, _18, _19, _20, \
     _21, _22, _23, _24, _25, _26, _27, _28, _29, _30, \
     _31, _32, _33, _34, _35, _36, _37, _38, _39, _40, \
     _41, _42, _43, _44, _45, _46, _47, _48, _49, _50, \
     _51, _52, _53, _54, _55, _56, _57, _58, _59, _60, \
     _61, _62, _63, _64, _65, _66, _67, _68, _69, _70, \
     _71, _72, _73, _74, _75, _76, _77, _78, _79, _80, \
     _81, _82, _83, _84, _85, _86, _87, _88, _89, _90, \
     _91, _92, _93, _94, _95, _96, _97, _98, _99,      \
     N, ...) N

#define TE_REVERSED_NUM_SEQUENCE()           \
     99, 98, 97, 96, 95, 94, 93, 92, 91, 90, \
     89, 88, 87, 86, 85, 84, 83, 82, 81, 80, \
     79, 78, 77, 76, 75, 74, 73, 72, 71, 70, \
     69, 68, 67, 66, 65, 64, 63, 62, 61, 60, \
     59, 58, 57, 56, 55, 54, 53, 52, 51, 50, \
     49, 48, 47, 46, 45, 44, 43, 42, 41, 40, \
     39, 38, 37, 36, 35, 34, 33, 32, 31, 30, \
     29, 28, 27, 26, 25, 24, 23, 22, 21, 20, \
     19, 18, 17, 16, 15, 14, 13, 12, 11, 10, \
      9,  8,  7,  6,  5,  4,  3,  2,  1,  0

#define _TE_CONSTRUCT_NTH_MACRO(name, n) name##_##n
#define TE_CONSTRUCT_NTH_MACRO(name, n) _TE_CONSTRUCT_NTH_MACRO(name, n)

#define TE_VA_MACRO_N(name, ...) TE_CONSTRUCT_NTH_MACRO(name, TE_ARG_N(__VA_ARGS__)) (__VA_ARGS__)

#endif //_VARIDIADICMACRO_H
