/*-
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 * 1. Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 *
 * THIS SOFTWARE IS PROVIDED BY THE AUTHOR(S) ``AS IS'' AND ANY EXPRESS OR
 * IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES
 * OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE DISCLAIMED.
 * IN NO EVENT SHALL THE AUTHOR(S) BE LIABLE FOR ANY DIRECT, INDIRECT,
 * INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT
 * NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,
 * DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY
 * THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
 * (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF
 * THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

#include "archive_platform.h"

#include <errno.h>
#ifdef HAVE_STDINT_H
#include <stdint.h>
#endif
#ifdef HAVE_STDIO_H
#include <stdio.h>
#endif
#include <dlfcn.h>
#include <pthread.h>

#include "archive.h"
#include "archive_private.h"
#include "archive_late_private.h"

/* https://uapi-group.org/specifications/specs/elf_dlopen_metadata/ */
#define DLOPEN_NOTE(name, description, soname)				\
static const struct {							\
	uint32_t namesz, descsz, type;					\
	char vendor[4];							\
	char json[sizeof(DLOPEN_JSON(name, description, soname))];	\
} name ## _note								\
    __attribute__((__used__, __aligned__(4),				\
    __section__(".note.dlopen"))) = {					\
	4, sizeof(DLOPEN_JSON(name, description, soname)), 0x407c0c0a,	\
	"FDO", DLOPEN_JSON(name, description, soname)			\
}
#define DLOPEN_JSON(name, description, soname)				\
	"[{\"feature\":\"" #name "\",\"description\":\"" description	\
	"\",\"priority\":\"recommended\",\"soname\":[\"" soname "\"]}]"

#define DEFINE(symbol)	__typeof__(symbol) *__archive_late_ ## symbol;
#define LOAD(symbol)							\
	|| (*(void **)&__archive_late_ ## symbol =			\
	    dlsym(lib, #symbol)) == NULL

/*
 * __archive_late_name(): the library opened, once for all threads.  The
 * message is empty, or says why it can't be used.
 */
#define LATE(name, description, soname, SYMBOLS)			\
DLOPEN_NOTE(name, description, soname);					\
SYMBOLS(DEFINE)								\
static char name ## _message[256];					\
static void								\
name ## _open(void)							\
{									\
	void *lib = dlopen(soname, RTLD_NOW);				\
	if (lib == NULL SYMBOLS(LOAD))					\
		snprintf(name ## _message, sizeof(name ## _message),	\
		    "%s", dlerror());					\
}									\
int									\
__archive_late_ ## name(struct archive *a)				\
{									\
	static pthread_once_t once = PTHREAD_ONCE_INIT;			\
	pthread_once(&once, name ## _open);				\
	if (name ## _message[0] == '\0')				\
		return (ARCHIVE_OK);					\
	if (a != NULL)							\
		archive_set_error(a, ELIBACC, "%s",			\
		    name ## _message);					\
	return (ARCHIVE_FATAL);						\
}

#if defined(HAVE_ZLIB_H)
LATE(zlib, "zlib",
    "libz.so.1", ARCHIVE_LATE_ZLIB)

#undef crc32
#define crc32 own_crc32
#include "archive_crc32.h"
#undef crc32

unsigned long
__archive_crc32(unsigned long crc, const void *p, size_t len)
{
	if (__archive_late_zlib(NULL) != ARCHIVE_OK)
		return (own_crc32(crc, p, len));
	return ((*__archive_late_crc32)(crc, p, (unsigned)len));
}
#endif

#if defined(HAVE_BZLIB_H)
LATE(bzip2, "bzip2",
    "libbz2.so.1.0", ARCHIVE_LATE_BZIP2)
#endif

#if defined(HAVE_LZMA_H)
LATE(lzma, "lzma, xz and lzip",
    "liblzma.so.5", ARCHIVE_LATE_LZMA)
#endif

#if defined(HAVE_LZ4_H)
LATE(lz4, "lz4",
    "liblz4.so.1", ARCHIVE_LATE_LZ4)
#endif

#if defined(HAVE_ZSTD_H)
LATE(zstd, "zstd",
    "libzstd.so.1", ARCHIVE_LATE_ZSTD)
#endif

#if defined(HAVE_EXPAT_H)
LATE(expat, "xar archives",
    "libexpat.so.1", ARCHIVE_LATE_EXPAT)
#endif

#if defined(HAVE_OPENSSL_EVP_H)
#define STRING(n) #n
#define SONAME(n) "libcrypto.so." STRING(n)
LATE(crypto, "checksums and encryption",
    SONAME(OPENSSL_SHLIB_VERSION), ARCHIVE_LATE_CRYPTO)
#endif

#if ARCHIVE_ACL_LIBACL
LATE(acl, "ACLs",
    "libacl.so.1", ARCHIVE_LATE_ACL)
#endif
