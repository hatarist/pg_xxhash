# pg_xxhash

xxHash functions for PostgreSQL.

This extension bundles the reference implementation of
[xxHash](https://github.com/Cyan4973/xxHash) 0.8.4 and exposes all four stable
variants:

- XXH32 (32-bit)
- XXH64 (64-bit)
- XXH3-64 (64-bit)
- XXH3-128 (128-bit, also available as `xxh128`)

xxHash is a non-cryptographic hash. Do not use it for signatures, password
storage, or any purpose that requires resistance to attacks.

## Supported PostgreSQL versions

PostgreSQL 14 to 19. The CI matrix builds every version and runs
the full regression suite on each push.

## Functions

Every function is `IMMUTABLE STRICT PARALLEL SAFE`.

| Function | Result |
| --- | --- |
| `xxh32(text)` / `xxh32(bytea)` | 8 hex characters |
| `xxh32(text, bigint)` / `xxh32(bytea, bigint)` | seeded, 8 hex characters |
| `xxh32b(text)` / `xxh32b(bytea)` | 4-byte `bytea` |
| `xxh32b(text, bigint)` / `xxh32b(bytea, bigint)` | seeded, 4-byte `bytea` |
| `xxh64(text)` / `xxh64(bytea)` | 16 hex characters |
| `xxh64(text, bigint)` / `xxh64(bytea, bigint)` | seeded, 16 hex characters |
| `xxh64b(text)` / `xxh64b(bytea)` | 8-byte `bytea` |
| `xxh64b(text, bigint)` / `xxh64b(bytea, bigint)` | seeded, 8-byte `bytea` |
| `xxh3_64(text)` / `xxh3_64(bytea)` | 16 hex characters |
| `xxh3_64(text, bigint)` / `xxh3_64(bytea, bigint)` | seeded, 16 hex characters |
| `xxh3_64b(text)` / `xxh3_64b(bytea)` | 8-byte `bytea` |
| `xxh3_64b(text, bigint)` / `xxh3_64b(bytea, bigint)` | seeded, 8-byte `bytea` |
| `xxh3_128(text)` / `xxh3_128(bytea)` | 32 hex characters |
| `xxh3_128(text, bigint)` / `xxh3_128(bytea, bigint)` | seeded, 32 hex characters |
| `xxh3_128b(text)` / `xxh3_128b(bytea)` | 16-byte `bytea` |
| `xxh3_128b(text, bigint)` / `xxh3_128b(bytea, bigint)` | seeded, 16-byte `bytea` |
| `xxh128(...)` / `xxh128b(...)` | aliases for `xxh3_128(...)` / `xxh3_128b(...)` |
| `xxh3_64_secret(text, bytea)` / `xxh3_64_secret(bytea, bytea)` | 16 hex characters |
| `xxh3_64b_secret(text, bytea)` / `xxh3_64b_secret(bytea, bytea)` | 8-byte `bytea` |
| `xxh3_128_secret(text, bytea)` / `xxh3_128_secret(bytea, bytea)` | 32 hex characters |
| `xxh3_128b_secret(text, bytea)` / `xxh3_128b_secret(bytea, bytea)` | 16-byte `bytea` |

### Seeds

- XXH32 accepts a seed from 0 to 4294967295. Other values raise an error.
- XXH64 and XXH3 accept any `bigint`. Negative values are interpreted as the
  two's-complement 64-bit seed.

The one-argument forms are equivalent to a seed of 0.

### Secrets

XXH3 supports a caller-supplied secret. The secret must be at least 136 bytes;
shorter secrets raise an error. A secret changes the result and is independent
of the seed.

### Output format

- The functions without a `b` suffix return lowercase hexadecimal text of the
  canonical big-endian digest.
- The functions with a `b` suffix return the canonical big-endian digest as
  `bytea`. The result is identical on little-endian and big-endian systems.
- Text input is hashed as its bytes in the server encoding. `bytea` input is
  hashed unchanged, so binary data and embedded NUL bytes work.

## Examples

```sql
CREATE EXTENSION xxhash;

SELECT xxh32('https://example.com');
-- ba15a4a8

SELECT xxh64('https://example.com');
-- b131752760b48654

SELECT xxh3_64('https://example.com');
-- 9398cc7c078760e6

SELECT xxh128('https://example.com');
-- 4879d6aa9d88e9c7a169c008892d4829

SELECT xxh3_64('foo', 42);
-- d33da54e20ebf99e

SELECT xxh3_64_secret('foo', repeat('s', 136)::bytea);
-- 895f8cdf93069890

SELECT encode(xxh3_64b(decode('00ff10', 'hex')), 'hex');
-- a4379406eab41d2f
```

## Build and test

The Makefile only sets variables and then includes PGXS,
PostgreSQL's extension build system: every target below comes from
there, and `make` picks the `pg_config` found first in `PATH`. You
therefore need a PostgreSQL installation with the server headers and
PGXS; on Debian and Ubuntu install `postgresql-server-dev-<major>`
from the PGDG apt repository first (for example
`postgresql-server-dev-19`). `make installcheck` additionally needs
a running local PostgreSQL server.

```sh
make
sudo make install
make installcheck
```

Use `PG_CONFIG` to select a specific PostgreSQL installation:

```sh
make PG_CONFIG=/usr/lib/postgresql/19/bin/pg_config
```

## Docker

- `Dockerfile` builds this repository against `postgres:19-alpine3.24`
  and installs the extension into the image. The base tag is pinned
  on purpose: the builder installs the LLVM 21 packages the image's
  PostgreSQL was built with, and those names change with the Alpine
  release. Keep to an alpine3.24-based variant when overriding
  `--build-arg BASE_IMAGE=...`.

## Performance notes

- The extension is compiled with `-O3`.
- `-march=native` is deliberately not used. It makes the binary
  non-portable and can slow XXH64 down significantly with Clang.
- `XXH_INLINE_ALL` is used, so the implementation is inlined into the
  extension and no external `libxxhash` is required. On x86_64 this selects
  SSE2. The reference implementation's runtime AVX2/AVX-512 dispatch is not
  enabled by default; it trades small-input latency for large-input
  throughput.
- If every target CPU supports AVX2, adding `-mavx2` to `PG_CFLAGS` enables
  the AVX2 code path. Do not ship such a binary to mixed or older hardware.

## License

- The extension code is MIT-licensed. See `LICENSE`.
- The bundled `xxhash.h` is BSD-2-Clause. See the license header in the file.
- The GPLv2 `xsum_config.h` from the `xxhsum` command-line tool is not bundled.

## Version history

- `0.1.0`: all four variants for `text` and `bytea`, seed support, XXH3
  secret support, canonical `bytea` output, fixed per-call memory leak,
  fixed regression test path, PostgreSQL 19 support, removed the GPLv2
  helper header.
- `0.0.2`: updated bundled xxHash to 0.8.3, added a PostgreSQL 17 container.
- `0.0.1`: initial release with xxHash 0.8.1.
