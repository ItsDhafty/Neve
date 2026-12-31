#include "clib_threads.h"
#include "nv_logging.h"
#include "nv_term.h"



#if (defined(NV_TERM_W) && !defined(NV_TERM_H))                                \
    || (!defined(NV_TERM_W) && defined(NV_TERM_H))
#error Both NV_TERM_W and NV_TERM_H must be defined
#endif

// Foreward declaration for _printWindowsError defined in nv_term_win32.c
static void _printErrMsg(const char *msg, char *desc);

#ifdef _WIN32
#include "win32/nv_term_win32.c"
#else
#include <errno.h>
#include "unix/nv_term_unix.c"
#endif // !_WIN32

bool termIsInit(void) {
    return g_initialized;
}

static ThreadLocal TermErr g_err = { 0 };

static void _printErrMsg(const char *msg, char *desc) {
    if (msg == NULL || *msg == '\0') {
        if (logIsInit()) {
            logFmt(Log_Error, "%s\n", desc);
        } else {
            (void)fprintf(stderr, "%s\r\n", desc);
        }
    } else {
        if (logIsInit()) {
            logFmt(Log_Error, "%s: %s\n", msg, desc);
        } else {
            (void)fprintf(stderr, "%s: %s\r\n", msg, desc);
        }
    }
}

void termErrLog(const char *msg) {
    switch (g_err.type) {
    case TermErrType_None:
        _printErrMsg(msg, (char *)"no error occurred");
        break;
    case TermErrType_Errno:
#ifdef _WIN32
        _printWindowsError(msg);
#else
        _printErrMsg(msg, strerror(errno));
#endif // !_WIN32
        break;
    default:
        nvUnreachable;
    }
}

void termErrSetErrno(void) {
    g_err.type = TermErrType_Errno;
}

void termErrClear(void) {
    g_err.type = TermErrType_None;
}
