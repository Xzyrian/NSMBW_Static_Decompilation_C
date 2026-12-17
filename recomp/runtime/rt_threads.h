/* rt_threads.h - the renderer's worker pool and files written in the background (rt_threads.c) */
#pragma once
#include <stddef.h>
/* fn(0) .. fn(n - 1), shared with at most that many workers (rt.h plat_parallel_for: with all) */
void plat_parallel_for_n(int n, int helpers, void (*fn)(int i, void *arg), void *arg);
/* add bytes to the end of a file on a background thread; a new file begins with head (32 bytes at most).
   data: from malloc, freed once written */
void plat_file_append(const char *path, const void *head, size_t nhead, void *data, size_t n);
void plat_file_append_finish(void);
