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

#ifndef ARCHIVE_LATE_PRIVATE_H_INCLUDED
#define ARCHIVE_LATE_PRIVATE_H_INCLUDED

#ifndef __LIBARCHIVE_BUILD
#error This header is only to be used internally to libarchive.
#endif

/*
 * The libraries that an archive may need are opened when one does need
 * them: a program that reads plain tar files needs none installed.
 *
 * Code that wants a library first asks for it, before anything else of it:
 *
 *	if (__archive_late_zlib(&a->archive) != ARCHIVE_OK)
 *		return (ARCHIVE_FATAL);
 *
 * It is ARCHIVE_OK, or ARCHIVE_FATAL with an error, set on the archive (if
 * that isn't NULL), that names the library.  From then on the library's
 * functions are called as ever, by the macros below.  Those that only free
 * something may be called without it: then there is nothing to free.
 *
 * Include this after everything else.
 */

struct archive;

#if defined(HAVE_ZLIB_H)
#include <zlib.h>
#define ARCHIVE_LATE_ZLIB(_) \
	_(inflateInit_) _(inflateInit2_) _(inflateReset) _(inflate) \
	_(inflateSetDictionary) _(deflateInit_) _(deflateInit2_) \
	_(deflateReset) _(deflate) _(crc32) _(zlibVersion) _(inflateEnd) \
	_(deflateEnd)
#define _(f) extern __typeof__(f) *__archive_late_##f;
ARCHIVE_LATE_ZLIB(_)
#undef _
int __archive_late_zlib(struct archive *);
#define inflateInit_(...) ((*__archive_late_inflateInit_)(__VA_ARGS__))
#define inflateInit2_(...) ((*__archive_late_inflateInit2_)(__VA_ARGS__))
#define inflateReset(...) ((*__archive_late_inflateReset)(__VA_ARGS__))
#define inflate(...) ((*__archive_late_inflate)(__VA_ARGS__))
#define inflateSetDictionary(...) ((*__archive_late_inflateSetDictionary)(__VA_ARGS__))
#define deflateInit_(...) ((*__archive_late_deflateInit_)(__VA_ARGS__))
#define deflateInit2_(...) ((*__archive_late_deflateInit2_)(__VA_ARGS__))
#define deflateReset(...) ((*__archive_late_deflateReset)(__VA_ARGS__))
#define deflate(...) ((*__archive_late_deflate)(__VA_ARGS__))
#define zlibVersion(...) ((*__archive_late_zlibVersion)(__VA_ARGS__))
/* zlib's, which is faster than our own, if it is there. */
unsigned long __archive_crc32(unsigned long, const void *, size_t);
#define crc32(crc, p, len) __archive_crc32(crc, p, len)
#define inflateEnd(...) \
	(__archive_late_inflateEnd != NULL ? \
	(*__archive_late_inflateEnd)(__VA_ARGS__) : Z_OK)
#define deflateEnd(...) \
	(__archive_late_deflateEnd != NULL ? \
	(*__archive_late_deflateEnd)(__VA_ARGS__) : Z_OK)
#endif

#if defined(HAVE_BZLIB_H)
#include <bzlib.h>
#define ARCHIVE_LATE_BZIP2(_) \
	_(BZ2_bzDecompressInit) _(BZ2_bzDecompress) _(BZ2_bzCompressInit) \
	_(BZ2_bzCompress) _(BZ2_bzlibVersion) _(BZ2_bzDecompressEnd) \
	_(BZ2_bzCompressEnd)
