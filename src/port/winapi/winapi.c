/* The few functions of Windows that the original code calls itself, for systems that are not Windows. c2_windows.h declares
 * them. Memory comes from the C library. There is no registry, no ini file and no DLL, and each function says so in the way
 * that Windows does when it does not find something, so the original code goes on as it does there. */
#include "c2_windows.h"

#ifndef _WIN32

#include <stdlib.h>
#include <unistd.h>

/* The size of a page of memory. dwOemId has it too: TouchMemoryPages (0x0044c860) and FUN_00492840 (0x00492840) read it from
 * there, and with the 0 that Windows has in it they would never end. */
void WINAPI GetSystemInfo(SYSTEM_INFO* pInfo) {
    long size = sysconf(_SC_PAGESIZE);

    pInfo->dwPageSize = size > 0 ? (DWORD)size : 4096;
    pInfo->dwOemId = pInfo->dwPageSize;
}

HANDLE WINAPI GetProcessHeap(void) {
    return NULL;
}

/* pSize bytes that nobody has cleared, or NULL. There is one heap, and no flag is used. */
void* WINAPI HeapAlloc(HANDLE pHeap, DWORD pFlags, size_t pSize) {
    (void)pHeap;
    (void)pFlags;
    return malloc(pSize);
}

BOOL WINAPI HeapFree(HANDLE pHeap, DWORD pFlags, void* pMemory) {
    (void)pHeap;
    (void)pFlags;
    free(pMemory);
    return 1;
}

LONG WINAPI RegOpenKeyExA(HKEY pKey, const char* pPath, DWORD pOptions, DWORD pAccess, HKEY* pResult) {
    (void)pKey;
    (void)pPath;
    (void)pOptions;
    (void)pAccess;
    *pResult = NULL;
    return ERROR_FILE_NOT_FOUND;
}

LONG WINAPI RegQueryValueExA(HKEY pKey, const char* pName, DWORD* pReserved, DWORD* pType, BYTE* pData, DWORD* pSize) {
    (void)pKey;
    (void)pName;
    (void)pReserved;
    (void)pType;
    (void)pData;
    (void)pSize;
    return ERROR_FILE_NOT_FOUND;
}

LONG WINAPI RegCloseKey(HKEY pKey) {
    (void)pKey;
    return ERROR_SUCCESS;
}

/* The text for an error number: an empty one. */
DWORD WINAPI FormatMessageA(DWORD pFlags, const void* pSource, DWORD pMessage, DWORD pLanguage, char* pBuffer, DWORD pSize, void* pArguments) {
    (void)pFlags;
    (void)pSource;
    (void)pMessage;
    (void)pLanguage;
    (void)pArguments;
    if (pSize != 0) {
        pBuffer[0] = '\0';
    }
    return 0;
}

/* The entries of a section, each ending in '\0', with one more '\0' at the end: none. Returns the length without that one. */
DWORD WINAPI GetPrivateProfileSectionA(const char* pSection, char* pBuffer, DWORD pSize, const char* pFile) {
    (void)pSection;
    (void)pFile;
    if (pSize != 0) {
        pBuffer[0] = '\0';
    }
    return 0;
}

/* Copies the default, because the file has no such key. Returns the length of the copy without its '\0'. */
DWORD WINAPI GetPrivateProfileStringA(const char* pSection, const char* pKey, const char* pDefault, char* pBuffer, DWORD pSize, const char* pFile) {
    DWORD length = 0;

    (void)pSection;
    (void)pKey;
    (void)pFile;
    if (pSize == 0) {
        return 0;
    }
    while (pDefault != NULL && pDefault[length] != '\0' && length + 1 < pSize) {
        pBuffer[length] = pDefault[length];
        length++;
    }
    pBuffer[length] = '\0';
    return length;
}

HMODULE WINAPI LoadLibraryA(const char* pName) {
    (void)pName;
    return NULL;
}

BOOL WINAPI FreeLibrary(HMODULE pModule) {
    (void)pModule;
    return 0;
}

FARPROC WINAPI GetProcAddress(HMODULE pModule, const char* pName) {
    (void)pModule;
    (void)pName;
    return NULL;
}

HMODULE WINAPI GetModuleHandleA(const char* pName) {
    (void)pName;
    return NULL;
}

DWORD WINAPI GetModuleFileNameA(HMODULE pModule, char* pBuffer, DWORD pSize) {
    (void)pModule;
    if (pSize != 0) {
        pBuffer[0] = '\0';
    }
    return 0;
}

UINT WINAPI GetSystemDirectoryA(char* pBuffer, UINT pSize) {
    if (pSize != 0) {
        pBuffer[0] = '\0';
    }
    return 0;
}

#endif
