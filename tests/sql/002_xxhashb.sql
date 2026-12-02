SELECT encode(xxh32b('https://example.com'), 'hex') AS xxh32b,
       encode(xxh64b('https://example.com'), 'hex') AS xxh64b,
       encode(xxh3_64b('https://example.com'), 'hex') AS xxh3_64b,
       encode(xxh128b('https://example.com'), 'hex') AS xxh128b;

-- The canonical bytea output matches the hexadecimal text output.
SELECT encode(xxh32b('foo'), 'hex') = xxh32('foo') AS canonical32,
       encode(xxh64b('foo'), 'hex') = xxh64('foo') AS canonical64,
       encode(xxh3_64b('foo'), 'hex') = xxh3_64('foo') AS canonical3_64,
       encode(xxh128b('foo'), 'hex') = xxh128('foo') AS canonical128;
