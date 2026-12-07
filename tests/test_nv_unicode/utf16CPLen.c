#include "nv_test.h"
#include "unicode/nv_utf.h"

void test_utf16CPLenBMP(void) {
    testAssert(utf16CPLen(0x0000) == 1);
    testAssert(utf16CPLen(0xffff) == 1);
}

void test_utf16CPLenSupplementaryPlanes(void) {
    testAssert(utf16CPLen(0x10000) == 2);
    testAssert(utf16CPLen(0x10ffff) == 2);
}

void test_utf16CPLenInvalid(void) {
    testAssert(utf16CPLen(-1) == 0);
    testAssert(utf16CPLen(0x110000) == 0);
    testAssert(utf16CPLen(UcdHighSurrogateFirst) == 0);
    testAssert(utf16CPLen(UcdHighSurrogateLast) == 0);
    testAssert(utf16CPLen(UcdLowSurrogateFirst) == 0);
    testAssert(utf16CPLen(UcdLowSurrogateLast) == 0);
}

testList(
    testMake(test_utf16CPLenBMP),
    testMake(test_utf16CPLenSupplementaryPlanes),
    testMake(test_utf16CPLenInvalid)
)
