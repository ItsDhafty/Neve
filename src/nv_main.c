#include <assert.h>
#include <string.h>
#include <stdio.h>

#include "nv_editor.h"
#include "nv_key.h"
#include "nv_logging.h"
#include "nv_term.h"

static bool g_neveIsInit = false;

bool initNeve(void) {
    if (!termInit()) {
        termErrLog("failed to initialize the terminal");
        return false;
    }

    if (!termEnableRawMode(0)) {
        termErrLog("failed to enable raw mode");
        return false;
    }

    editorInit();

    if (!keyInit()) {
        editorQuit();
        printf("failed to read the key strokes");
        return false;
    }

    g_neveIsInit = true;

    return true;
}

void quitNeve(void) {
    if (!g_neveIsInit) {
        return;
    }

    keyQuit();
    editorQuit();
    termQuit();
}

int keyLogMode(void) {
    if (!termInit()) {
        termErrLog("failed to initialize the terminal");
        return 1;
    }

    if (!termEnableRawMode(1)) {
        termErrLog("failed to enable raw mode");
        return 1;
    }

    if (!keyInit()) {
        printf("failed to read the key strokes");
        return 1;
    }

    char buf[32];
    StrBuf sb = strBufMake(buf, sizeof(buf));

    while (true) {
        Key k = keyGet();

        if (k == Key_None) {
            continue;
        }
        sb.len = 0;
        keyGetName(k, &sb);
        printf(StrFmt"\n", StrArg(&sb));
        fflush(stdout);
        if (k == KeyCtrl('c')) break;
    }

    keyQuit();
    termQuit();

    return 0;
}

void bufResultError(const char *file, BufResult res) {
    switch (res.kind) {
    case BufResult_Success: break;
    case BufResult_EncodingError:
        g_ed.cmdResult = cmdResultFailed(
            "cannot open file '%s': not encoded in UTF-8",
            file
        );
        break;
    case BufResult_IOError:
        switch (res.ioResult) {
        case FileIOResult_Success: break;
        case FileIOResult_FileNotFound:
            nvAssert(false, "file not found should succeed making a new one");
            break;
        case FileIOResult_BadPath:
            g_ed.cmdResult = cmdResultFailed(
                "cannot open file '%s': invalid path",
                file
            );
            break;
        case FileIOResult_OperationNotAllowed:
            g_ed.cmdResult = cmdResultFailed(
                "cannot open file '%s': operation not allowed",
                file
            );
            break;
        case FileIOResult_PermissionDenied:
            g_ed.cmdResult = cmdResultFailed(
                "cannot open file '%s': insufficient permissions",
                file
            );
            break;
        case FileIOResult_FileTooBig:
        case FileIOResult_OtherIOError:
            g_ed.cmdResult = cmdResultFailed(
                "cannot open file '%s': insufficient permissions",
                file
            );
            break;
        }
    }
}

// TODO: use wmain on Windows
int main(int argc, char **argv) {
    int ret = 0;
    if (!logInit(NULL)) {
        printf("Failed to generate log.\n");
        ret = 1;
        goto exit;
    }

    if (argc > 2) {
        printf("Usage: neve [file]\n");
        ret = 1;
        goto exit;
    }

    if (argc == 2 && strcmp(argv[1], "--keys") == 0) {
        ret = keyLogMode();
        goto exit;
    }

    if (!initNeve()) {
        ret = 1;
        goto exit;
    }

    if (argc == 2) {
        BufResult result = editorOpen(argv[1]);
        if (result.kind != BufResult_Success) {
            editorNewBuf();
            bufResultError(argv[1], result);
        }
    } else {
        editorNewBuf();
    }

    while (g_ed.running) {
        editorHandleKey(keyGet());
        editorRefresh();
    }

exit:
    quitNeve();
    logQuit();

    if (memHasAllocs()) {
        memPrintAllocs();
    }
    return ret;
}
