// Extra imports needed by newer GameMaker Android runtimes (e.g. Retro Bowl 1.6.x).
// Without these, the first call to any of them lands in so_util's reloc_err and aborts.
// Locale "_l" variants ignore the locale (the loader only runs the C locale).
#include <vitasdk.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <stdarg.h>
#include <time.h>
#include <wchar.h>
#include <wctype.h>
#include <locale.h>
#include <math.h>
#include <fcntl.h>
#include <unistd.h>
#include <dirent.h>
#include <signal.h>
#include <errno.h>
#include <pthread.h>
#include <zlib.h>

int iswalpha_l_fake(wint_t c, void *l) { return iswalpha(c); }
int iswblank_l_fake(wint_t c, void *l) { return iswblank(c); }
int iswcntrl_l_fake(wint_t c, void *l) { return iswcntrl(c); }
int iswdigit_l_fake(wint_t c, void *l) { return iswdigit(c); }
int iswlower_l_fake(wint_t c, void *l) { return iswlower(c); }
int iswprint_l_fake(wint_t c, void *l) { return iswprint(c); }
int iswpunct_l_fake(wint_t c, void *l) { return iswpunct(c); }
int iswspace_l_fake(wint_t c, void *l) { return iswspace(c); }
int iswupper_l_fake(wint_t c, void *l) { return iswupper(c); }
int iswxdigit_l_fake(wint_t c, void *l) { return iswxdigit(c); }
wint_t towlower_l_fake(wint_t c, void *l) { return towlower(c); }
wint_t towupper_l_fake(wint_t c, void *l) { return towupper(c); }
int strcoll_l_fake(const char *a, const char *b, void *l) { return strcoll(a, b); }
size_t strxfrm_l_fake(char *d, const char *s, size_t n, void *l) { return strxfrm(d, s, n); }
int wcscoll_l_fake(const wchar_t *a, const wchar_t *b, void *l) { return wcscoll(a, b); }
size_t wcsxfrm_l_fake(wchar_t *d, const wchar_t *s, size_t n, void *l) { return wcsxfrm(d, s, n); }
size_t strftime_l_fake(char *s, size_t n, const char *f, const struct tm *t, void *l) { return strftime(s, n, f, t); }
long double strtold_l_fake(const char *s, char **e, void *l) { return strtold(s, e); }
long long strtoll_l_fake(const char *s, char **e, int b, void *l) { return strtoll(s, e, b); }
unsigned long long strtoull_l_fake(const char *s, char **e, int b, void *l) { return strtoull(s, e, b); }

// Fortified (_chk) variants from bionic
int __open_2_fake(const char *path, int flags) { return open(path, flags); }
ssize_t __read_chk_fake(int fd, void *buf, size_t count, size_t buflen) { return read(fd, buf, count); }
char *__strncpy_chk_fake(char *d, const char *s, size_t n, size_t dlen) { return strncpy(d, s, n); }
char *__strncpy_chk2_fake(char *d, const char *s, size_t n, size_t dlen, size_t slen) { return strncpy(d, s, n); }
void __FD_SET_chk_fake(int fd, uint32_t *set, size_t sz) { set[fd / 32] |= (1u << (fd % 32)); }
void __FD_CLR_chk_fake(int fd, uint32_t *set, size_t sz) { set[fd / 32] &= ~(1u << (fd % 32)); }
int __FD_ISSET_chk_fake(int fd, const uint32_t *set, size_t sz) { return (set[fd / 32] >> (fd % 32)) & 1; }

// Process, system and logging calls with no Vita equivalent
extern int debugPrintf(char *text, ...);
void android_set_abort_message_fake(const char *msg) { debugPrintf("abort message: %s\n", msg); }
void _exit_fake(int code) { debugPrintf("_exit(%d) called by %p\n", code, __builtin_return_address(0)); sceKernelExitProcess(code); }
int getpagesize_fake(void) { return 4096; }
int getuid_fake(void) { return 0; }
int getppid_fake(void) { return 1; }
int getpgid_fake(int pid) { return 0; }
int getpriority_fake(int which, int who) { return 0; }
const char *getprogname_fake(void) { return "yoyo"; }
int getrusage_fake(int who, void *usage) { memset(usage, 0, 72); return 0; } // bionic struct rusage is 72 bytes on arm32
long syscall_fake(long n, ...) { debugPrintf("syscall(%ld) called by %p\n", n, __builtin_return_address(0)); errno = ENOSYS; return -1; }
void openlog_fake(const char *id, int opt, int fac) {}
void closelog_fake(void) {}
void syslog_fake(int pri, const char *fmt, ...) {}
int sigaction_fake(int sig, const void *act, void *old) { return 0; }
int sigprocmask_fake(int how, const void *set, void *old) { return 0; }
int sigpending_fake(void *set) { if (set) memset(set, 0, 4); return 0; }
void *signal_fake(int sig, void *handler) { return NULL; }
int raise_fake(int sig) { debugPrintf("raise(%d) called by %p\n", sig, __builtin_return_address(0)); return 0; }
int pthread_atfork_fake(void *a, void *b, void *c) { return 0; }
char *if_indextoname_fake(unsigned idx, char *name) { errno = ENXIO; return NULL; }
int dl_iterate_phdr_fake(void *cb, void *data) { return 0; }

