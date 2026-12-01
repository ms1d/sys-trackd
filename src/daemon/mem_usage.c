#include "mem_usage.h"
#include "parsers.h"
#include <errno.h>
#include <fcntl.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>


static int stat_fd = -1;

// parses a valid number as a string to a 64-bit integer
uint64_t string_to_int(const char *first_dig, const char *last_dig) {
	uint64_t ret = 0;
	for (const char *p = first_dig; p <= last_dig; p++)
		ret += ret * 10 + (*p - '0');
	return ret;
}


float mem_usage(void) {
#define INP_SIZE 200
#define MEM_TOTAL_STR "MemTotal"
#define MEM_AVAIL_STR "MemAvailable"
	char inp[INP_SIZE] = {0};

	if (stat_fd < 0) {
		stat_fd = open("/proc/meminfo", O_RDONLY);
		if (stat_fd < 0) { perror("open"); return -ERR_MEM_USAGE_OPEN; }
	}

	int read_bytes = 0;
	while (read_bytes < INP_SIZE - 1) {
		ssize_t tmp = read(stat_fd, inp + read_bytes, INP_SIZE - 1 - read_bytes);
		if (tmp == 0) break;
		if (tmp < 0) {
			if (errno == EINTR) continue;
			perror("read");
			close(stat_fd); stat_fd = -1;
			return -ERR_MEM_USAGE_READ;
		}
		read_bytes += tmp;
	}

	char *curr = inp,
		 *mem_tot = NULL, *mem_tot_end = NULL,
		 *mem_avl = NULL, *mem_avl_end = NULL;

	while (curr - inp < INP_SIZE) {
		const int capacity = INP_SIZE - (curr - inp);
		const char *line_end = seek_char(curr, capacity, '\n');
		if (capacity < 0 || line_end == NULL) break;

		if (strncmp(curr, MEM_TOTAL_STR, sizeof(MEM_TOTAL_STR) - 1) == 0) {
			mem_tot = (char*)seek_digit(curr, capacity);
			// Subtract 2 to get the last digit
			mem_tot_end = (char*)seek_char(mem_tot, INP_SIZE - (curr - inp), 'k') - 2;
		}

		else if (strncmp(curr, MEM_AVAIL_STR, sizeof(MEM_AVAIL_STR) - 1) == 0) {
			mem_avl = (char*)seek_digit(curr, capacity);
			// Subtract 2 to get the last digit
			mem_avl_end = (char*)seek_char(mem_avl, INP_SIZE - (mem_avl - inp), 'k') - 2;
		}

		if (mem_tot && mem_avl) break;
		curr = (char*)line_end + 1;
	}

	if (!mem_tot || !mem_avl) return -ERR_MEM_USAGE_DIG;

	uint64_t mem_tot_kb = string_to_int(mem_tot, mem_tot_end);
	uint64_t mem_avl_kb = string_to_int(mem_avl, mem_avl_end);
	uint64_t mem_usd_kb = mem_tot_kb - mem_avl_kb;

#ifdef ENABLE_CACHE
	if (lseek(stat_fd, 0, SEEK_SET) < 0) {
		close(stat_fd);
		stat_fd = -1;
	}
#else
	close(stat_fd);
	stat_fd = -1;
#endif
    return (float)mem_usd_kb / (float)mem_tot_kb;
#undef INP_SIZE
}
