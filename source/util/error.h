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

#ifndef _ERROR_H
#define _ERROR_H

#include <utils/types.h>

#include "utils.h"
#include "../gfx/colors.h"

typedef struct _teError_t {
#if TE_ERROR_LEVEL == 0
    u32 code;
#endif
#if TE_ERROR_LEVEL > 0
    union {
        struct {
            u32 module:8;
            u32 code:24;
        };
        u32 error;
    };

    u32 accentColor;
    const char* moduleName;
#endif
#if TE_ERROR_LEVEL > 2
    const char* description;
#endif
#if TE_ERROR_LEVEL > 3
    // TODO: Add ams fatal-like context.
#endif
} teError_t;

#if TE_ERROR_LEVEL == 0
# define ERROR_INDICATOR_CODE() (u32)(-1)
# define ERROR_INDICATOR() (teError_t) { .code = ERROR_INDICATOR_CODE(), }

# define GET_ERROR_RAW(error) ERROR_INDICATOR()
# define     GET_ERROR(error) ERROR_INDICATOR()

# define  RETURN_ERROR(error) return ERROR_INDICATOR()
# define    DRAW_ERROR(error) drawError(ERROR_INDICATOR())
#else
# define GET_ERROR_RAW(error) errors[error]
# define     GET_ERROR(error) GET_ERROR_RAW(TE_TOKEN_PASTE_2(TE_ERROR_, error))

# define  RETURN_ERROR(error) return GET_ERROR(error)

# if TE_ERROR_LEVEL > 1
#  define    DRAW_ERROR(error) drawError(GET_ERROR(error), __LINE__, __PRETTY_FUNCTION__)
# endif
#endif


#define E_IS_SUCCESS(error) { (error == TE_SUCCESS) || (error.code == 0) }
#define E_IS_FAILURE(error) { (error != TE_SUCCESS) || (error.code != 0) }

#define          E_SUCCESS() { RETURN_ERROR(TE_SUCCESS); }

#define         E_SHOW_UNLESS(expr       ) { if ( const error e = (expr); E_IS_FAILURE(error) ) {   DRAW_ERROR(error); } }
#define       E_RETURN_UNLESS(expr       ) { if ( const error e = (expr); E_IS_FAILURE(error) ) { RETURN_ERROR(error); } }

#define E_RETURN_ERROR_UNLESS(expr, error) { if (                 (expr) )                      { RETURN_ERROR(error); } }
#define   E_SHOW_ERROR_UNLESS(expr, error) { if (                 (expr) )                      {   DRAW_ERROR(error); } }

#define         E_SHOW_UNLESS_THEN_GOTO(expr,        label) { if ( const error e = (expr); E_IS_FAILURE(error) ) { DRAW_ERROR(error); goto label; } }
#define   E_SHOW_ERROR_UNLESS_THEN_GOTO(expr, error, label) { if (                 (expr)                      ) { DRAW_ERROR(error); goto label; } }

#define         E_SHOW_UNLESS_ABORT(expr       ) {         E_SHOW_UNLESS(expr       ); powerOff(); }
#define       E_RETURN_UNLESS_ABORT(expr       ) {       E_RETURN_UNLESS(expr       ); powerOff(); }

#define E_RETURN_ERROR_UNLESS_ABORT(expr, error) { E_RETURN_ERROR_UNLESS(expr, error); powerOff(); }
#define   E_SHOW_ERROR_UNLESS_ABORT(expr, error) {   E_SHOW_ERROR_UNLESS(expr, error); powerOff(); }

#define TE_SUCCESS TE_MAKE_ERROR(0, 1, COLOR_GREEN)

#define TE_ERROR_FATFS_MODULE 0

