#ifndef LOG_H
#define LOG_H

void log_indent(void);
void log_unindent(void);
[[gnu::format(printf, 1, 2)]] void log_error(const char * const fmt, ...);
[[gnu::format(printf, 1, 2)]] void log_warning(const char * const fmt, ...);
[[gnu::format(printf, 1, 2)]] void log_debug(const char * const fmt, ...);
[[gnu::format(printf, 1, 2)]] void log_info(const char * const fmt, ...);
[[gnu::format(printf, 1, 2)]] void log_append_error(const char * const fmt, ...);
[[gnu::format(printf, 1, 2)]] void log_append_warning(const char * const fmt, ...);
[[gnu::format(printf, 1, 2)]] void log_append_debug(const char * const fmt, ...);
[[gnu::format(printf, 1, 2)]] void log_append_info(const char * const fmt, ...);

#endif /* LOG_H */
