#include "misc.h"

void format_bytes(uint64_t bytes, char *buf, size_t buf_size) {
    const char *units[] = {"B", "KB", "MB", "GB", "TB", "PB"};
    const size_t max_unit = sizeof(units) / sizeof(units[0]) - 1;

    double val = (double)bytes;
    size_t unit_idx = 0;

    while (val >= 1024.0 && unit_idx < max_unit) {
        val /= 1024.0;
        unit_idx++;
    }

    if (unit_idx == 0) {
        // Байты выводим целым числом (например, "512 B")
        snprintf(buf, buf_size, "%llu %s", (unsigned long long)bytes, units[unit_idx]);
    } else {
        // Остальное с 1 знаком после точки (например, "23.5 GB")
        snprintf(buf, buf_size, "%.1f %s", val, units[unit_idx]);
    }
}