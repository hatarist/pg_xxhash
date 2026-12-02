-- For ASCII data, text and bytea inputs hash the same bytes.
SELECT xxh32('abc'::bytea) = xxh32('abc') AS xxh32_same,
       xxh64('abc'::bytea) = xxh64('abc') AS xxh64_same,
       xxh3_64('abc'::bytea) = xxh3_64('abc') AS xxh3_64_same,
       xxh128('abc'::bytea) = xxh128('abc') AS xxh128_same;

-- Binary input that is not valid UTF-8.
SELECT xxh3_64(decode('00ff10', 'hex')) AS binary_hash,
       encode(xxh3_64b(decode('00ff10', 'hex')), 'hex') AS binary_hash_b;

-- Fixed vectors for ASCII input.
SELECT xxh64('abc') AS xxh64_abc,
       xxh3_64('abc') AS xxh3_64_abc,
       xxh128('abc') AS xxh128_abc;
