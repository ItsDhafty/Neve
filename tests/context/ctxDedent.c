#include "nv_context.h"
#include "nv_test.h"
#include "nv_escapes.h"
#include "nv_context.c"

bool eqStrViewCStr(StrView sv, const char *cStr) {
    return strncmp((char *)sv.buf, cStr, sv.len) == 0;
}

void test_dedentOneLine(void) {
    Ctx ctx;
    ctxInit(&ctx, true);
    ctxAppend(&ctx, sLen("\t\t  test"));
    ctxCurAdd(&ctx, 4);

    ctxDedent(&ctx);
    StrView str = ctxGetContent(&ctx);

    testAssert(eqStrViewCStr(str, "                test"));
    testAssert(ctx.cursors.items[0].idx == 16);
    testAssert(ctx.cursors.items[0].anchor == 16);

    ctx.indentWidth = 2;
    ctxDedent(&ctx);
    str = ctxGetContent(&ctx);
    testAssert(eqStrViewCStr(str, "              test"));
    testAssert(ctx.cursors.items[0].idx == 14);
    testAssert(ctx.cursors.items[0].anchor == 14);

    ctx.mergeSpaces = true;
    ctxDedent(&ctx);
    str = ctxGetContent(&ctx);
    testAssert(eqStrViewCStr(str, "\t    test"));
    testAssert(ctx.cursors.items[0].idx == 5);
    testAssert(ctx.cursors.items[0].anchor == 12);

    ctx.tabStop = 4;
    ctxDedent(&ctx);
    str = ctxGetContent(&ctx);
    testAssert(eqStrViewCStr(str, "\t  test"));
    testAssert(ctx.cursors.items[0].idx == 3);
    testAssert(ctx.cursors.items[0].anchor == 6);

    ctx.indentWidth = 10;
    ctxDedent(&ctx);
    str = ctxGetContent(&ctx);
    testAssert(eqStrViewCStr(str, "test"));
    testAssert(ctx.cursors.items[0].idx == 0);
    testAssert(ctx.cursors.items[0].anchor == 0);

    ctxDedent(&ctx);
    str = ctxGetContent(&ctx);
    testAssert(eqStrViewCStr(str, "test"));
    testAssert(ctx.cursors.items[0].idx == 0);
    testAssert(ctx.cursors.items[0].anchor == 0);

    ctxDestroy(&ctx);
}

void test_dedentFirstLine(void) {
    Ctx ctx;
    ctxInit(&ctx, true);
    ctxAppend(&ctx, sLen("\t\t  test\nline2"));
    ctxCurAdd(&ctx, 4);

    ctxDedent(&ctx);
    StrView str = ctxGetContent(&ctx);

    testAssert(eqStrViewCStr(str, "                test\nline2"));
    testAssert(ctx.cursors.items[0].idx == 16);
    testAssert(ctx.cursors.items[0].anchor == 16);

    ctx.indentWidth = 2;
    ctxDedent(&ctx);
    str = ctxGetContent(&ctx);
    testAssert(eqStrViewCStr(str, "              test\nline2"));
    testAssert(ctx.cursors.items[0].idx == 14);
    testAssert(ctx.cursors.items[0].anchor == 14);

    ctx.mergeSpaces = true;
    ctxDedent(&ctx);
    str = ctxGetContent(&ctx);
    testAssert(eqStrViewCStr(str, "\t    test\nline2"));
    testAssert(ctx.cursors.items[0].idx == 5);
    testAssert(ctx.cursors.items[0].anchor == 12);

    ctx.tabStop = 4;
    ctxDedent(&ctx);
    str = ctxGetContent(&ctx);
    testAssert(eqStrViewCStr(str, "\t  test\nline2"));
    testAssert(ctx.cursors.items[0].idx == 3);
    testAssert(ctx.cursors.items[0].anchor == 6);

    ctx.indentWidth = 10;
    ctxDedent(&ctx);
    str = ctxGetContent(&ctx);
    testAssert(eqStrViewCStr(str, "test\nline2"));
    testAssert(ctx.cursors.items[0].idx == 0);
    testAssert(ctx.cursors.items[0].anchor == 0);

    ctxDedent(&ctx);
    str = ctxGetContent(&ctx);
    testAssert(eqStrViewCStr(str, "test\nline2"));
    testAssert(ctx.cursors.items[0].idx == 0);
    testAssert(ctx.cursors.items[0].anchor == 0);

    ctxDestroy(&ctx);
}