#define _(f) extern __typeof__(f) *__archive_late_##f;
ARCHIVE_LATE_BZIP2(_)
#undef _
int __archive_late_bzip2(struct archive *);
#define BZ2_bzDecompressInit(...) ((*__archive_late_BZ2_bzDecompressInit)(__VA_ARGS__))
#define BZ2_bzDecompress(...) ((*__archive_late_BZ2_bzDecompress)(__VA_ARGS__))
#define BZ2_bzCompressInit(...) ((*__archive_late_BZ2_bzCompressInit)(__VA_ARGS__))
#define BZ2_bzCompress(...) ((*__archive_late_BZ2_bzCompress)(__VA_ARGS__))
#define BZ2_bzlibVersion(...) ((*__archive_late_BZ2_bzlibVersion)(__VA_ARGS__))
#define BZ2_bzDecompressEnd(...) \
	(__archive_late_BZ2_bzDecompressEnd != NULL ? \
	(*__archive_late_BZ2_bzDecompressEnd)(__VA_ARGS__) : BZ_OK)
#define BZ2_bzCompressEnd(...) \
	(__archive_late_BZ2_bzCompressEnd != NULL ? \
	(*__archive_late_BZ2_bzCompressEnd)(__VA_ARGS__) : BZ_OK)
#endif

#if defined(HAVE_LZMA_H)
#include <lzma.h>
#define ARCHIVE_LATE_LZMA(_) \
	_(lzma_stream_decoder) _(lzma_alone_decoder) _(lzma_raw_decoder) \
	_(lzma_properties_decode) _(lzma_code) _(lzma_crc32) \
	_(lzma_stream_encoder) _(lzma_stream_encoder_mt) \
	_(lzma_alone_encoder) _(lzma_raw_encoder) _(lzma_lzma_preset) \
	_(lzma_cputhreads) _(lzma_memusage) _(lzma_properties_size) \
	_(lzma_properties_encode) _(lzma_version_string) _(lzma_end)
#define _(f) extern __typeof__(f) *__archive_late_##f;
ARCHIVE_LATE_LZMA(_)
#undef _
int __archive_late_lzma(struct archive *);
#define lzma_stream_decoder(...) ((*__archive_late_lzma_stream_decoder)(__VA_ARGS__))
#define lzma_alone_decoder(...) ((*__archive_late_lzma_alone_decoder)(__VA_ARGS__))
#define lzma_raw_decoder(...) ((*__archive_late_lzma_raw_decoder)(__VA_ARGS__))
#define lzma_properties_decode(...) ((*__archive_late_lzma_properties_decode)(__VA_ARGS__))
#define lzma_code(...) ((*__archive_late_lzma_code)(__VA_ARGS__))
#define lzma_crc32(...) ((*__archive_late_lzma_crc32)(__VA_ARGS__))
#define lzma_stream_encoder(...) ((*__archive_late_lzma_stream_encoder)(__VA_ARGS__))
#define lzma_stream_encoder_mt(...) ((*__archive_late_lzma_stream_encoder_mt)(__VA_ARGS__))
#define lzma_alone_encoder(...) ((*__archive_late_lzma_alone_encoder)(__VA_ARGS__))
#define lzma_raw_encoder(...) ((*__archive_late_lzma_raw_encoder)(__VA_ARGS__))
#define lzma_lzma_preset(...) ((*__archive_late_lzma_lzma_preset)(__VA_ARGS__))
#define lzma_cputhreads(...) ((*__archive_late_lzma_cputhreads)(__VA_ARGS__))
#define lzma_memusage(...) ((*__archive_late_lzma_memusage)(__VA_ARGS__))
#define lzma_properties_size(...) ((*__archive_late_lzma_properties_size)(__VA_ARGS__))
#define lzma_properties_encode(...) ((*__archive_late_lzma_properties_encode)(__VA_ARGS__))
#define lzma_version_string(...) ((*__archive_late_lzma_version_string)(__VA_ARGS__))
#define lzma_end(...) \
	(__archive_late_lzma_end != NULL ? \
	(*__archive_late_lzma_end)(__VA_ARGS__) : (void)0)
#endif

