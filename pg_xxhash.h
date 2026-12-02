/*
 * pg_xxhash.h
 *    Declarations for the C functions exposed by the xxhash extension.
 */

#ifndef PG_XXHASH_H
#define PG_XXHASH_H

#include "fmgr.h"

Datum pg_xxh32(PG_FUNCTION_ARGS);
Datum pg_xxh32b(PG_FUNCTION_ARGS);
Datum pg_xxh64(PG_FUNCTION_ARGS);
Datum pg_xxh64b(PG_FUNCTION_ARGS);
Datum pg_xxh3_64(PG_FUNCTION_ARGS);
Datum pg_xxh3_64b(PG_FUNCTION_ARGS);
Datum pg_xxh3_128(PG_FUNCTION_ARGS);
Datum pg_xxh3_128b(PG_FUNCTION_ARGS);

Datum pg_xxh3_64_secret(PG_FUNCTION_ARGS);
Datum pg_xxh3_64b_secret(PG_FUNCTION_ARGS);
Datum pg_xxh3_128_secret(PG_FUNCTION_ARGS);
Datum pg_xxh3_128b_secret(PG_FUNCTION_ARGS);

#endif /* PG_XXHASH_H */