void test_dedentMiddleLine(void) {
    Ctx ctx;
    ctxInit(&ctx, true);
    ctxAppend(&ctx, sLen("test\n\t\t  line2\nline3"));
    ctxCurAdd(&ctx, 9);

    ctxDedent(&ctx);
    StrView str = ctxGetContent(&ctx);

    testAssert(eqStrViewCStr(str, "test\n                line2\nline3"));
    testAssert(ctx.cursors.items[0].idx == 21);
    testAssert(ctx.cursors.items[0].anchor == 16);

    ctx.indentWidth = 2;
    ctxDedent(&ctx);
    str = ctxGetContent(&ctx);
    testAssert(eqStrViewCStr(str, "test\n              line2\nline3"));
    testAssert(ctx.cursors.items[0].idx == 19);
    testAssert(ctx.cursors.items[0].anchor == 14);

    ctx.mergeSpaces = true;
    ctxDedent(&ctx);
    str = ctxGetContent(&ctx);
    testAssert(eqStrViewCStr(str, "test\n\t    line2\nline3"));
    testAssert(ctx.cursors.items[0].idx == 10);
    testAssert(ctx.cursors.items[0].anchor == 12);

    ctx.tabStop = 4;
    ctxDedent(&ctx);
    str = ctxGetContent(&ctx);
    testAssert(eqStrViewCStr(str, "test\n\t  line2\nline3"));
    testAssert(ctx.cursors.items[0].idx == 8);
    testAssert(ctx.cursors.items[0].anchor == 6);

    ctx.indentWidth = 10;
    ctxDedent(&ctx);
    str = ctxGetContent(&ctx);
    testAssert(eqStrViewCStr(str, "test\nline2\nline3"));
    testAssert(ctx.cursors.items[0].idx == 5);
    testAssert(ctx.cursors.items[0].anchor == 0);

    ctxDedent(&ctx);
    str = ctxGetContent(&ctx);
    testAssert(eqStrViewCStr(str, "test\nline2\nline3"));
    testAssert(ctx.cursors.items[0].idx == 5);
    testAssert(ctx.cursors.items[0].anchor == 0);

    ctxDestroy(&ctx);
}

void test_dedentLastLine(void) {
    Ctx ctx;
    ctxInit(&ctx, true);
    ctxAppend(&ctx, sLen("test\n\t\t  line2"));
    ctxCurAdd(&ctx, 9);

    ctxDedent(&ctx);
    StrView str = ctxGetContent(&ctx);

    testAssert(eqStrViewCStr(str, "test\n                line2"));
    testAssert(ctx.cursors.items[0].idx == 21);
    testAssert(ctx.cursors.items[0].anchor == 16);

    ctx.indentWidth = 2;
    ctxDedent(&ctx);
    str = ctxGetContent(&ctx);
    testAssert(eqStrViewCStr(str, "test\n              line2"));
    testAssert(ctx.cursors.items[0].idx == 19);
    testAssert(ctx.cursors.items[0].anchor == 14);

    ctx.mergeSpaces = true;
    ctxDedent(&ctx);
    str = ctxGetContent(&ctx);
    testAssert(eqStrViewCStr(str, "test\n\t    line2"));
    testAssert(ctx.cursors.items[0].idx == 10);
    testAssert(ctx.cursors.items[0].anchor == 12);

    ctx.tabStop = 4;
    ctxDedent(&ctx);
    str = ctxGetContent(&ctx);
    testAssert(eqStrViewCStr(str, "test\n\t  line2"));
    testAssert(ctx.cursors.items[0].idx == 8);
    testAssert(ctx.cursors.items[0].anchor == 6);

    ctx.indentWidth = 10;
    ctxDedent(&ctx);
    str = ctxGetContent(&ctx);
    testAssert(eqStrViewCStr(str, "test\nline2"));
    testAssert(ctx.cursors.items[0].idx == 5);
    testAssert(ctx.cursors.items[0].anchor == 0);

    ctxDedent(&ctx);
    str = ctxGetContent(&ctx);
    testAssert(eqStrViewCStr(str, "test\nline2"));
    testAssert(ctx.cursors.items[0].idx == 5);
    testAssert(ctx.cursors.items[0].anchor == 0);

    ctxDestroy(&ctx);
}

