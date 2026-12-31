// Switchgram host preview — mbedtls 2.x names on an mbedtls 3.x host.
//
// devkitPro's portlibs ship mbedtls 2.x, where the hash entry points carry a
// `_ret` suffix; 3.x dropped the suffix and kept the signatures. Force-included
// (-include) so the sources compile unchanged against host mbedtls.
#pragma once

#if defined(_WIN32)
#include <ctime>
#include <cstdlib>
#include <direct.h>

// MSVC and MinGW expose the thread-safe CRT form with the arguments reversed.
inline std::tm* localtime_r(const std::time_t* value, std::tm* result) {
    return localtime_s(result, value) == 0 ? result : nullptr;
}

// These Switch-only paths are never entered by the offline preview. Keep their
// platform calls type-correct so the shared UI sources can still be compiled.
#define mkdir(path, mode) _mkdir(path)
inline void* memalign(std::size_t, std::size_t size) {
    return std::malloc(size);
}
#endif

#if __has_include(<mbedtls/build_info.h>)
#include <mbedtls/build_info.h>
#endif

#if defined(MBEDTLS_VERSION_MAJOR) && MBEDTLS_VERSION_MAJOR >= 3
#define mbedtls_md5_starts_ret mbedtls_md5_starts
#define mbedtls_md5_update_ret mbedtls_md5_update
#define mbedtls_md5_finish_ret mbedtls_md5_finish
#define mbedtls_md5_ret mbedtls_md5
#define mbedtls_sha1_starts_ret mbedtls_sha1_starts
#define mbedtls_sha1_update_ret mbedtls_sha1_update
#define mbedtls_sha1_finish_ret mbedtls_sha1_finish
#define mbedtls_sha1_ret mbedtls_sha1
#define mbedtls_sha256_starts_ret mbedtls_sha256_starts
#define mbedtls_sha256_update_ret mbedtls_sha256_update
#define mbedtls_sha256_finish_ret mbedtls_sha256_finish
#define mbedtls_sha256_ret mbedtls_sha256
#endif
