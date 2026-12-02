MODULE_big = xxhash
OBJS = pg_xxhash.o

EXTENSION = xxhash
DATA = xxhash--0.0.1.sql xxhash--0.0.2.sql xxhash--0.0.1--0.0.2.sql \
       xxhash--0.1.0.sql xxhash--0.0.2--0.1.0.sql

REGRESS = 001_setup 002_xxhash 002_xxhashb 003_seed 004_bytea 005_secret 006_edge 007_upgrade
REGRESS_OPTS = --inputdir=tests

# The reference implementation is compiled with -O3. Do not add -march=native:
# it makes the binary non-portable and slows XXH64 down with Clang.
PG_CFLAGS += -O3

PG_CONFIG = pg_config
PGXS := $(shell $(PG_CONFIG) --pgxs)
include $(PGXS)
