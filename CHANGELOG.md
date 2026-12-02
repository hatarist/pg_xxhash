# Changelog

## 0.1.0

### Added

- XXH32, XXH64, XXH3-64 and XXH3-128 for `text` and `bytea` input.
- Seed arguments for all four variants.
- Custom-secret functions for XXH3-64 and XXH3-128.
- `bytea` output in canonical big-endian form.
- Regression tests for all variants, seeds, secrets, binary input and edge
  cases.
- Upgrade regression test walking the version chain 0.0.1 -> 0.0.2 -> 0.1.0.
- CI matrix for PostgreSQL 14 to 19.

### Changed

- Updated the bundled xxHash implementation to 0.8.4.
- Build with `-O3`.
- Extension version is now `0.1.0`.

### Fixed

- Per-call `malloc` leak in the hexadecimal output functions.
- `xxh3_128b` produced non-canonical bytes on big-endian systems.
- `make installcheck` looked for tests in `test/` instead of `tests/`.
- Removed the GPLv2 `xsum_config.h` helper header from the xxhsum CLI.
- The Docker build used apk package names that no longer exist in the
  current alpine image.
- The docker build context included unrelated local files.

## 0.0.2

### Added

- Increment version to 0.0.2.
- Add Dockerfile to build on postgres:17-alpine container.

### Changed

- Update xxhash to 0.8.3.

## 0.0.1

- Released with xxhash 0.8.1.