#define TE_ERROR_FATFS_SD_MODULE      0 + TE_ERROR_FATFS_MODULE
#define TE_ERROR_FATFS_SD_MODULE_NAME SD
#define TE_ERROR_FOREACH_SD(CREATOR)                                                                                                                                       \
    CREATOR(DISK_ERROR          , TE_ERROR_FATFS_SD_MODULE      ,  1, COLOR_RED          , "An unrecoverable hard error occurred%n        in the disk access functions." ) \
    CREATOR(INT_ERROR           , TE_ERROR_FATFS_SD_MODULE      ,  2, COLOR_RED          , "An assertion failed in an internal process,%n        (stack overflow?)."     ) \
    CREATOR(NOT_READY           , TE_ERROR_FATFS_SD_MODULE      ,  3, COLOR_RED          , "The disk reported it wasn't ready%n        during initialization."           ) \
    CREATOR(NO_FILE             , TE_ERROR_FATFS_SD_MODULE      ,  4, COLOR_YELLOW_ORANGE, "The file could not be found at that path."                                   ) \
    CREATOR(NO_PATH             , TE_ERROR_FATFS_SD_MODULE      ,  5, COLOR_YELLOW_ORANGE, "Could not follow the path,%n        (invalid subdirectory?)."                ) \
    CREATOR(INVALID_NAME        , TE_ERROR_FATFS_SD_MODULE      ,  6, COLOR_YELLOW_ORANGE, "The string is not a valid path name."                                        ) \
    CREATOR(DENIED              , TE_ERROR_FATFS_SD_MODULE      ,  7, COLOR_RED          , "The access was intentionally denied,%n        (is something readonly?)."     ) \
    CREATOR(EXIST               , TE_ERROR_FATFS_SD_MODULE      ,  8, COLOR_YELLOW_ORANGE, "The requested file/directory name%n        already exists."                  ) \
    CREATOR(INVALID_OBJECT      , TE_ERROR_FATFS_SD_MODULE      ,  9, COLOR_RED          , "The file or directory object is invalid,%n        (is it null?)."            ) \
    CREATOR(WRITE_PROTECTED     , TE_ERROR_FATFS_SD_MODULE      , 10, COLOR_RED          , "The device is physically write-protected."                                   ) \
    CREATOR(INVALID_DRIVE       , TE_ERROR_FATFS_SD_MODULE      , 11, COLOR_YELLOW_ORANGE, "The requested drive is nonexistent,%n        or the given path is null."     ) \
    CREATOR(NOT_ENABLED         , TE_ERROR_FATFS_SD_MODULE      , 12, COLOR_YELLOW_ORANGE, "Work area not enabled,%n        (did you call f_mount?)."                    ) \
    CREATOR(NO_FILESYSTEM       , TE_ERROR_FATFS_SD_MODULE      , 13, COLOR_VIOLET       , "A FAT filesystem could not be found."                                        ) \
    CREATOR(MKFS_ABORT          , TE_ERROR_FATFS_SD_MODULE      , 14, COLOR_RED          , "Filesystem creation aborted,%n        (is the drive big enough?)"            ) \
    CREATOR(TIMEOUT             , TE_ERROR_FATFS_SD_MODULE      , 15, COLOR_RED          , "The function was stopped due to a thread-safe%n        control."             ) \
    CREATOR(LOCKED              , TE_ERROR_FATFS_SD_MODULE      , 16, COLOR_RED          , "The operation to the object was rejected."                                   ) \
    CREATOR(NOT_ENOUGH_CORE     , TE_ERROR_FATFS_SD_MODULE      , 17, COLOR_RED          , "Not enough memory to carry out the action."                                  ) \
    CREATOR(TOO_MANY_OPEN_FILES , TE_ERROR_FATFS_SD_MODULE      , 18, COLOR_RED          , "The maximum number of files are open.%n        No more can be opened."       ) \
    CREATOR(INVALID_PARAMETER   , TE_ERROR_FATFS_SD_MODULE      , 19, COLOR_RED          , "The function was called with invalid or%n        inconsistent parameters."   ) \

