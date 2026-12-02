-- Basic vectors from the project README.
SELECT xxh32('https://example.com') AS xxh32,
       xxh64('https://example.com') AS xxh64,
       xxh3_64('https://example.com') AS xxh3_64,
       xxh128('https://example.com') AS xxh128;

-- xxh128 is an alias for xxh3_128.
SELECT xxh128('abc') = xxh3_128('abc') AS alias_same;
