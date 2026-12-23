/* Shared harness for the c2_*_tests executables: see test_harness.h for the contract. */
#include "test_harness.h"

#include <math.h>
#include <stdarg.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

const char* g_test;
int g_failed;
int g_cases;

void C2TestFail(const char* pFormat, ...) {
    va_list args;

    printf("FAIL %s: ", g_test != NULL ? g_test : "(no test)");
    va_start(args, pFormat);
    vprintf(pFormat, args);
    va_end(args);
    printf("\n");
    g_failed = 1;
}

int ExpectTrue(const char* pWhat, int pCond) {
    if (!pCond) {
        C2TestFail("%s: expected true", pWhat);
        return 0;
    }
    return 1;
}

int ExpectInt(const char* pWhat, long long pGot, long long pWant) {
    if (pGot != pWant) {
        C2TestFail("%s: got %lld, want %lld", pWhat, pGot, pWant);
        return 0;
    }
    return 1;
}

int ExpectNear(const char* pWhat, double pGot, double pWant, double pTolerance) {
    /* Written as !(<=) so that a NaN on either side fails. */
    if (!(fabs(pGot - pWant) <= pTolerance)) {
        C2TestFail("%s: got %.9g, want %.9g (tolerance %g)", pWhat, pGot, pWant, pTolerance);
        return 0;
    }
    return 1;
}

int ExpectAtMost(const char* pWhat, double pGot, double pLimit) {
    if (!(pGot <= pLimit)) {
        C2TestFail("%s: got %.9g, want <= %.9g", pWhat, pGot, pLimit);
        return 0;
    }
    return 1;
}

int ExpectPtr(const char* pWhat, const void* pGot, const void* pWant) {
    if (pGot != pWant) {
        C2TestFail("%s: got %p, want %p", pWhat, pGot, pWant);
        return 0;
    }
    return 1;
}

int ExpectStr(const char* pWhat, const char* pGot, const char* pWant) {
    if (pGot == NULL || strcmp(pGot, pWant) != 0) {
        C2TestFail("%s: got \"%s\", want \"%s\"", pWhat, pGot != NULL ? pGot : "(null)", pWant);
        return 0;
    }
    return 1;
}

void* C2TestHighPointer(unsigned int pSalt) {
#if UINTPTR_MAX > 0xffffffffu
    return (void*)(((uintptr_t)0x80u << 32) | (uintptr_t)(0x1000u + pSalt * 16u));
#else
    return (void*)(uintptr_t)(0x10000000u + pSalt * 16u);
#endif
}

int C2TestListOnly(int argc, char** argv) {
    return argc > 1 && strcmp(argv[1], "--list") == 0;
}

void* C2TestTaggedPointer(uintptr_t pTag) {
#if UINTPTR_MAX > 0xffffffffu
    return (void*)(uintptr_t)(0x0000123400000000ull | pTag);
#else
    return (void*)(uintptr_t)(0x10000000u | pTag);
#endif
}

/* A test is selected when there are no filters or its name contains any filter argument. */
static int IsSelected(const char* pName, int argc, char** argv) {
    int i;

    if (argc <= 1) {
        return 1;
    }
    for (i = 1; i < argc; i++) {
        if (strstr(pName, argv[i]) != NULL) {
            return 1;
        }
    }
    return 0;
}

int C2RunTests(const char* pSuite, const tC2_test* pTests, size_t pCount, int argc, char** argv,
    const tC2_test_hooks* pHooks) {
    size_t i;
    int ran = 0;
    int failed = 0;

    setvbuf(stdout, NULL, _IONBF, 0);
    if (C2TestListOnly(argc, argv)) {
        for (i = 0; i < pCount; i++) {
            printf("%s\n", pTests[i].name);
        }
        return 0;
    }
    for (i = 0; i < pCount; i++) {
        if (!IsSelected(pTests[i].name, argc, argv)) {
            continue;
        }
        g_test = pTests[i].name;
        g_failed = 0;
        g_cases = 0;
        if (pHooks != NULL && pHooks->before_each != NULL) {
            pHooks->before_each(i);
        }
        pTests[i].fn();
        /* Report under the table name: a test may relabel g_test for its sub-steps. */
        if (g_cases != 0) {
            printf("%s %s (%d cases)\n", g_failed ? "FAIL" : "ok  ", pTests[i].name, g_cases);
        } else {
            printf("%s %s\n", g_failed ? "FAIL" : "ok  ", pTests[i].name);
        }
        failed += g_failed != 0;
        ran++;
    }
    g_test = NULL;
    if (ran == 0) {
        printf("%s: no test matches the filter\n", pSuite);
    } else if (failed != 0) {
        printf("%s: %d of %d test(s) FAILED\n", pSuite, failed, ran);
    } else {
        printf("%s: %d test(s), all passed\n", pSuite, ran);
    }
    return failed != 0;
}
