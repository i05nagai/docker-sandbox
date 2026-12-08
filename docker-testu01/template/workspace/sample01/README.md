# sample01 — comprehensive generator test

`sample01` runs a chosen TestU01 battery over a table of representative
predefined generators drawn from every generator family in the library
(`ulcg`, `uquad`, `ucubic`, `uinv`, `ulec`, `utaus`, `ugfsr`, `umarsa`,
`ucarry`, `ubrent`, `uxorshift`, `usoft`, `unumrec`, `uweyl`, `uvaria`).

Each generator is instantiated with fixed, valid seeds so the run is
reproducible.

## Build

The `Makefile` links against the libraries installed under the repository's
local `./usr` prefix (created by `docker_run_install.sh`, i.e.
`./configure --prefix=./usr && make && make install`):

```sh
cd usr/sample01
make
```

To link against a different install prefix:

```sh
make PREFIX=/usr/local
```

Manual compile (equivalent to what the Makefile does):

```sh
gcc -O2 -Wall -I../include sample01.c -o sample01 \
    -L../lib -ltestu01 -lprobdist -lmylib -lm
```

## Run

The libraries are shared objects, so set the loader path (the `run` target
does this for you):

```sh
make run                       # SmallCrush over every generator
# or
LD_LIBRARY_PATH=../lib ./sample01
```

## Usage

```
./sample01 [battery] [filter]
```

- **battery** — `smallcrush` (default), `crush`, `bigcrush`, `rabbit`,
  `alphabit`, `blockalphabit`, `pseudodiehard`, `fips`, or `list`.
- **filter** — optional case-sensitive substring; only generators whose name
  contains it are tested.

Examples:

```sh
./sample01                 # SmallCrush on all generators
./sample01 list            # print the generator table and exit
./sample01 crush MT        # Crush on generators whose name contains "MT"
./sample01 rabbit          # Rabbit (bit-level) on all generators
./sample01 bigcrush LCG    # BigCrush on the LCG generators only
```

## A note on running time

`SmallCrush` is fast and is the right starting point. `Crush` and especially
`BigCrush` are very long — running them across the whole table takes a large
amount of CPU time. Use the `filter` argument to narrow the set, or test one
family at a time.

The bit-level batteries (`rabbit`, `alphabit`, `blockalphabit`) consume a
fixed number of bits per generator, controlled by the `BITS_NB` constant in
`sample01.c` (8 Mbits by default).


## Generatros

┌───────────┬─────────────────────────────────────────────────┐
│  Family   │                   Generators                    │
├───────────┼─────────────────────────────────────────────────┤
│ ulcg      │ LCG-MINSTD-16807, LCG-Fishman                   │
├───────────┼─────────────────────────────────────────────────┤
│ uquad     │ Quadratic                                       │
├───────────┼─────────────────────────────────────────────────┤
│ ucubic    │ Cubic1                                          │
├───────────┼─────────────────────────────────────────────────┤
│ uinv      │ InvExpl                                         │
├───────────┼─────────────────────────────────────────────────┤
│ ulec      │ MRG32k3a, CombLec88, LFSR113, CLCG4             │
├───────────┼─────────────────────────────────────────────────┤
│ utaus     │ Taus-31-3-12, Taus-28-7-14                      │
├───────────┼─────────────────────────────────────────────────┤
│ ugfsr     │ MT19937, Kirkpatrick-Stoll, Ripley90, Fushimi90 │
├───────────┼─────────────────────────────────────────────────┤
│ umarsa    │ KISS99, RANMAR, MWC97R, SHR3-99, SuperDuper73   │
├───────────┼─────────────────────────────────────────────────┤
│ ucarry    │ RANLUX                                          │
├───────────┼─────────────────────────────────────────────────┤
│ ubrent    │ Brent-Xor4096i                                  │
├───────────┼─────────────────────────────────────────────────┤
│ uxorshift │ Xorshift7, Xorshift13                           │
├───────────┼─────────────────────────────────────────────────┤
│ usoft     │ Java48, VisualBasic, Excel2003, UnixRandom      │
├───────────┼─────────────────────────────────────────────────┤
│ unumrec   │ Ran0, Ran1, Ran2                                │
├───────────┼─────────────────────────────────────────────────┤
│ uweyl     │ Weyl, NestedWeyl                                │
├───────────┼─────────────────────────────────────────────────┤
│ uvaria    │ RanrotB                                         │
└───────────┴─────────────────────────────────────────────────┘


