\set VERBOSITY terse

-- Empty input.
SELECT xxh32('') AS xxh32,
       xxh64('') AS xxh64,
       xxh3_64('') AS xxh3_64,
       xxh128('') AS xxh128;

-- NULL input returns NULL (STRICT functions).
SELECT xxh32(NULL) IS NULL AS xxh32_null,
       xxh64(NULL) IS NULL AS xxh64_null,
       xxh3_64(NULL) IS NULL AS xxh3_64_null,
       xxh128(NULL) IS NULL AS xxh128_null;

-- STRICT covers a NULL seed and a NULL secret argument as well.
SELECT xxh32('foo', NULL) IS NULL AS xxh32_null_seed,
       xxh64('foo', NULL) IS NULL AS xxh64_null_seed,
       xxh3_64('foo', NULL) IS NULL AS xxh3_64_null_seed,
       xxh3_128('foo', NULL) IS NULL AS xxh3_128_null_seed,
       xxh3_64_secret('foo', NULL) IS NULL AS xxh3_64_null_secret;

-- A single NUL byte (only representable as bytea).
SELECT xxh3_64(decode('00', 'hex')) AS nul_hash;

-- 1 MiB of input.
SELECT xxh3_64(repeat('a', 1048576)) AS long_hash;