#define TE_ERROR_FATFS_EMUMMC_MODULE      1 + TE_ERROR_FATFS_MODULE
#define TE_ERROR_FATFS_EMUMMC_MODULE_NAME EMUMMC
#define TE_ERROR_FOREACH_EMUMMC(CREATOR)                                                                                                                                   \
    CREATOR(DISK_ERROR          , TE_ERROR_FATFS_EMUMMC_MODULE  ,  1, COLOR_RED          , "An unrecoverable hard error occurred%n        in the disk access functions." ) \
    CREATOR(INT_ERROR           , TE_ERROR_FATFS_EMUMMC_MODULE  ,  2, COLOR_RED          , "An assertion failed in an internal process,%n        (stack overflow?)."     ) \
    CREATOR(NOT_READY           , TE_ERROR_FATFS_EMUMMC_MODULE  ,  3, COLOR_RED          , "The disk reported it wasn't ready%n        during initialization."           ) \
    CREATOR(NO_FILE             , TE_ERROR_FATFS_EMUMMC_MODULE  ,  4, COLOR_YELLOW_ORANGE, "The file could not be found at that path."                                   ) \
    CREATOR(NO_PATH             , TE_ERROR_FATFS_EMUMMC_MODULE  ,  5, COLOR_YELLOW_ORANGE, "Could not follow the path,%n        (invalid subdirectory?)."                ) \
    CREATOR(INVALID_NAME        , TE_ERROR_FATFS_EMUMMC_MODULE  ,  6, COLOR_YELLOW_ORANGE, "The string is not a valid path name."                                        ) \
    CREATOR(DENIED              , TE_ERROR_FATFS_EMUMMC_MODULE  ,  7, COLOR_RED          , "The access was intentionally denied,%n        (is something readonly?)."     ) \
    CREATOR(EXIST               , TE_ERROR_FATFS_EMUMMC_MODULE  ,  8, COLOR_YELLOW_ORANGE, "The requested file/directory name%n        already exists."                  ) \
    CREATOR(INVALID_OBJECT      , TE_ERROR_FATFS_EMUMMC_MODULE  ,  9, COLOR_RED          , "The file or directory object is invalid,%n        (is it null?)."            ) \
    CREATOR(WRITE_PROTECTED     , TE_ERROR_FATFS_EMUMMC_MODULE  , 10, COLOR_RED          , "The device is physically write-protected."                                   ) \
    CREATOR(INVALID_DRIVE       , TE_ERROR_FATFS_EMUMMC_MODULE  , 11, COLOR_YELLOW_ORANGE, "The requested drive is nonexistent,%n        or the given path is null."     ) \
    CREATOR(NOT_ENABLED         , TE_ERROR_FATFS_EMUMMC_MODULE  , 12, COLOR_YELLOW_ORANGE, "Work area not enabled,%n        (did you call f_mount?)."                    ) \
    CREATOR(NO_FILESYSTEM       , TE_ERROR_FATFS_EMUMMC_MODULE  , 13, COLOR_VIOLET       , "A FAT filesystem could not be found."                                        ) \
    CREATOR(MKFS_ABORT          , TE_ERROR_FATFS_EMUMMC_MODULE  , 14, COLOR_RED          , "Filesystem creation aborted,%n        (is the drive big enough?)"            ) \
    CREATOR(TIMEOUT             , TE_ERROR_FATFS_EMUMMC_MODULE  , 15, COLOR_RED          , "The function was stopped due to a thread-safe%n        control."             ) \
    CREATOR(LOCKED              , TE_ERROR_FATFS_EMUMMC_MODULE  , 16, COLOR_RED          , "The operation to the object was rejected."                                   ) \
    CREATOR(NOT_ENOUGH_CORE     , TE_ERROR_FATFS_EMUMMC_MODULE  , 17, COLOR_RED          , "Not enough memory to carry out the action."                                  ) \
    CREATOR(TOO_MANY_OPEN_FILES , TE_ERROR_FATFS_EMUMMC_MODULE  , 18, COLOR_RED          , "The maximum number of files are open.%n        No more can be opened."       ) \
    CREATOR(INVALID_PARAMETER   , TE_ERROR_FATFS_EMUMMC_MODULE  , 19, COLOR_RED          , "The function was called with invalid or%n        inconsistent parameters."   ) \

