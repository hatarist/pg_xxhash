\set VERBOSITY terse

-- Seed 0 is the default.
SELECT xxh32('foo', 0) = xxh32('foo') AS xxh32_default,
       xxh64('foo', 0) = xxh64('foo') AS xxh64_default,
       xxh3_64('foo', 0) = xxh3_64('foo') AS xxh3_64_default,
       xxh3_128('foo', 0) = xxh3_128('foo') AS xxh3_128_default;

-- A non-zero seed changes the result.
SELECT xxh32('foo', 1) <> xxh32('foo') AS xxh32_seeded,
       xxh64('foo', 42) <> xxh64('foo') AS xxh64_seeded,
       xxh3_64('foo', 42) <> xxh3_64('foo') AS xxh3_64_seeded,
       xxh3_128('foo', 42) <> xxh3_128('foo') AS xxh3_128_seeded;

-- Fixed vectors, cross-checked against the C reference implementation.
SELECT xxh32('foo', 1) AS xxh32_seed1,
       xxh64('foo', 42) AS xxh64_seed42,
       xxh3_64('foo', 42) AS xxh3_64_seed42,
       xxh3_128('foo', 42) AS xxh3_128_seed42;

-- bytea input with a seed.
SELECT encode(xxh32b('foo'::bytea, 1), 'hex') AS xxh32b_seed1,
       encode(xxh64b('foo'::bytea, 42), 'hex') AS xxh64b_seed42,
       encode(xxh3_64b('foo'::bytea, 42), 'hex') AS xxh3_64b_seed42,
       encode(xxh128b('foo'::bytea, 42), 'hex') AS xxh128b_seed42;

-- XXH32 accepts only the unsigned 32-bit range.
SELECT xxh32('foo', -1);
SELECT xxh32('foo', 4294967296);

-- The largest valid seed is still accepted.
SELECT xxh32('foo', 4294967295) AS xxh32_seed_max;

-- XXH64 and XXH3 accept the full bigint range as a 64-bit bit pattern.
SELECT xxh64('foo', -1) <> xxh64('foo', 0) AS xxh64_negative_seed;
