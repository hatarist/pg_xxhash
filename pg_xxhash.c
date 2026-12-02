/*
 * pg_xxhash.c
 *    xxHash functions for PostgreSQL.
 *
 * Copyright (c) 2021-2022 Igor Hatarist
 *
 * The bundled xxHash implementation (xxhash.h) is BSD-2-Clause.
 * See the license header in xxhash.h.
 */

#include "postgres.h"

#include <stdint.h>
#include <string.h>

#include "fmgr.h"

/* varatt.h was split out of postgres.h in PostgreSQL 16. */
#if PG_VERSION_NUM >= 160000
#include "varatt.h"
#endif

/* Bundle the whole xxHash implementation into this file so the
 * extension needs no external libxxhash at runtime. */
#define XXH_INLINE_ALL
#include "xxhash.h"

PG_MODULE_MAGIC;


/*
 * Return the payload of argument `argno` as raw bytes.
 *
 * Both text and bytea use the varlena representation, so one helper serves
 * all SQL overloads. Hashing a text value hashes its bytes in the server
 * encoding; hashing a bytea value hashes the binary value unchanged.
 */
static const void *
pg_xxh_data(FunctionCallInfo fcinfo, int argno, size_t *len)
{
    struct varlena *value = PG_GETARG_VARLENA_PP(argno);

    *len = (size_t) VARSIZE_ANY_EXHDR(value);
    return VARDATA_ANY(value);
}

static uint32_t
pg_xxh_seed32(FunctionCallInfo fcinfo, int argno)
{
    int64 seed = PG_GETARG_INT64(argno);

    if (seed < 0 || seed > (int64) UINT32_MAX)
        ereport(ERROR,
                (errcode(ERRCODE_NUMERIC_VALUE_OUT_OF_RANGE),
                 errmsg("xxh32 seed must be between 0 and %u",
                        (unsigned) UINT32_MAX)));
    return (uint32_t) seed;
}

static uint64_t
pg_xxh_seed64(FunctionCallInfo fcinfo, int argno)
{
    return (uint64_t) PG_GETARG_INT64(argno);
}

static const void *
pg_xxh_secret(FunctionCallInfo fcinfo, int argno, size_t *len)
{
    const void *secret = pg_xxh_data(fcinfo, argno, len);

    if (*len < XXH3_SECRET_SIZE_MIN)
        ereport(ERROR,
                (errcode(ERRCODE_INVALID_PARAMETER_VALUE),
                 errmsg("xxhash secret must be at least %d bytes",
                        XXH3_SECRET_SIZE_MIN)));
    return secret;
}

static text *
pg_xxh_hex(const unsigned char *digest, size_t digest_len)
{
    static const char hex[] = "0123456789abcdef";
    text *result;
    char *out;
    size_t i;

    result = (text *) palloc(VARHDRSZ + digest_len * 2);
    SET_VARSIZE(result, VARHDRSZ + digest_len * 2);
    out = VARDATA(result);

    for (i = 0; i < digest_len; i++)
    {
        out[i * 2] = hex[digest[i] >> 4];
        out[i * 2 + 1] = hex[digest[i] & 0x0f];
    }
    return result;
}

static bytea *
pg_xxh_bytea(const unsigned char *digest, size_t digest_len)
{
    bytea *result = (bytea *) palloc(VARHDRSZ + digest_len);

    SET_VARSIZE(result, VARHDRSZ + digest_len);
    memcpy(VARDATA(result), digest, digest_len);
    return result;
}


/* XXH32 */

PG_FUNCTION_INFO_V1(pg_xxh32);

Datum
pg_xxh32(PG_FUNCTION_ARGS)
{
    const void *data;
    size_t len;
    uint32_t seed = 0;
    XXH32_hash_t hash;
    XXH32_canonical_t canonical;

    data = pg_xxh_data(fcinfo, 0, &len);
    if (PG_NARGS() > 1)
        seed = pg_xxh_seed32(fcinfo, 1);

    hash = XXH32(data, len, seed);
    XXH32_canonicalFromHash(&canonical, hash);
    PG_RETURN_VARCHAR_P(pg_xxh_hex(canonical.digest,
                                   sizeof(canonical.digest)));
}