#define TE_ERROR_FATFS_EMMC_MODULE      2 + TE_ERROR_FATFS_MODULE
#define TE_ERROR_FATFS_EMMC_MODULE_NAME EMMC
#define TE_ERROR_FOREACH_EMMC(CREATOR)                                                                                                                                     \
    CREATOR(DISK_ERROR          , TE_ERROR_FATFS_EMMC_MODULE    ,  1, COLOR_RED          , "An unrecoverable hard error occurred%n        in the disk access functions." ) \
    CREATOR(INT_ERROR           , TE_ERROR_FATFS_EMMC_MODULE    ,  2, COLOR_RED          , "An assertion failed in an internal process,%n        (stack overflow?)."     ) \
    CREATOR(NOT_READY           , TE_ERROR_FATFS_EMMC_MODULE    ,  3, COLOR_RED          , "The disk reported it wasn't ready%n        during initialization."           ) \
    CREATOR(NO_FILE             , TE_ERROR_FATFS_EMMC_MODULE    ,  4, COLOR_YELLOW_ORANGE, "The file could not be found at that path."                                   ) \
    CREATOR(NO_PATH             , TE_ERROR_FATFS_EMMC_MODULE    ,  5, COLOR_YELLOW_ORANGE, "Could not follow the path,%n        (invalid subdirectory?)."                ) \
    CREATOR(INVALID_NAME        , TE_ERROR_FATFS_EMMC_MODULE    ,  6, COLOR_YELLOW_ORANGE, "The string is not a valid path name."                                        ) \
    CREATOR(DENIED              , TE_ERROR_FATFS_EMMC_MODULE    ,  7, COLOR_RED          , "The access was intentionally denied,%n        (is something readonly?)."     ) \
    CREATOR(EXIST               , TE_ERROR_FATFS_EMMC_MODULE    ,  8, COLOR_YELLOW_ORANGE, "The requested file/directory name%n        already exists."                  ) \
    CREATOR(INVALID_OBJECT      , TE_ERROR_FATFS_EMMC_MODULE    ,  9, COLOR_RED          , "The file or directory object is invalid,%n        (is it null?)."            ) \
    CREATOR(WRITE_PROTECTED     , TE_ERROR_FATFS_EMMC_MODULE    , 10, COLOR_RED          , "The device is physically write-protected."                                   ) \
    CREATOR(INVALID_DRIVE       , TE_ERROR_FATFS_EMMC_MODULE    , 11, COLOR_YELLOW_ORANGE, "The requested drive is nonexistent,%n        or the given path is null."     ) \
    CREATOR(NOT_ENABLED         , TE_ERROR_FATFS_EMMC_MODULE    , 12, COLOR_YELLOW_ORANGE, "Work area not enabled,%n        (did you call f_mount?)."                    ) \
    CREATOR(NO_FILESYSTEM       , TE_ERROR_FATFS_EMMC_MODULE    , 13, COLOR_VIOLET       , "A FAT filesystem could not be found."                                        ) \
    CREATOR(MKFS_ABORT          , TE_ERROR_FATFS_EMMC_MODULE    , 14, COLOR_RED          , "Filesystem creation aborted,%n        (is the drive big enough?)"            ) \
    CREATOR(TIMEOUT             , TE_ERROR_FATFS_EMMC_MODULE    , 15, COLOR_RED          , "The function was stopped due to a thread-safe%n        control."             ) \
    CREATOR(LOCKED              , TE_ERROR_FATFS_EMMC_MODULE    , 16, COLOR_RED          , "The operation to the object was rejected."                                   ) \
    CREATOR(NOT_ENOUGH_CORE     , TE_ERROR_FATFS_EMMC_MODULE    , 17, COLOR_RED          , "Not enough memory to carry out the action."                                  ) \
    CREATOR(TOO_MANY_OPEN_FILES , TE_ERROR_FATFS_EMMC_MODULE    , 18, COLOR_RED          , "The maximum number of files are open.%n        No more can be opened."       ) \
    CREATOR(INVALID_PARAMETER   , TE_ERROR_FATFS_EMMC_MODULE    , 19, COLOR_RED          , "The function was called with invalid or%n        inconsistent parameters."   ) \

