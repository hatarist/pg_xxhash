ARG BASE_IMAGE=postgres:19-alpine3.24

## Custom Alpine Postgres docker file with custom extensions
FROM ${BASE_IMAGE} as builder

# The base image ships the complete PostgreSQL install, including the
# server headers and PGXS, and was configured --with-llvm. PGXS then
# also compiles LLVM bitcode for the extension and calls the same
# clang-21 the server was built with, so mirror the official image's
# own LLVM packages here. build-base is the ordinary C toolchain.
# No alpine postgresql-dev is needed: it would install a second,
# different PostgreSQL under /usr that this build never uses.
RUN apk --no-cache add \
    build-base \
    clang21 \
    llvm21-dev

COPY . /xxhash

WORKDIR /xxhash

RUN make && make install

# The final stage below starts from a clean base image and copies
# only the installed PostgreSQL files, so nothing cleaned up here
# could shrink the shipped image.

## Custom Alpine Postgres docker file with our extensions
FROM ${BASE_IMAGE}

## Copy all extensions from the builder stage
COPY --from=builder /usr/local/lib/postgresql/* /usr/local/lib/postgresql/
COPY --from=builder /usr/local/share/postgresql/extension/* /usr/local/share/postgresql/extension/