#if defined(HAVE_LZ4_H)
#include <lz4.h>
#include <lz4hc.h>
#define ARCHIVE_LATE_LZ4(_) \
	_(LZ4_decompress_safe) _(LZ4_decompress_safe_usingDict) \
	_(LZ4_compress_default) _(LZ4_compress_HC) _(LZ4_createStream) \
	_(LZ4_loadDict) _(LZ4_compress_fast_continue) _(LZ4_saveDict) \
	_(LZ4_createStreamHC) _(LZ4_resetStreamHC) _(LZ4_loadDictHC) \
	_(LZ4_compress_HC_continue) _(LZ4_saveDictHC) \
	_(LZ4_versionString) _(LZ4_freeStream) _(LZ4_freeStreamHC)
#define _(f) extern __typeof__(f) *__archive_late_##f;
ARCHIVE_LATE_LZ4(_)
#undef _
int __archive_late_lz4(struct archive *);
#define LZ4_decompress_safe(...) ((*__archive_late_LZ4_decompress_safe)(__VA_ARGS__))
#define LZ4_decompress_safe_usingDict(...) ((*__archive_late_LZ4_decompress_safe_usingDict)(__VA_ARGS__))
#define LZ4_compress_default(...) ((*__archive_late_LZ4_compress_default)(__VA_ARGS__))
#define LZ4_compress_HC(...) ((*__archive_late_LZ4_compress_HC)(__VA_ARGS__))
#define LZ4_createStream(...) ((*__archive_late_LZ4_createStream)(__VA_ARGS__))
#define LZ4_loadDict(...) ((*__archive_late_LZ4_loadDict)(__VA_ARGS__))
#define LZ4_compress_fast_continue(...) ((*__archive_late_LZ4_compress_fast_continue)(__VA_ARGS__))
#define LZ4_saveDict(...) ((*__archive_late_LZ4_saveDict)(__VA_ARGS__))
#define LZ4_createStreamHC(...) ((*__archive_late_LZ4_createStreamHC)(__VA_ARGS__))
#define LZ4_resetStreamHC(...) ((*__archive_late_LZ4_resetStreamHC)(__VA_ARGS__))
#define LZ4_loadDictHC(...) ((*__archive_late_LZ4_loadDictHC)(__VA_ARGS__))
#define LZ4_compress_HC_continue(...) ((*__archive_late_LZ4_compress_HC_continue)(__VA_ARGS__))
#define LZ4_saveDictHC(...) ((*__archive_late_LZ4_saveDictHC)(__VA_ARGS__))
#define LZ4_versionString(...) ((*__archive_late_LZ4_versionString)(__VA_ARGS__))
#define LZ4_freeStream(...) \
	(__archive_late_LZ4_freeStream != NULL ? \
	(*__archive_late_LZ4_freeStream)(__VA_ARGS__) : 0)
#define LZ4_freeStreamHC(...) \
	(__archive_late_LZ4_freeStreamHC != NULL ? \
	(*__archive_late_LZ4_freeStreamHC)(__VA_ARGS__) : 0)
#endif

#if defined(HAVE_ZSTD_H)
#include <zstd.h>
#define ARCHIVE_LATE_ZSTD(_) \
	_(ZSTD_createDStream) _(ZSTD_initDStream) \
	_(ZSTD_decompressStream) _(ZSTD_DStreamOutSize) \
	_(ZSTD_createCStream) _(ZSTD_initCStream) _(ZSTD_compressStream) \
	_(ZSTD_compressStream2) _(ZSTD_endStream) _(ZSTD_CStreamOutSize) \
	_(ZSTD_CCtx_reset) _(ZSTD_CCtx_setParameter) _(ZSTD_cParam_getBounds) \
	_(ZSTD_minCLevel) _(ZSTD_maxCLevel) _(ZSTD_isError) \
	_(ZSTD_getErrorName) _(ZSTD_versionNumber) _(ZSTD_versionString) \
	_(ZSTD_freeDStream) _(ZSTD_freeCStream)