#define TE_ERROR_FATFS_RAMDISK_MODULE      3 + TE_ERROR_FATFS_MODULE
#define TE_ERROR_FATFS_RAMDISK_MODULE_NAME RAMDISK
#define TE_ERROR_FOREACH_RAMDISK(CREATOR)                                                                                                                                  \
    CREATOR(DISK_ERROR          , TE_ERROR_FATFS_RAMDISK_MODULE ,  1, COLOR_RED          , "An unrecoverable hard error occurred%n        in the disk access functions." ) \
    CREATOR(INT_ERROR           , TE_ERROR_FATFS_RAMDISK_MODULE ,  2, COLOR_RED          , "An assertion failed in an internal process,%n        (stack overflow?)."     ) \
    CREATOR(NOT_READY           , TE_ERROR_FATFS_RAMDISK_MODULE ,  3, COLOR_RED          , "The disk reported it wasn't ready%n        during initialization."           ) \
    CREATOR(NO_FILE             , TE_ERROR_FATFS_RAMDISK_MODULE ,  4, COLOR_YELLOW_ORANGE, "The file could not be found at that path."                                   ) \
    CREATOR(NO_PATH             , TE_ERROR_FATFS_RAMDISK_MODULE ,  5, COLOR_YELLOW_ORANGE, "Could not follow the path,%n        (invalid subdirectory?)."                ) \
    CREATOR(INVALID_NAME        , TE_ERROR_FATFS_RAMDISK_MODULE ,  6, COLOR_YELLOW_ORANGE, "The string is not a valid path name."                                        ) \
    CREATOR(DENIED              , TE_ERROR_FATFS_RAMDISK_MODULE ,  7, COLOR_RED          , "The access was intentionally denied,%n        (is something readonly?)."     ) \
    CREATOR(EXIST               , TE_ERROR_FATFS_RAMDISK_MODULE ,  8, COLOR_YELLOW_ORANGE, "The requested file/directory name%n        already exists."                  ) \
    CREATOR(INVALID_OBJECT      , TE_ERROR_FATFS_RAMDISK_MODULE ,  9, COLOR_RED          , "The file or directory object is invalid,%n        (is it null?)."            ) \
    CREATOR(WRITE_PROTECTED     , TE_ERROR_FATFS_RAMDISK_MODULE , 10, COLOR_RED          , "The device is physically write-protected."                                   ) \
    CREATOR(INVALID_DRIVE       , TE_ERROR_FATFS_RAMDISK_MODULE , 11, COLOR_YELLOW_ORANGE, "The requested drive is nonexistent,%n        or the given path is null."     ) \
    CREATOR(NOT_ENABLED         , TE_ERROR_FATFS_RAMDISK_MODULE , 12, COLOR_YELLOW_ORANGE, "Work area not enabled,%n        (did you call f_mount?)."                    ) \
    CREATOR(NO_FILESYSTEM       , TE_ERROR_FATFS_RAMDISK_MODULE , 13, COLOR_VIOLET       , "A FAT filesystem could not be found."                                        ) \
    CREATOR(MKFS_ABORT          , TE_ERROR_FATFS_RAMDISK_MODULE , 14, COLOR_RED          , "Filesystem creation aborted,%n        (is the drive big enough?)"            ) \
    CREATOR(TIMEOUT             , TE_ERROR_FATFS_RAMDISK_MODULE , 15, COLOR_RED          , "The function was stopped due to a%n        thread-safe control."             ) \
    CREATOR(LOCKED              , TE_ERROR_FATFS_RAMDISK_MODULE , 16, COLOR_RED          , "The operation to the object was rejected."                                   ) \
    CREATOR(NOT_ENOUGH_CORE     , TE_ERROR_FATFS_RAMDISK_MODULE , 17, COLOR_RED          , "Not enough memory to carry out the action."                                  ) \
    CREATOR(TOO_MANY_OPEN_FILES , TE_ERROR_FATFS_RAMDISK_MODULE , 18, COLOR_RED          , "The maximum number of files are open.%n        No more can be opened."       ) \
    CREATOR(INVALID_PARAMETER   , TE_ERROR_FATFS_RAMDISK_MODULE , 19, COLOR_RED          , "The function was called with invalid or%n        inconsistent parameters."   ) \

#define TE_ERROR_CRYPTOGRAPHY_MODULE      4
#define TE_ERROR_CRYPTOGRAPHY_MODULE_NAME CRYPTOGRAPHY
#define TE_ERROR_FOREACH_CRYPTOGRAPHY(CREATOR)                                                                                                                             \
    CREATOR(FAILED_PRECONDITION , TE_ERROR_CRYPTOGRAPHY_MODULE  ,  1, COLOR_RED          , "Failed to validate key-related preconditions."                               ) \
    CREATOR(ERISTA_KEYGEN_FAILED, TE_ERROR_CRYPTOGRAPHY_MODULE  ,  2, COLOR_RED          , "TSEC key generation binary failed."                                          ) \
    CREATOR(BOOTROM_TOO_OLD     , TE_ERROR_CRYPTOGRAPHY_MODULE  ,  3, COLOR_RED          , "The consoles BootROM pre-production"                                         ) \
    CREATOR(CONSOLE_TOO_NEW     , TE_ERROR_CRYPTOGRAPHY_MODULE  ,  4, COLOR_RED          , "The console was made after when was expected."                               ) \
    CREATOR(LOCKED_KEYSLOTS     , TE_ERROR_CRYPTOGRAPHY_MODULE  ,  5, COLOR_RED          , "Keyslots locked; bad modchip firmware."                                      ) \

