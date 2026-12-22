#include "nv_context.h"
#include "nv_test.h"
#include "nv_escapes.h"
#include "nv_context.c"

bool eqStrViewCStr(StrView sv, const char *cStr) {
    return strncmp((char *)sv.buf, cStr, sv.len) == 0;
}

void test_indentOneLine(void) {
    Ctx ctx;
    ctxInit(&ctx, true);
    ctxAppend(&ctx, sLen("test"));
    ctxCurAdd(&ctx, 0);

    ctxIndent(&ctx);
    StrView str = ctxGetContent(&ctx);

    testAssert(eqStrViewCStr(str, "    test"));
    testAssert(ctx.cursors.items[0].idx == 4);
    testAssert(ctx.cursors.items[0].anchor == 4);

    ctx.indentWidth = 2;
    ctxIndent(&ctx);
    str = ctxGetContent(&ctx);
    testAssert(eqStrViewCStr(str, "      test"));
    testAssert(ctx.cursors.items[0].idx == 6);
    testAssert(ctx.cursors.items[0].anchor == 6);

    ctx.mergeSpaces = true;
    ctxIndent(&ctx);
    str = ctxGetContent(&ctx);
    testAssert(eqStrViewCStr(str, "\ttest"));
    testAssert(ctx.cursors.items[0].idx == 1);
    testAssert(ctx.cursors.items[0].anchor == 8);

    ctx.tabStop = 4;
    ctx.indentWidth = 6;
    ctxIndent(&ctx);
    str = ctxGetContent(&ctx);
    testAssert(eqStrViewCStr(str, "\t  test"));
    testAssert(ctx.cursors.items[0].idx == 3);
    testAssert(ctx.cursors.items[0].anchor == 6);

    ctxDestroy(&ctx);
}

void test_indentFirstLine(void) {
    Ctx ctx;
    ctxInit(&ctx, true);
    ctxAppend(&ctx, sLen("test\nline2"));
    ctxCurAdd(&ctx, 0);

    ctxIndent(&ctx);
    StrView str = ctxGetContent(&ctx);

    testAssert(eqStrViewCStr(str, "    test\nline2"));
    testAssert(ctx.cursors.items[0].idx == 4);
    testAssert(ctx.cursors.items[0].anchor == 4);

    ctx.indentWidth = 2;
    ctxIndent(&ctx);
    str = ctxGetContent(&ctx);
    testAssert(eqStrViewCStr(str, "      test\nline2"));
    testAssert(ctx.cursors.items[0].idx == 6);
    testAssert(ctx.cursors.items[0].anchor == 6);

    ctx.mergeSpaces = true;
    ctxIndent(&ctx);
    str = ctxGetContent(&ctx);
    testAssert(eqStrViewCStr(str, "\ttest\nline2"));
    testAssert(ctx.cursors.items[0].idx == 1);
    testAssert(ctx.cursors.items[0].anchor == 8);

    ctx.tabStop = 4;
    ctx.indentWidth = 6;
    ctxIndent(&ctx);
    str = ctxGetContent(&ctx);
    testAssert(eqStrViewCStr(str, "\t  test\nline2"));
    testAssert(ctx.cursors.items[0].idx == 3);
    testAssert(ctx.cursors.items[0].anchor == 6);

    ctxDestroy(&ctx);
}

void test_indentMiddleLine(void) {
    Ctx ctx;
    ctxInit(&ctx, true);
    ctxAppend(&ctx, sLen("test\nline2\nline3"));
    ctxCurAdd(&ctx, 5);

    ctxIndent(&ctx);
    StrView str = ctxGetContent(&ctx);

    testAssert(eqStrViewCStr(str, "test\n    line2\nline3"));
    testAssert(ctx.cursors.items[0].idx == 9);
    testAssert(ctx.cursors.items[0].anchor == 4);

    ctx.indentWidth = 2;
    ctxIndent(&ctx);
    str = ctxGetContent(&ctx);
    testAssert(eqStrViewCStr(str, "test\n      line2\nline3"));
    testAssert(ctx.cursors.items[0].idx == 11);
    testAssert(ctx.cursors.items[0].anchor == 6);

    ctx.mergeSpaces = true;
    ctxIndent(&ctx);
    str = ctxGetContent(&ctx);
    testAssert(eqStrViewCStr(str, "test\n\tline2\nline3"));
    testAssert(ctx.cursors.items[0].idx == 6);
    testAssert(ctx.cursors.items[0].anchor == 8);

    ctx.tabStop = 4;
    ctx.indentWidth = 6;
    ctxIndent(&ctx);
    str = ctxGetContent(&ctx);
    testAssert(eqStrViewCStr(str, "test\n\t  line2\nline3"));
    testAssert(ctx.cursors.items[0].idx == 8);
    testAssert(ctx.cursors.items[0].anchor == 6);

    ctxDestroy(&ctx);
}

