/* Shared harness for the c2_*_tests executables (src/carma2/tests).
 *
 * Every suite is one executable holding a table of named tests:
 *
 *     static const tC2_test g_tests[] = {
 *         C2_TEST(free_fall),           // runs test_free_fall(), reported as "free_fall"
 *         C2_TEST(head_on),
 *     };
 *
 *     int main(int argc, char** argv) {
 *         ...suite-wide setup (BRender, fixtures)...
 *         return C2_RUN_TESTS("physics", g_tests, argc, argv, NULL);
 *     }
 *
 * and every executable takes the same command line (see C2RunTests):
 *
 *     c2_physics_tests              run every test
 *     c2_physics_tests head bump    run tests whose name contains "head" or "bump"
 *     c2_physics_tests --list       print the test names and exit
 *
 * A test checks its expectations with the Expect* helpers below. A failed expectation prints
 * "FAIL <test>: <what>: <details>" and marks the running test failed; the test keeps going, so one run
 * reports every broken expectation. Tests that need to stop early use the int result
 * (`if (!ExpectTrue(...)) return;`).
 *
 * The harness knows nothing about the game: suite setup (BrV1dbBeginWrapper_Float, stainless classes,
 * worlds, asm redirections) stays in each suite's main. */
#ifndef C2_TEST_HARNESS_H
#define C2_TEST_HARNESS_H

#include <stddef.h>
#include <stdint.h>

/* Name of the test that is running (NULL outside C2RunTests). */
extern const char* g_test;
/* Non-zero once the running test has failed an expectation. Cleared before each test. */
extern int g_failed;
/* Randomised cases a differential test ran; printed next to the result when non-zero. Cleared before
 * each test. */
extern int g_cases;

typedef struct {
    const char* name;
    void (*fn)(void);
} tC2_test;

/* Table entry for test_NAME, reported as "NAME". */
#define C2_TEST(NAME) { #NAME, test_##NAME }

typedef struct {
    /* Called before each selected test with its index in the table, after g_test/g_failed/g_cases
     * are reset: differential suites reseed their generator here so a test's inputs do not depend
     * on which tests ran before it. */
    void (*before_each)(size_t pIndex);
} tC2_test_hooks;

/* Runs the tests of pTests selected by the command line and prints one "ok  "/"FAIL" line per test
 * plus a summary line prefixed with pSuite.
 *
 * Arguments: none = every test; "--list" = print the names and return 0; otherwise each argument is a
 * substring filter and a test runs when its name contains any of them.
 * stdout is made unbuffered first, so a crash inside a test still shows which test was running.
 * pHooks may be NULL.
 *
 * Returns 0 when every selected test passed, 1 otherwise. A filter that matches nothing is reported
 * but is not a failure, so a suite can run its tables in several C2RunTests calls with one filter. */
int C2RunTests(const char* pSuite, const tC2_test* pTests, size_t pCount, int argc, char** argv,
    const tC2_test_hooks* pHooks);

/* Non-zero when the command line asks for --list: suites use it to skip setup output that would
 * otherwise be mixed into the list of names. */
int C2TestListOnly(int argc, char** argv);

#define C2_RUN_TESTS(SUITE, TABLE, ARGC, ARGV, HOOKS) \
    C2RunTests((SUITE), (TABLE), sizeof(TABLE) / sizeof((TABLE)[0]), (ARGC), (ARGV), (HOOKS))

/* Marks the running test failed and prints "FAIL <test>: " followed by the printf-style message. */
void C2TestFail(const char* pFormat, ...)
#if defined(__GNUC__) || defined(__clang__)
    __attribute__((format(printf, 1, 2)))
#endif
    ;

/* Each Expect* returns 1 when the expectation holds and 0 (after reporting it) when it does not. */
int ExpectTrue(const char* pWhat, int pCond);
/* Integer equality; also used for enums, sizes and offsets (all fit in a long long). */
int ExpectInt(const char* pWhat, long long pGot, long long pWant);
/* |pGot - pWant| <= pTolerance. NaN never passes. */
int ExpectNear(const char* pWhat, double pGot, double pWant, double pTolerance);
/* pGot <= pLimit. NaN never passes. */
int ExpectAtMost(const char* pWhat, double pGot, double pLimit);
/* Pointer identity. */
int ExpectPtr(const char* pWhat, const void* pGot, const void* pWant);
/* String equality; a NULL pGot fails. */
int ExpectStr(const char* pWhat, const char* pGot, const char* pWant);

/* A distinctive pointer value for "the full pointer must survive" checks, never dereferenced: on
 * 64-bit targets its high 32 bits are non-zero (so truncation through a 32-bit integer changes it),
 * on 32-bit targets it is just a distinct non-null value. Different pSalt give different pointers. */
void* C2TestHighPointer(unsigned int pSalt);

/* A never-dereferenced pointer whose low bits are pTag: 0x0000123400000000 | pTag on 64-bit targets (so a
 * round trip through 32 bits loses the top half and the comparison fails), 0x10000000 | pTag on 32-bit
 * targets. Use it where a test needs to recognise which tagged value came back. */
void* C2TestTaggedPointer(uintptr_t pTag);

#endif /* C2_TEST_HARNESS_H */