#define TE_ERROR_LUA_MODULE      5
#define TE_ERROR_LUA_MODULE_NAME LUA
#define TE_ERROR_FOREACH_LUA(CREATOR) \
/* TODO: */

#define TE_ERROR_GENERAL_MODULE      6
#define TE_ERROR_GENERAL_MODULE_NAME GENERAL
#define TE_ERROR_FOREACH_GENERAL(CREATOR)                                                                                                                                  \
    CREATOR(SD_MOUNT_FAILED     , TE_ERROR_GENERAL_MODULE       ,  1, COLOR_YELLOW_ORANGE, "Initial mounting of the sd card failed,%n        (is it in the console?)"    ) \
    CREATOR(SD_READER_NOT_IN    , TE_ERROR_GENERAL_MODULE       ,  2, COLOR_YELLOW_ORANGE, "The sd reader isn't inserted properly."                                      ) \
    CREATOR(PAYLOAD_NOT_FOUND   , TE_ERROR_GENERAL_MODULE       ,  3, COLOR_YELLOW_ORANGE, "The requested payload file is not found."                                    ) \
    CREATOR(PAYLOAD_TOO_LARGE   , TE_ERROR_GENERAL_MODULE       ,  4, COLOR_YELLOW_ORANGE, "The payload file attempted to be launched%n        is too large."            ) \
    CREATOR(VIC_TIMEOUT         , TE_ERROR_GENERAL_MODULE       ,  5, COLOR_YELLOW_ORANGE, "Time timeout was reached in VIC wait idle.%n        Can't be displayed?"     ) \

#define TE_ERROR_TEGRAEXPLORER_MODULE      7
#define TE_ERROR_TEGRAEXPLORER_MODULE_NAME TEGRAEXPLORER
#define TE_ERROR_FOREACH_TEGRAEXPLORER(CREATOR)                                                                                                                            \
    CREATOR(BOTTOM_MENU_REACHED , TE_ERROR_TEGRAEXPLORER_MODULE ,  1, COLOR_YELLOW_ORANGE, "Attempted to render the -1th menu."                                          ) \
    CREATOR(POP_BOTTOM_MENU     , TE_ERROR_TEGRAEXPLORER_MODULE ,  2, COLOR_YELLOW       , "The main menu tried to get to be popped."                                    ) \
    CREATOR(OUT_OF_MENUS        , TE_ERROR_TEGRAEXPLORER_MODULE ,  3, COLOR_YELLOW_ORANGE, "There are too many menus loaded."                                            ) \

#define TE_EXCEPTION_MODULE      255
#define TE_EXCEPTION_MODULE_NAME EXCEPTION
#define TE_ERROR_FOREACH_EXCEPTION(CREATOR)                                                                                                                                \
    CREATOR(RESET               , TE_EXCEPTION_MODULE           ,  1, COLOR_WHITE        , "Exits and restarts execution from the start."                                ) \
    CREATOR(UNDEFINED           , TE_EXCEPTION_MODULE           ,  2, COLOR_WHITE        , "CPU executed unknown/undecodable instruction."                               ) \
    CREATOR(SOFTWARE_INTERRUPT  , TE_EXCEPTION_MODULE           ,  3, COLOR_WHITE        , "Software interrupt instruction reached."                                     ) \
    CREATOR(DATA_ABORT          , TE_EXCEPTION_MODULE           ,  4, COLOR_WHITE        , "The requested memory access%n        could not be fulfilled."                ) \
    CREATOR(PREFETCH_ABORT      , TE_EXCEPTION_MODULE           ,  5, COLOR_WHITE        , "Failed to fetch the next instruction."                                       ) \
    CREATOR(WATCHDOG            , TE_EXCEPTION_MODULE           ,  6, COLOR_WHITE        , "Watchdog fired. Timeout?"                                                    ) \
    CREATOR(UNKNOWN             , TE_EXCEPTION_MODULE           ,  7, COLOR_WHITE        , "Exception magic was found,%n        the type was not specified."             ) \