#define _(f) extern __typeof__(f) *__archive_late_##f;
ARCHIVE_LATE_ZSTD(_)
#undef _
int __archive_late_zstd(struct archive *);
#define ZSTD_createDStream(...) ((*__archive_late_ZSTD_createDStream)(__VA_ARGS__))
#define ZSTD_initDStream(...) ((*__archive_late_ZSTD_initDStream)(__VA_ARGS__))
#define ZSTD_decompressStream(...) ((*__archive_late_ZSTD_decompressStream)(__VA_ARGS__))
#define ZSTD_DStreamOutSize(...) ((*__archive_late_ZSTD_DStreamOutSize)(__VA_ARGS__))
#define ZSTD_createCStream(...) ((*__archive_late_ZSTD_createCStream)(__VA_ARGS__))
#define ZSTD_initCStream(...) ((*__archive_late_ZSTD_initCStream)(__VA_ARGS__))
#define ZSTD_compressStream(...) ((*__archive_late_ZSTD_compressStream)(__VA_ARGS__))
#define ZSTD_compressStream2(...) ((*__archive_late_ZSTD_compressStream2)(__VA_ARGS__))
#define ZSTD_endStream(...) ((*__archive_late_ZSTD_endStream)(__VA_ARGS__))
#define ZSTD_CStreamOutSize(...) ((*__archive_late_ZSTD_CStreamOutSize)(__VA_ARGS__))
#define ZSTD_CCtx_reset(...) ((*__archive_late_ZSTD_CCtx_reset)(__VA_ARGS__))
#define ZSTD_CCtx_setParameter(...) ((*__archive_late_ZSTD_CCtx_setParameter)(__VA_ARGS__))
#define ZSTD_cParam_getBounds(...) ((*__archive_late_ZSTD_cParam_getBounds)(__VA_ARGS__))
#define ZSTD_minCLevel(...) ((*__archive_late_ZSTD_minCLevel)(__VA_ARGS__))
#define ZSTD_maxCLevel(...) ((*__archive_late_ZSTD_maxCLevel)(__VA_ARGS__))
#define ZSTD_isError(...) ((*__archive_late_ZSTD_isError)(__VA_ARGS__))
#define ZSTD_getErrorName(...) ((*__archive_late_ZSTD_getErrorName)(__VA_ARGS__))
#define ZSTD_versionNumber(...) ((*__archive_late_ZSTD_versionNumber)(__VA_ARGS__))
#define ZSTD_versionString(...) ((*__archive_late_ZSTD_versionString)(__VA_ARGS__))
#define ZSTD_freeDStream(...) \
	(__archive_late_ZSTD_freeDStream != NULL ? \
	(*__archive_late_ZSTD_freeDStream)(__VA_ARGS__) : (size_t)0)
#define ZSTD_freeCStream(...) \
	(__archive_late_ZSTD_freeCStream != NULL ? \
	(*__archive_late_ZSTD_freeCStream)(__VA_ARGS__) : (size_t)0)
#endif

#if defined(HAVE_EXPAT_H)
#include <expat.h>
#define ARCHIVE_LATE_EXPAT(_) \
	_(XML_ParserCreate) _(XML_SetUserData) _(XML_SetElementHandler) \
	_(XML_SetCharacterDataHandler) _(XML_Parse) _(XML_ParserFree) \
	_(XML_ExpatVersion)
#define _(f) extern __typeof__(f) *__archive_late_##f;
ARCHIVE_LATE_EXPAT(_)
#undef _
int __archive_late_expat(struct archive *);
#define XML_ParserCreate(...) ((*__archive_late_XML_ParserCreate)(__VA_ARGS__))
#define XML_SetUserData(...) ((*__archive_late_XML_SetUserData)(__VA_ARGS__))
#define XML_SetElementHandler(...) ((*__archive_late_XML_SetElementHandler)(__VA_ARGS__))
#define XML_SetCharacterDataHandler(...) ((*__archive_late_XML_SetCharacterDataHandler)(__VA_ARGS__))
#define XML_Parse(...) ((*__archive_late_XML_Parse)(__VA_ARGS__))
#define XML_ParserFree(...) ((*__archive_late_XML_ParserFree)(__VA_ARGS__))
#define XML_ExpatVersion(...) ((*__archive_late_XML_ExpatVersion)(__VA_ARGS__))
#endif

