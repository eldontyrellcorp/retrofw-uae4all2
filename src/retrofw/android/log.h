/* RetroFW: Android logging redirected to stderr */
#ifndef RETROFW_ANDROID_LOG_H
#define RETROFW_ANDROID_LOG_H
#include <stdio.h>
#define ANDROID_LOG_INFO 4
#define ANDROID_LOG_ERROR 6
#define __android_log_print(prio, tag, ...) (fprintf(stderr, "[%s] ", tag), fprintf(stderr, __VA_ARGS__), fputc('\n', stderr))
#endif