enum errorIndices {
#if TE_ERROR_LEVEL > 0
# define CREATE_INDICES(name, module, ...) TE_TOKEN_PASTE_2(TE_ERROR_, TE_TOKEN_PASTE_2(module##_NAME, _##name)),
#else
# define CREATE_INDICES(...)
#endif
               TE_ERROR_FOREACH_SD(CREATE_INDICES)
           TE_ERROR_FOREACH_EMUMMC(CREATE_INDICES)
             TE_ERROR_FOREACH_EMMC(CREATE_INDICES)
          TE_ERROR_FOREACH_RAMDISK(CREATE_INDICES)
     TE_ERROR_FOREACH_CRYPTOGRAPHY(CREATE_INDICES)
              TE_ERROR_FOREACH_LUA(CREATE_INDICES)
          TE_ERROR_FOREACH_GENERAL(CREATE_INDICES)
    TE_ERROR_FOREACH_TEGRAEXPLORER(CREATE_INDICES)
        TE_ERROR_FOREACH_EXCEPTION(CREATE_INDICES)

    TE_ERROR_COUNT
};

static const teError_t errors[TE_ERROR_COUNT] = {
#if TE_ERROR_LEVEL == 0
# define TE_MAKE_ERROR(...) \

#elif TE_ERROR_LEVEL == 1
# define TE_MAKE_ERROR(title, errorModule, errorCode, color, ...)                     \
[TE_TOKEN_PASTE_2(TE_ERROR_, TE_TOKEN_PASTE_2(errorModule##_NAME, _##title))] = {     \
    .module       = (errorModule),                                                    \
    .code         = (errorCode),                                                      \
    .accentColor  = (color),                                                          \
    .moduleName   = (TE_MACRO_VALUE(errorModule##_NAME)),                             \
},
#elif TE_ERROR_LEVEL == 2
# define TE_MAKE_ERROR(title, errorModule, errorCode, color, ...)                     \
[TE_TOKEN_PASTE_2(TE_ERROR_, TE_TOKEN_PASTE_2(errorModule##_NAME, _##title))] = {     \
    .module       = (errorModule),                                                    \
    .code         = (errorCode),                                                      \
    .accentColor  = (color),                                                          \
    .moduleName   = (TE_MACRO_VALUE(errorModule##_NAME)),                             \
},
#elif TE_ERROR_LEVEL == 3
# define TE_MAKE_ERROR(title, errorModule, errorCode, color, errorDescription, ...)   \
[TE_TOKEN_PASTE_2(TE_ERROR_, TE_TOKEN_PASTE_2(errorModule##_NAME, _##title))] = {     \
    .module       = (errorModule),                                                    \
    .code         = (errorCode),                                                      \
    .accentColor  = (color),                                                          \
    .moduleName   = (TE_MACRO_VALUE(errorModule##_NAME)),                             \
    .description  = (errorDescription),                                               \
},
#elif TE_ERROR_LEVEL == 4
    // TODO: Add registers and relevant debug information
#endif

               TE_ERROR_FOREACH_SD(TE_MAKE_ERROR)
           TE_ERROR_FOREACH_EMUMMC(TE_MAKE_ERROR)
             TE_ERROR_FOREACH_EMMC(TE_MAKE_ERROR)
          TE_ERROR_FOREACH_RAMDISK(TE_MAKE_ERROR)
     TE_ERROR_FOREACH_CRYPTOGRAPHY(TE_MAKE_ERROR)
              TE_ERROR_FOREACH_LUA(TE_MAKE_ERROR)
          TE_ERROR_FOREACH_GENERAL(TE_MAKE_ERROR)
    TE_ERROR_FOREACH_TEGRAEXPLORER(TE_MAKE_ERROR)
        TE_ERROR_FOREACH_EXCEPTION(TE_MAKE_ERROR)

#undef TE_MAKE_ERROR
};

#if TE_ERROR_LEVEL > 1
void drawError(teError_t error, u32 line, const char* functionName);
#else
void drawError(teError_t error);
#endif
// TODO: Add more context (ie, pc, stack, etc.)

#endif //_ERROR_H