#if defined(HAVE_OPENSSL_EVP_H)
#include <openssl/evp.h>
#include <openssl/opensslv.h>
#define ARCHIVE_LATE_CRYPTO(_) \
	_(EVP_DigestInit) _(EVP_DigestUpdate) _(EVP_DigestFinal) \
	_(EVP_MD_CTX_free) _(EVP_md5) _(EVP_ripemd160) _(EVP_sha1) \
	_(EVP_sha256) _(EVP_sha384) _(EVP_sha512) \
	_(PKCS5_PBKDF2_HMAC_SHA1) _(EVP_CIPHER_CTX_free) \
	_(EVP_aes_128_ecb) _(EVP_aes_192_ecb) _(EVP_aes_256_ecb) \
	_(EVP_EncryptInit_ex) _(EVP_EncryptUpdate) _(OPENSSL_cleanse) \
	_(EVP_MAC_CTX_new) _(EVP_MAC_CTX_free) _(EVP_MAC_free) \
	_(EVP_MAC_init) _(EVP_MAC_update) _(EVP_MAC_final) \
	_(EVP_MD_CTX_new) _(EVP_CIPHER_CTX_new) _(EVP_MAC_fetch)
#define _(f) extern __typeof__(f) *__archive_late_##f;
ARCHIVE_LATE_CRYPTO(_)
#undef _
int __archive_late_crypto(struct archive *);
#define EVP_DigestInit(...) ((*__archive_late_EVP_DigestInit)(__VA_ARGS__))
#define EVP_DigestUpdate(...) ((*__archive_late_EVP_DigestUpdate)(__VA_ARGS__))
#define EVP_DigestFinal(...) ((*__archive_late_EVP_DigestFinal)(__VA_ARGS__))
#define EVP_MD_CTX_free(...) ((*__archive_late_EVP_MD_CTX_free)(__VA_ARGS__))
#define EVP_md5(...) ((*__archive_late_EVP_md5)(__VA_ARGS__))
#define EVP_ripemd160(...) ((*__archive_late_EVP_ripemd160)(__VA_ARGS__))
#define EVP_sha1(...) ((*__archive_late_EVP_sha1)(__VA_ARGS__))
#define EVP_sha256(...) ((*__archive_late_EVP_sha256)(__VA_ARGS__))
#define EVP_sha384(...) ((*__archive_late_EVP_sha384)(__VA_ARGS__))
#define EVP_sha512(...) ((*__archive_late_EVP_sha512)(__VA_ARGS__))
#define PKCS5_PBKDF2_HMAC_SHA1(...) ((*__archive_late_PKCS5_PBKDF2_HMAC_SHA1)(__VA_ARGS__))
#define EVP_CIPHER_CTX_free(...) ((*__archive_late_EVP_CIPHER_CTX_free)(__VA_ARGS__))
#define EVP_aes_128_ecb(...) ((*__archive_late_EVP_aes_128_ecb)(__VA_ARGS__))
#define EVP_aes_192_ecb(...) ((*__archive_late_EVP_aes_192_ecb)(__VA_ARGS__))
#define EVP_aes_256_ecb(...) ((*__archive_late_EVP_aes_256_ecb)(__VA_ARGS__))
#define EVP_EncryptInit_ex(...) ((*__archive_late_EVP_EncryptInit_ex)(__VA_ARGS__))
#define EVP_EncryptUpdate(...) ((*__archive_late_EVP_EncryptUpdate)(__VA_ARGS__))
#define OPENSSL_cleanse(...) ((*__archive_late_OPENSSL_cleanse)(__VA_ARGS__))
#define EVP_MAC_CTX_new(...) ((*__archive_late_EVP_MAC_CTX_new)(__VA_ARGS__))
#define EVP_MAC_CTX_free(...) ((*__archive_late_EVP_MAC_CTX_free)(__VA_ARGS__))
#define EVP_MAC_free(...) ((*__archive_late_EVP_MAC_free)(__VA_ARGS__))
#define EVP_MAC_init(...) ((*__archive_late_EVP_MAC_init)(__VA_ARGS__))
#define EVP_MAC_update(...) ((*__archive_late_EVP_MAC_update)(__VA_ARGS__))
#define EVP_MAC_final(...) ((*__archive_late_EVP_MAC_final)(__VA_ARGS__))
/* (These are the first calls of each user: NULL without the library.) */
#define EVP_MD_CTX_new(...) \
	(__archive_late_crypto(NULL) == ARCHIVE_OK ? \
	(*__archive_late_EVP_MD_CTX_new)(__VA_ARGS__) : NULL)