// bionic struct mallinfo: 10 size_t fields, returned via hidden pointer (sret)
struct bionic_mallinfo { size_t f[10]; };
struct bionic_mallinfo mallinfo_fake(void) { struct bionic_mallinfo m; memset(&m, 0, sizeof(m)); return m; }

// bionic statfs/statvfs on arm32: report plenty of free space, block size 4096
int statvfs_fake(const char *path, void *buf) {
	memset(buf, 0, 112);
	uint32_t *b = (uint32_t *)buf;
	b[0] = 4096; b[1] = 4096;            // f_bsize, f_frsize
	b[2] = 0x100000; b[4] = 0x80000;      // f_blocks, f_bfree (64-bit fields, low word)
	b[6] = 0x80000;                       // f_bavail
	return 0;
}
int fstatvfs_fake(int fd, void *buf) { return statvfs_fake(NULL, buf); }
int statfs_fake(const char *path, void *buf) {
	memset(buf, 0, 120);
	uint32_t *b = (uint32_t *)buf;
	b[1] = 4096;                          // f_bsize
	b[2] = 0x100000; b[4] = 0x80000; b[6] = 0x80000;
	return 0;
}
int fstatfs_fake(int fd, void *buf) { return statfs_fake(NULL, buf); }

// bionic pthread_rwlock_t is a 40-byte struct; keep a pointer to a real lock in its first word
static pthread_rwlock_t *rw_get(void **slot) {
	if (!*slot) {
		pthread_rwlock_t *l = calloc(1, sizeof(pthread_rwlock_t));
		pthread_rwlock_init(l, NULL);
		*slot = l;
	}
	return (pthread_rwlock_t *)*slot;
}
int pthread_rwlock_init_fake(void **lock, const void *attr) { *lock = NULL; rw_get(lock); return 0; }
int pthread_rwlock_wrlock_fake(void **lock) { return pthread_rwlock_wrlock(rw_get(lock)); }
int pthread_rwlock_unlock_fake(void **lock) { return pthread_rwlock_unlock(rw_get(lock)); }

// bionic struct dirent: u64 d_ino, s64 d_off, u16 d_reclen, u8 d_type, char d_name[256]
struct bionic_dirent {
	uint64_t d_ino;
	int64_t d_off;
	uint16_t d_reclen;
	uint8_t d_type;
	char d_name[256];
};
typedef struct { DIR *dir; struct bionic_dirent ent; } bionic_DIR;
void *opendir_fake(const char *path) {
	DIR *d = opendir(path);
	if (!d) return NULL;
	bionic_DIR *b = calloc(1, sizeof(bionic_DIR));
	b->dir = d;
	return b;
}
struct bionic_dirent *readdir_fake(bionic_DIR *b) {
	struct dirent *e = readdir(b->dir);
	if (!e) return NULL;
	memset(&b->ent, 0, sizeof(b->ent));
	b->ent.d_reclen = sizeof(b->ent);
	b->ent.d_type = SCE_S_ISDIR(e->d_stat.st_mode) ? 4 : 8; // DT_DIR : DT_REG
	strncpy(b->ent.d_name, e->d_name, 255);
	return &b->ent;
}
int closedir_fake(bionic_DIR *b) { int r = closedir(b->dir); free(b); return r; }

// Socket address layouts differ from bionic; report failure rather than return garbage
int net_fail_fake(void) { errno = ENOTSUP; return -1; }
void *gethostbyname_fake(const char *name) { return NULL; }
const char *gai_strerror_fake(int err) { return "network unavailable"; }

// bionic strerror_r is the XSI version (returns int, 0 on success). newlib built with
// _GNU_SOURCE gives the GNU version (returns char*), which libc++ reads as an error code and aborts.
int strerror_r_xsi(int err, char *buf, size_t len) {
	debugPrintf("strerror_r(%d) called by %p\n", err, __builtin_return_address(0));
	const char *msg = strerror(err);
	size_t n = strlen(msg);
	if (!buf || len == 0) return ERANGE;
	if (n >= len) { memcpy(buf, msg, len - 1); buf[len - 1] = 0; return ERANGE; }
	memcpy(buf, msg, n + 1);
	return 0;
}

// bionic clock IDs differ from newlib's (bionic REALTIME=0, MONOTONIC=1; newlib REALTIME=1, MONOTONIC=4).
// Passing bionic IDs straight through gave EINVAL, which libc++ turns into an uncaught system_error.
int clock_gettime_bionic(int bionic_id, struct timespec *ts) {
	clockid_t id;
	switch (bionic_id) {
	case 0: case 5: id = CLOCK_REALTIME; break;            // REALTIME, REALTIME_COARSE
	default: id = CLOCK_MONOTONIC; break; // MONOTONIC(_RAW/_COARSE), BOOTTIME, CPU-time clocks
	}
	int r = clock_gettime(id, ts);
	if (r != 0 && id != CLOCK_MONOTONIC) r = clock_gettime(CLOCK_MONOTONIC, ts);
	return r;
}
