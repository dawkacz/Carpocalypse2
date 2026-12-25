#ifndef C2_WINDOWS_H
#define C2_WINDOWS_H

/* What the game and BRender call of Windows outside of win32/: memory, the registry, ini files and DLLs. The original
 * code calls it directly, so its C does too.
 *
 * On Windows this is Windows' own header. Elsewhere it has just the names that they use, with the sizes that they have on
 * Windows, and src/port/winapi/winapi.c has the functions. When the original code needs another call, add it to both. */
#ifdef _WIN32
#include <windows.h>
#else

#include <stddef.h>
#include <stdint.h>

#define WINAPI

typedef int BOOL;
typedef uint8_t BYTE;
typedef uint16_t WORD;
typedef uint32_t DWORD;
typedef int32_t LONG;
typedef unsigned int UINT;
typedef void* HANDLE;
typedef HANDLE HKEY;
typedef HANDLE HMODULE;
typedef int (WINAPI* FARPROC)(void);

/* Memory (drmem.c, mainloop.c). Only the first two fields are here, the ones that the game reads. */
typedef struct SYSTEM_INFO {
    DWORD dwOemId;
    DWORD dwPageSize;
} SYSTEM_INFO;

void WINAPI GetSystemInfo(SYSTEM_INFO* pInfo);
HANDLE WINAPI GetProcessHeap(void);
void* WINAPI HeapAlloc(HANDLE pHeap, DWORD pFlags, size_t pSize);
BOOL WINAPI HeapFree(HANDLE pHeap, DWORD pFlags, void* pMemory);

/* The registry (loading1.c, hostcfg.c) */
#define HKEY_LOCAL_MACHINE ((HKEY)(uintptr_t)0x80000002u)
#define KEY_READ 0x20019u
#define KEY_ALL_ACCESS 0xf003fu
#define REG_SZ 1u
#define ERROR_SUCCESS 0
#define ERROR_FILE_NOT_FOUND 2
#define FORMAT_MESSAGE_FROM_SYSTEM 0x1000u

typedef BYTE* LPBYTE;

LONG WINAPI RegOpenKeyExA(HKEY pKey, const char* pPath, DWORD pOptions, DWORD pAccess, HKEY* pResult);
LONG WINAPI RegQueryValueExA(HKEY pKey, const char* pName, DWORD* pReserved, DWORD* pType, BYTE* pData, DWORD* pSize);
LONG WINAPI RegCloseKey(HKEY pKey);
DWORD WINAPI FormatMessageA(DWORD pFlags, const void* pSource, DWORD pMessage, DWORD pLanguage, char* pBuffer, DWORD pSize, void* pArguments);

/* Ini files (hostcfg.c) */
DWORD WINAPI GetPrivateProfileSectionA(const char* pSection, char* pBuffer, DWORD pSize, const char* pFile);
DWORD WINAPI GetPrivateProfileStringA(const char* pSection, const char* pKey, const char* pDefault, char* pBuffer, DWORD pSize, const char* pFile);

/* DLLs (himage.c, audio.c) */
HMODULE WINAPI LoadLibraryA(const char* pName);
BOOL WINAPI FreeLibrary(HMODULE pModule);
FARPROC WINAPI GetProcAddress(HMODULE pModule, const char* pName);
HMODULE WINAPI GetModuleHandleA(const char* pName);
DWORD WINAPI GetModuleFileNameA(HMODULE pModule, char* pBuffer, DWORD pSize);
UINT WINAPI GetSystemDirectoryA(char* pBuffer, UINT pSize);

#endif

#endif