#define EVP_CIPHER_CTX_new(...) \
	(__archive_late_crypto(NULL) == ARCHIVE_OK ? \
	(*__archive_late_EVP_CIPHER_CTX_new)(__VA_ARGS__) : NULL)
#define EVP_MAC_fetch(...) \
	(__archive_late_crypto(NULL) == ARCHIVE_OK ? \
	(*__archive_late_EVP_MAC_fetch)(__VA_ARGS__) : NULL)
#endif

#if ARCHIVE_ACL_LIBACL
#include <sys/acl.h>
#include <acl/libacl.h>
#define ARCHIVE_LATE_ACL(_) \
	_(acl_get_entry) _(acl_get_tag_type) _(acl_get_qualifier) \
	_(acl_get_permset) _(acl_get_perm) _(acl_get_fd) _(acl_get_file) \
	_(acl_free) _(acl_init) _(acl_create_entry) _(acl_set_tag_type) \
	_(acl_set_qualifier) _(acl_clear_perms) _(acl_add_perm) \
	_(acl_set_fd) _(acl_set_file)
#define _(f) extern __typeof__(f) *__archive_late_##f;
ARCHIVE_LATE_ACL(_)
#undef _
int __archive_late_acl(struct archive *);
#define acl_get_entry(...) ((*__archive_late_acl_get_entry)(__VA_ARGS__))
#define acl_get_tag_type(...) ((*__archive_late_acl_get_tag_type)(__VA_ARGS__))
#define acl_get_qualifier(...) ((*__archive_late_acl_get_qualifier)(__VA_ARGS__))
#define acl_get_permset(...) ((*__archive_late_acl_get_permset)(__VA_ARGS__))
#define acl_get_perm(...) ((*__archive_late_acl_get_perm)(__VA_ARGS__))
#define acl_get_fd(...) ((*__archive_late_acl_get_fd)(__VA_ARGS__))
#define acl_get_file(...) ((*__archive_late_acl_get_file)(__VA_ARGS__))
#define acl_free(...) ((*__archive_late_acl_free)(__VA_ARGS__))
#define acl_init(...) ((*__archive_late_acl_init)(__VA_ARGS__))
#define acl_create_entry(...) ((*__archive_late_acl_create_entry)(__VA_ARGS__))
#define acl_set_tag_type(...) ((*__archive_late_acl_set_tag_type)(__VA_ARGS__))
#define acl_set_qualifier(...) ((*__archive_late_acl_set_qualifier)(__VA_ARGS__))
#define acl_clear_perms(...) ((*__archive_late_acl_clear_perms)(__VA_ARGS__))
#define acl_add_perm(...) ((*__archive_late_acl_add_perm)(__VA_ARGS__))
#define acl_set_fd(...) ((*__archive_late_acl_set_fd)(__VA_ARGS__))
#define acl_set_file(...) ((*__archive_late_acl_set_file)(__VA_ARGS__))
#endif

#endif
