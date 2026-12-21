#include "nv_test.h"
#include "unicode/nv_utf.h"

void test_ucdIsCPValidU0000(void) {
    testAssert(ucdIsCPValid(0x0000));
}

void test_ucdIsCPValidU10FFFF(void) {
    testAssert(ucdIsCPValid(0x10FFFF));
}

void test_ucdIsCPValidTooBig(void) {
    testAssert(!ucdIsCPValid(0x110000));
}

void test_ucdIsCPValidNegative(void) {
    testAssert(!ucdIsCPValid(-1));
}

void test_ucdIsCPValidFirstHighSurrogate(void) {
    testAssert(!ucdIsCPValid(UcdHighSurrogateFirst));
}

void test_ucdIsCPValidLastHighSurrogate(void) {
    testAssert(!ucdIsCPValid(UcdHighSurrogateLast));
}

void test_ucdIsCPValidFirstLowSurrogate(void) {
    testAssert(!ucdIsCPValid(UcdLowSurrogateFirst));
}

void test_ucdIsCPValidLastLowSurrogate(void) {
    testAssert(!ucdIsCPValid(UcdLowSurrogateLast));
}

testList(
    testMake(test_ucdIsCPValidU0000),
    testMake(test_ucdIsCPValidU10FFFF),
    testMake(test_ucdIsCPValidTooBig),
    testMake(test_ucdIsCPValidNegative),
    testMake(test_ucdIsCPValidFirstHighSurrogate),
    testMake(test_ucdIsCPValidLastHighSurrogate),
    testMake(test_ucdIsCPValidFirstLowSurrogate),
    testMake(test_ucdIsCPValidLastLowSurrogate)
)
