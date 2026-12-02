\set VERBOSITY terse

-- 136 bytes is the minimum secret size.
SELECT xxh3_64_secret('foo', repeat('s', 136)::bytea) AS secret64,
       xxh3_128_secret('foo', repeat('s', 136)::bytea) AS secret128;

SELECT encode(xxh3_64b_secret('foo', repeat('s', 136)::bytea), 'hex') AS secret64b,
       encode(xxh3_128b_secret('foo', repeat('s', 136)::bytea), 'hex') AS secret128b;

-- A different secret changes the result. Change the first byte: two
-- uniform secrets (all 's' vs all 't') cancel out in the short-input XOR.
SELECT xxh3_64_secret('foo', repeat('s', 136)::bytea) <>
       xxh3_64_secret('foo', ('t' || repeat('s', 135))::bytea) AS secret_changes;

-- text and bytea inputs produce the same result.
SELECT xxh3_64_secret('foo'::bytea, repeat('s', 136)::bytea) =
       xxh3_64_secret('foo', repeat('s', 136)::bytea) AS secret_bytea_same;

-- A secret shorter than 136 bytes is rejected.
SELECT xxh3_64_secret('foo', repeat('s', 135)::bytea);
