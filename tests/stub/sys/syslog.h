#pragma once
#include <stdarg.h>
enum { LOG_NOTICE = 5 };
void syslog(int pri, const char *fmt, ...);