-- Walk the shipped upgrade scripts end to end: install the oldest
-- published version and step through every ALTER EXTENSION path to
-- the current one. 001_setup already created the extension at the
-- default version, so start over here.
DROP EXTENSION xxhash;

-- 0.0.1 ships only the one-argument text functions.
CREATE EXTENSION xxhash VERSION '0.0.1';
SELECT xxh32('foo') AS v001_xxh32,
       xxh64('foo') AS v001_xxh64;

-- 0.0.2 keeps the same SQL definitions, so this step must simply
-- not break anything.
ALTER EXTENSION xxhash UPDATE TO '0.0.2';
SELECT xxh32('foo') AS v002_xxh32,
       xxh64('foo') AS v002_xxh64;

-- 0.1.0 adds bytea inputs, seed arguments, the b variants and the
-- XXH3 secret functions. All of them must work right after the
-- upgrade, with the same results as a fresh 0.1.0 install.
ALTER EXTENSION xxhash UPDATE TO '0.1.0';
SELECT xxh32('foo') AS upgraded_xxh32,
       xxh32('foo', 1) AS upgraded_xxh32_seed1,
       xxh32('foo'::bytea) AS upgraded_xxh32_bytea,
       xxh3_64_secret('foo', repeat('s', 136)::bytea) AS upgraded_xxh3_64_secret;
SELECT encode(xxh128b('foo', 42), 'hex') AS upgraded_xxh128b_seed42;