void test_indentLastLine(void) {
    Ctx ctx;
    ctxInit(&ctx, true);
    ctxAppend(&ctx, sLen("test\nline2"));
    ctxCurAdd(&ctx, 5);

    ctxIndent(&ctx);
    StrView str = ctxGetContent(&ctx);

    testAssert(eqStrViewCStr(str, "test\n    line2"));
    testAssert(ctx.cursors.items[0].idx == 9);
    testAssert(ctx.cursors.items[0].anchor == 4);

    ctx.indentWidth = 2;
    ctxIndent(&ctx);
    str = ctxGetContent(&ctx);
    testAssert(eqStrViewCStr(str, "test\n      line2"));
    testAssert(ctx.cursors.items[0].idx == 11);
    testAssert(ctx.cursors.items[0].anchor == 6);

    ctx.mergeSpaces = true;
    ctxIndent(&ctx);
    str = ctxGetContent(&ctx);
    testAssert(eqStrViewCStr(str, "test\n\tline2"));
    testAssert(ctx.cursors.items[0].idx == 6);
    testAssert(ctx.cursors.items[0].anchor == 8);

    ctx.tabStop = 4;
    ctx.indentWidth = 6;
    ctxIndent(&ctx);
    str = ctxGetContent(&ctx);
    testAssert(eqStrViewCStr(str, "test\n\t  line2"));
    testAssert(ctx.cursors.items[0].idx == 8);
    testAssert(ctx.cursors.items[0].anchor == 6);

    ctxDestroy(&ctx);
}

void test_indentEmpty(void) {
    Ctx ctx;
    ctxInit(&ctx, true);
    ctxCurAdd(&ctx, 0);
    ctxIndent(&ctx);
    StrView str = ctxGetContent(&ctx);
    testAssert(eqStrViewCStr(str, "    "));
    ctxDestroy(&ctx);
}

void test_indentManyCursors(void) {
    Ctx ctx;
    ctxInit(&ctx, true);
    ctxAppend(&ctx, sLen("line1\nline2\nline3\nline4\nline5"));
    ctxCurAdd(&ctx, 0);
    ctxCurAdd(&ctx, 6);
    ctxCurAdd(&ctx, 8);
    ctxCurAdd(&ctx, 18);
    ctxCurAdd(&ctx, 23);
    ctxCurAdd(&ctx, 24);

    ctxIndent(&ctx);
    StrView str = ctxGetContent(&ctx);
    testAssert(eqStrViewCStr(str, "    line1\n    line2\nline3\n    line4\n    line5"));
    testAssert(ctx.cursors.len == 6);
    testAssert(ctx.cursors.items[0].idx == 4);
    testAssert(ctx.cursors.items[1].idx == 14);
    testAssert(ctx.cursors.items[2].idx == 16);
    testAssert(ctx.cursors.items[3].idx == 30);
    testAssert(ctx.cursors.items[4].idx == 35);
    testAssert(ctx.cursors.items[5].idx == 40);
    ctxDestroy(&ctx);
}

void test_indentManySelections(void) {
    Ctx ctx;
    ctxInit(&ctx, true);
    ctxAppend(&ctx, sLen("line1\nline2\nline3\nline4"));
    arrAppend(&ctx.sels, (CtxSelection){ 0, 6 });
    arrAppend(&ctx.sels, (CtxSelection){ 7, 8 });
    arrAppend(&ctx.sels, (CtxSelection){ 9, 13 });
    arrAppend(&ctx.sels, (CtxSelection){ 14, 15 });

    ctxIndent(&ctx);
    StrView str = ctxGetContent(&ctx);
    testAssert(eqStrViewCStr(str, "    line1\n    line2\n    line3\nline4"));
    testAssert(ctx.sels.len == 4);
    testAssert(ctx.sels.items[0].startIdx == 4);
    testAssert(ctx.sels.items[0].endIdx == 10);
    testAssert(ctx.sels.items[1].startIdx == 15);
    testAssert(ctx.sels.items[1].endIdx == 16);
    testAssert(ctx.sels.items[2].startIdx == 17);
    testAssert(ctx.sels.items[2].endIdx == 25);
    testAssert(ctx.sels.items[3].startIdx == 26);
    testAssert(ctx.sels.items[3].endIdx == 27);

    ctxDestroy(&ctx);
}

testList(
    testMake(test_indentOneLine),
    testMake(test_indentFirstLine),
    testMake(test_indentMiddleLine),
    testMake(test_indentLastLine),
    testMake(test_indentEmpty),
    testMake(test_indentManyCursors),
    testMake(test_indentManySelections)
)