PG_FUNCTION_INFO_V1(pg_xxh32b);

Datum
pg_xxh32b(PG_FUNCTION_ARGS)
{
    const void *data;
    size_t len;
    uint32_t seed = 0;
    XXH32_hash_t hash;
    XXH32_canonical_t canonical;

    data = pg_xxh_data(fcinfo, 0, &len);
    if (PG_NARGS() > 1)
        seed = pg_xxh_seed32(fcinfo, 1);

    hash = XXH32(data, len, seed);
    XXH32_canonicalFromHash(&canonical, hash);
    PG_RETURN_BYTEA_P(pg_xxh_bytea(canonical.digest,
                                   sizeof(canonical.digest)));
}


/* XXH64 */

PG_FUNCTION_INFO_V1(pg_xxh64);

Datum
pg_xxh64(PG_FUNCTION_ARGS)
{
    const void *data;
    size_t len;
    uint64_t seed = 0;
    XXH64_hash_t hash;
    XXH64_canonical_t canonical;

    data = pg_xxh_data(fcinfo, 0, &len);
    if (PG_NARGS() > 1)
        seed = pg_xxh_seed64(fcinfo, 1);

    hash = XXH64(data, len, seed);
    XXH64_canonicalFromHash(&canonical, hash);
    PG_RETURN_VARCHAR_P(pg_xxh_hex(canonical.digest,
                                   sizeof(canonical.digest)));
}

PG_FUNCTION_INFO_V1(pg_xxh64b);

Datum
pg_xxh64b(PG_FUNCTION_ARGS)
{
    const void *data;
    size_t len;
    uint64_t seed = 0;
    XXH64_hash_t hash;
    XXH64_canonical_t canonical;

    data = pg_xxh_data(fcinfo, 0, &len);
    if (PG_NARGS() > 1)
        seed = pg_xxh_seed64(fcinfo, 1);

    hash = XXH64(data, len, seed);
    XXH64_canonicalFromHash(&canonical, hash);
    PG_RETURN_BYTEA_P(pg_xxh_bytea(canonical.digest,
                                   sizeof(canonical.digest)));
}


/* XXH3-64 */

PG_FUNCTION_INFO_V1(pg_xxh3_64);

Datum
pg_xxh3_64(PG_FUNCTION_ARGS)
{
    const void *data;
    size_t len;
    uint64_t seed = 0;
    XXH64_hash_t hash;
    XXH64_canonical_t canonical;

    data = pg_xxh_data(fcinfo, 0, &len);
    if (PG_NARGS() > 1)
        seed = pg_xxh_seed64(fcinfo, 1);

    hash = XXH3_64bits_withSeed(data, len, seed);
    XXH64_canonicalFromHash(&canonical, hash);
    PG_RETURN_VARCHAR_P(pg_xxh_hex(canonical.digest,
                                   sizeof(canonical.digest)));
}

PG_FUNCTION_INFO_V1(pg_xxh3_64b);

Datum
pg_xxh3_64b(PG_FUNCTION_ARGS)
{
    const void *data;
    size_t len;
    uint64_t seed = 0;
    XXH64_hash_t hash;
    XXH64_canonical_t canonical;

    data = pg_xxh_data(fcinfo, 0, &len);
    if (PG_NARGS() > 1)
        seed = pg_xxh_seed64(fcinfo, 1);

    hash = XXH3_64bits_withSeed(data, len, seed);
    XXH64_canonicalFromHash(&canonical, hash);
    PG_RETURN_BYTEA_P(pg_xxh_bytea(canonical.digest,
                                   sizeof(canonical.digest)));
}


/* XXH3-128 */

PG_FUNCTION_INFO_V1(pg_xxh3_128);