void test_dedentEmpty(void) {
    Ctx ctx;
    ctxInit(&ctx, true);
    ctxAppend(&ctx, sLen("    "));
    ctxCurAdd(&ctx, 0);
    ctxDedent(&ctx);
    StrView str = ctxGetContent(&ctx);
    testAssert(eqStrViewCStr(str, ""));
    ctxDedent(&ctx);
    str = ctxGetContent(&ctx);
    testAssert(eqStrViewCStr(str, ""));

    ctxDestroy(&ctx);
}

void test_dedentManyCursors(void) {
    Ctx ctx;
    ctxInit(&ctx, true);
    ctxAppend(&ctx, sLen("    line1\n    line2\nline3\n    line4\n    line5"));
    ctxCurAdd(&ctx, 4);
    ctxCurAdd(&ctx, 12);
    ctxCurAdd(&ctx, 14);
    ctxCurAdd(&ctx, 16);
    ctxCurAdd(&ctx, 30);
    ctxCurAdd(&ctx, 35);
    ctxCurAdd(&ctx, 40);

    ctxDedent(&ctx);
    StrView str = ctxGetContent(&ctx);
    testAssert(eqStrViewCStr(str, "line1\nline2\nline3\nline4\nline5"));
    testAssert(ctx.cursors.len == 6);
    testAssert(ctx.cursors.items[0].idx == 0);
    testAssert(ctx.cursors.items[1].idx == 6);
    testAssert(ctx.cursors.items[2].idx == 8);
    testAssert(ctx.cursors.items[3].idx == 18);
    testAssert(ctx.cursors.items[4].idx == 23);
    testAssert(ctx.cursors.items[5].idx == 24);

    ctxDestroy(&ctx);
}

void test_dedentManySelections(void) {
    Ctx ctx;
    ctxInit(&ctx, true);
    ctxAppend(&ctx, sLen("    line1\n    line2\n    line3\nline4"));
    arrAppend(&ctx.sels, (CtxSelection){ 0, 3 });
    arrAppend(&ctx.sels, (CtxSelection){ 4, 10 });
    arrAppend(&ctx.sels, (CtxSelection){ 15, 16 });
    arrAppend(&ctx.sels, (CtxSelection){ 17, 25 });
    arrAppend(&ctx.sels, (CtxSelection){ 26, 27 });

    ctxDedent(&ctx);
    StrView str = ctxGetContent(&ctx);
    testAssert(eqStrViewCStr(str, "line1\nline2\nline3\nline4\nline5"));
    testAssert(ctx.sels.len == 4);
    testAssert(ctx.sels.items[0].startIdx == 0);
    testAssert(ctx.sels.items[0].endIdx == 6);
    testAssert(ctx.sels.items[1].startIdx == 7);
    testAssert(ctx.sels.items[1].endIdx == 8);
    testAssert(ctx.sels.items[2].startIdx == 9);
    testAssert(ctx.sels.items[2].endIdx == 13);
    testAssert(ctx.sels.items[3].startIdx == 14);
    testAssert(ctx.sels.items[3].endIdx == 15);

    ctxDestroy(&ctx);
}

testList(
    testMake(test_dedentOneLine),
    testMake(test_dedentFirstLine),
    testMake(test_dedentMiddleLine),
    testMake(test_dedentLastLine),
    testMake(test_dedentEmpty),
    testMake(test_dedentManyCursors),
    testMake(test_dedentManySelections)
)