Datum
pg_xxh3_128(PG_FUNCTION_ARGS)
{
    const void *data;
    size_t len;
    uint64_t seed = 0;
    XXH128_hash_t hash;
    XXH128_canonical_t canonical;

    data = pg_xxh_data(fcinfo, 0, &len);
    if (PG_NARGS() > 1)
        seed = pg_xxh_seed64(fcinfo, 1);

    hash = XXH3_128bits_withSeed(data, len, seed);
    XXH128_canonicalFromHash(&canonical, hash);
    PG_RETURN_VARCHAR_P(pg_xxh_hex(canonical.digest,
                                   sizeof(canonical.digest)));
}

PG_FUNCTION_INFO_V1(pg_xxh3_128b);

Datum
pg_xxh3_128b(PG_FUNCTION_ARGS)
{
    const void *data;
    size_t len;
    uint64_t seed = 0;
    XXH128_hash_t hash;
    XXH128_canonical_t canonical;

    data = pg_xxh_data(fcinfo, 0, &len);
    if (PG_NARGS() > 1)
        seed = pg_xxh_seed64(fcinfo, 1);

    hash = XXH3_128bits_withSeed(data, len, seed);
    XXH128_canonicalFromHash(&canonical, hash);
    PG_RETURN_BYTEA_P(pg_xxh_bytea(canonical.digest,
                                   sizeof(canonical.digest)));
}


/* XXH3 with a custom secret */

PG_FUNCTION_INFO_V1(pg_xxh3_64_secret);

Datum
pg_xxh3_64_secret(PG_FUNCTION_ARGS)
{
    const void *data;
    const void *secret;
    size_t len;
    size_t secret_len;
    XXH64_hash_t hash;
    XXH64_canonical_t canonical;

    data = pg_xxh_data(fcinfo, 0, &len);
    secret = pg_xxh_secret(fcinfo, 1, &secret_len);

    hash = XXH3_64bits_withSecret(data, len, secret, secret_len);
    XXH64_canonicalFromHash(&canonical, hash);
    PG_RETURN_VARCHAR_P(pg_xxh_hex(canonical.digest,
                                   sizeof(canonical.digest)));
}

PG_FUNCTION_INFO_V1(pg_xxh3_64b_secret);

Datum
pg_xxh3_64b_secret(PG_FUNCTION_ARGS)
{
    const void *data;
    const void *secret;
    size_t len;
    size_t secret_len;
    XXH64_hash_t hash;
    XXH64_canonical_t canonical;

    data = pg_xxh_data(fcinfo, 0, &len);
    secret = pg_xxh_secret(fcinfo, 1, &secret_len);

    hash = XXH3_64bits_withSecret(data, len, secret, secret_len);
    XXH64_canonicalFromHash(&canonical, hash);
    PG_RETURN_BYTEA_P(pg_xxh_bytea(canonical.digest,
                                   sizeof(canonical.digest)));
}

PG_FUNCTION_INFO_V1(pg_xxh3_128_secret);

Datum
pg_xxh3_128_secret(PG_FUNCTION_ARGS)
{
    const void *data;
    const void *secret;
    size_t len;
    size_t secret_len;
    XXH128_hash_t hash;
    XXH128_canonical_t canonical;

    data = pg_xxh_data(fcinfo, 0, &len);
    secret = pg_xxh_secret(fcinfo, 1, &secret_len);

    hash = XXH3_128bits_withSecret(data, len, secret, secret_len);
    XXH128_canonicalFromHash(&canonical, hash);
    PG_RETURN_VARCHAR_P(pg_xxh_hex(canonical.digest,
                                   sizeof(canonical.digest)));
}

PG_FUNCTION_INFO_V1(pg_xxh3_128b_secret);

Datum
pg_xxh3_128b_secret(PG_FUNCTION_ARGS)
{
    const void *data;
    const void *secret;
    size_t len;
    size_t secret_len;
    XXH128_hash_t hash;
    XXH128_canonical_t canonical;

    data = pg_xxh_data(fcinfo, 0, &len);
    secret = pg_xxh_secret(fcinfo, 1, &secret_len);

    hash = XXH3_128bits_withSecret(data, len, secret, secret_len);
    XXH128_canonicalFromHash(&canonical, hash);
    PG_RETURN_BYTEA_P(pg_xxh_bytea(canonical.digest,
                                   sizeof(canonical.digest)));
}
