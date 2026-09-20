/*
 * sample01.c
 *
 * Comprehensive statistical testing of the random number generators
 * predefined in the TestU01 library.
 *
 * This program builds a table of representative generators taken from every
 * generator family shipped with TestU01 (ulcg, uquad, ucubic, uinv, umrg/ulec,
 * utaus, ugfsr, umarsa, ucarry, ubrent, uxorshift, usoft, unumrec, uweyl and
 * uvaria) and runs a chosen test battery on each of them.
 *
 * Usage:
 *     ./sample01 [battery] [filter]
 *
 *     battery  one of:
 *                  smallcrush   (default)  -- fast screening battery
 *                  crush                   -- large battery
 *                  bigcrush                -- very large battery
 *                  rabbit                  -- bit-level battery
 *                  alphabit                -- bit-level battery
 *                  blockalphabit           -- bit-level battery
 *                  pseudodiehard           -- DIEHARD-style battery
 *                  fips                     -- FIPS 140-2 battery
 *              or:
 *                  list                    -- only print the generator table
 *
 *     filter   optional case-sensitive substring; only generators whose name
 *              contains it are tested (e.g. "LCG", "MT", "KISS").
 *
 * Examples:
 *     ./sample01                     # SmallCrush on every generator
 *     ./sample01 crush MT            # Crush on generators whose name has "MT"
 *     ./sample01 rabbit              # Rabbit on every generator
 *     ./sample01 list                # just show what would be tested
 *
 * Note: Crush and especially BigCrush are very long. Running them over the
 * whole table takes a considerable amount of CPU time; use a filter to narrow
 * the set, or start with the default SmallCrush.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "unif01.h"
#include "bbattery.h"

#include "ulcg.h"
#include "uquad.h"
#include "ucubic.h"
#include "uinv.h"
#include "ulec.h"
#include "utaus.h"
#include "ugfsr.h"
#include "umarsa.h"
#include "ucarry.h"
#include "ubrent.h"
#include "uxorshift.h"
#include "usoft.h"
#include "unumrec.h"
#include "uweyl.h"
#include "uvaria.h"

/* Number of bits used by the bit-level batteries (Rabbit, Alphabit, ...). */
#define BITS_NB (1024.0 * 1024.0 * 8.0)   /* 8 Mbits */

typedef unif01_Gen *(*CreateFn) (void);
typedef void (*DeleteFn) (unif01_Gen *);

typedef struct {
   const char *name;      /* human-readable label                    */
   const char *family;    /* generator family / source module        */
   CreateFn    create;    /* builds the generator with fixed seeds   */
   DeleteFn    del;        /* matching destructor for that generator  */
} GenEntry;

/*=========================================================================
 * Generator factories.
 *
 * Each factory instantiates one predefined generator with fixed, valid
 * parameters/seeds so that the run is reproducible.  The parameters are the
 * canonical ones documented in the TestU01 guide and examples.
 *=======================================================================*/

/* --- Linear congruential generators (ulcg) --- */

static unif01_Gen *mk_lcg_minstd (void)
{  /* The classic "MINSTD" multiplicative LCG (Park & Miller). */
   return ulcg_CreateLCG (2147483647L, 16807L, 0L, 12345L);
}

static unif01_Gen *mk_lcg_fishman (void)
{  /* Fishman & Moore multiplier for modulus 2^31 - 1. */
   return ulcg_CreateLCG (2147483647L, 397204094L, 0L, 12345L);
}

/* --- Quadratic congruential generator (uquad) --- */

static unif01_Gen *mk_quadratic (void)
{
   return uquad_CreateQuadratic (2147483647L, 1L, 1L, 0L, 12345L);
}

/* --- Cubic congruential generator (ucubic) --- */

static unif01_Gen *mk_cubic1 (void)
{
   return ucubic_CreateCubic1 (2147483647L, 65539L, 12345L);
}

/* --- Explicit inversive generator (uinv) --- */

static unif01_Gen *mk_inv_expl (void)
{
   return uinv_CreateInvExpl (2147483647L, 16807L, 1L);
}

/* --- Combined MRG / linear generators (ulec) --- */

static unif01_Gen *mk_mrg32k3a (void)
{
   return ulec_CreateMRG32k3a (123.0, 123.0, 123.0, 123.0, 123.0, 123.0);
}

static unif01_Gen *mk_comblec88 (void)
{  /* L'Ecuyer's 1988 combined LCG. */
   return ulec_CreateCombLec88 (12345L, 67890L);
}

static unif01_Gen *mk_lfsr113 (void)
{
   return ulec_Createlfsr113 (12345L, 12345L, 12345L, 12345L);
}

static unif01_Gen *mk_clcg4 (void)
{
   return ulec_CreateCLCG4 (11111L, 22222L, 33333L, 44444L);
}

/* --- Tausworthe / LFSR generators (utaus) --- */

static unif01_Gen *mk_taus_31 (void)
{
   return utaus_CreateTaus (31, 3, 12, 12345);
}

static unif01_Gen *mk_taus_28 (void)
{
   return utaus_CreateTaus (28, 7, 14, 12345);
}

/* --- GFSR / twisted GFSR generators (ugfsr) --- */

static unif01_Gen *mk_mt19937 (void)
{  /* The Mersenne Twister MT19937. */
   return ugfsr_CreateMT19937_98 (12345UL);
}

static unif01_Gen *mk_kirk81 (void)
{
   return ugfsr_CreateKirk81 (12345L);
}

static unif01_Gen *mk_ripley90 (void)
{
   return ugfsr_CreateRipley90 (12345L);
}

static unif01_Gen *mk_fushimi90 (void)
{
   return ugfsr_CreateFushimi90 (12345);
}

/* --- Marsaglia's generators (umarsa) --- */

static unif01_Gen *mk_kiss99 (void)
{
   return umarsa_CreateKISS99 (12345U, 6789U, 9876U, 54321U);
}

static unif01_Gen *mk_ranmar (void)
{
   return umarsa_CreateRANMAR (12, 34, 56, 78);
}

static unif01_Gen *mk_mwc97r (void)
{
   return umarsa_CreateMWC97R (12345U, 67890U);
}

static unif01_Gen *mk_shr3 (void)
{
   return umarsa_Create3SHR99 (12345U);
}

static unif01_Gen *mk_supdup73 (void)
{
   return umarsa_CreateSupDup73 (12345U, 67890U);
}

/* --- RANLUX (ucarry) --- */

static unif01_Gen *mk_ranlux (void)
{  /* Luxury level 223. */
   return ucarry_CreateRanlux (223U, 12345L);
}

/* --- Brent's xorgen (ubrent) --- */

static unif01_Gen *mk_xor4096i (void)
{
   return ubrent_CreateXor4096i (12345UL);
}

/* --- Xorshift generators (uxorshift) --- */

static unif01_Gen *mk_xorshift7 (void)
{
   static unsigned int S[8] =
      {123456789U, 362436069U, 521288629U, 88675123U,
       5783321U, 6615241U, 7654321U, 987654321U};
   return uxorshift_CreateXorshift7 (S);
}

static unif01_Gen *mk_xorshift13 (void)
{
   static unsigned int S[8] =
      {123456789U, 362436069U, 521288629U, 88675123U,
       5783321U, 6615241U, 7654321U, 987654321U};
   return uxorshift_CreateXorshift13 (S);
}

/* --- Generators from widely used software (usoft) --- */

#ifdef USE_LONGLONG
static unif01_Gen *mk_java48 (void)
{
   return usoft_CreateJava48 (1234567, 1);
}
#endif

static unif01_Gen *mk_visualbasic (void)
{
   return usoft_CreateVisualBasic (12345UL);
}

static unif01_Gen *mk_excel2003 (void)
{
   return usoft_CreateExcel2003 (100, 200, 300);
}

#ifdef HAVE_RANDOM
static unif01_Gen *mk_unixrandom (void)
{  /* Argument is the initstate() state-array size (8/32/64/128/256), not a
      seed; the seed is fixed internally in the library. */
   return usoft_CreateUnixRandom (128U);
}
#endif

/* --- Numerical Recipes generators (unumrec) --- */

static unif01_Gen *mk_ran0 (void)
{
   return unumrec_CreateRan0 (12345L);
}

static unif01_Gen *mk_ran1 (void)
{
   return unumrec_CreateRan1 (12345L);
}

static unif01_Gen *mk_ran2 (void)
{
   return unumrec_CreateRan2 (12345L);
}

/* --- Weyl sequences (uweyl) --- */

static const double GOLDEN = 0.6180339887498949; /* (sqrt(5) - 1) / 2 */

static unif01_Gen *mk_weyl (void)
{
   return uweyl_CreateWeyl (GOLDEN, 12345L);
}

static unif01_Gen *mk_nweyl (void)
{
   return uweyl_CreateNWeyl (GOLDEN, 12345L);
}

/* --- Miscellaneous generators (uvaria) --- */

static unif01_Gen *mk_ranrotb (void)
{
   return uvaria_CreateRanrotB (12345U);
}

/*=========================================================================
 * The generator table.
 *=======================================================================*/

static const GenEntry GENERATORS[] = {
   {"LCG-MINSTD-16807",   "ulcg",      mk_lcg_minstd,  ulcg_DeleteGen},
   {"LCG-Fishman",        "ulcg",      mk_lcg_fishman, ulcg_DeleteGen},
   {"Quadratic",          "uquad",     mk_quadratic,   uquad_DeleteGen},
   {"Cubic1",             "ucubic",    mk_cubic1,      ucubic_DeleteGen},
   {"InvExpl",            "uinv",      mk_inv_expl,    uinv_DeleteGen},

   {"MRG32k3a",           "ulec",      mk_mrg32k3a,    ulec_DeleteGen},
   {"CombLec88",          "ulec",      mk_comblec88,   ulec_DeleteGen},
   {"LFSR113",            "ulec",      mk_lfsr113,     ulec_DeleteGen},
   {"CLCG4",              "ulec",      mk_clcg4,       ulec_DeleteGen},

   {"Taus-31-3-12",       "utaus",     mk_taus_31,     utaus_DeleteGen},
   {"Taus-28-7-14",       "utaus",     mk_taus_28,     utaus_DeleteGen},

   {"MT19937",            "ugfsr",     mk_mt19937,     ugfsr_DeleteGen},
   {"Kirkpatrick-Stoll",  "ugfsr",     mk_kirk81,      ugfsr_DeleteGen},
   {"Ripley90",           "ugfsr",     mk_ripley90,    ugfsr_DeleteGen},
   {"Fushimi90",          "ugfsr",     mk_fushimi90,   ugfsr_DeleteGen},

   {"KISS99",             "umarsa",    mk_kiss99,      umarsa_DeleteGen},
   {"RANMAR",             "umarsa",    mk_ranmar,      umarsa_DeleteGen},
   {"MWC97R",             "umarsa",    mk_mwc97r,      umarsa_DeleteGen},
   {"SHR3-99",            "umarsa",    mk_shr3,        umarsa_DeleteGen},
   {"SuperDuper73",       "umarsa",    mk_supdup73,    umarsa_DeleteGen},

   {"RANLUX",             "ucarry",    mk_ranlux,      ucarry_DeleteGen},

   {"Brent-Xor4096i",     "ubrent",    mk_xor4096i,    ubrent_DeleteXor4096i},

   {"Xorshift7",          "uxorshift", mk_xorshift7,   uxorshift_DeleteGen},
   {"Xorshift13",         "uxorshift", mk_xorshift13,  uxorshift_DeleteGen},

#ifdef USE_LONGLONG
   {"Java48",             "usoft",     mk_java48,      usoft_DeleteGen},
#endif
   {"VisualBasic",        "usoft",     mk_visualbasic, usoft_DeleteGen},
   {"Excel2003",          "usoft",     mk_excel2003,   usoft_DeleteGen},
#ifdef HAVE_RANDOM
   {"UnixRandom",         "usoft",     mk_unixrandom,  usoft_DeleteGen},
#endif

   {"NumRec-Ran0",        "unumrec",   mk_ran0,        unumrec_DeleteGen},
   {"NumRec-Ran1",        "unumrec",   mk_ran1,        unumrec_DeleteGen},
   {"NumRec-Ran2",        "unumrec",   mk_ran2,        unumrec_DeleteGen},

   {"Weyl",               "uweyl",     mk_weyl,        uweyl_DeleteGen},
   {"NestedWeyl",         "uweyl",     mk_nweyl,       uweyl_DeleteGen},

   {"RanrotB",            "uvaria",    mk_ranrotb,     uvaria_DeleteRanrotB},
};

#define NGEN ((int) (sizeof (GENERATORS) / sizeof (GENERATORS[0])))

/*=========================================================================
 * Battery dispatch.
 *=======================================================================*/

typedef enum {
   BAT_SMALLCRUSH,
   BAT_CRUSH,
   BAT_BIGCRUSH,
   BAT_RABBIT,
   BAT_ALPHABIT,
   BAT_BLOCKALPHABIT,
   BAT_PSEUDODIEHARD,
   BAT_FIPS,
   BAT_LIST,
   BAT_UNKNOWN
} Battery;

static Battery parse_battery (const char *s)
{
   if (s == NULL || strcmp (s, "smallcrush") == 0) return BAT_SMALLCRUSH;
   if (strcmp (s, "crush") == 0)          return BAT_CRUSH;
   if (strcmp (s, "bigcrush") == 0)       return BAT_BIGCRUSH;
   if (strcmp (s, "rabbit") == 0)         return BAT_RABBIT;
   if (strcmp (s, "alphabit") == 0)       return BAT_ALPHABIT;
   if (strcmp (s, "blockalphabit") == 0)  return BAT_BLOCKALPHABIT;
   if (strcmp (s, "pseudodiehard") == 0)  return BAT_PSEUDODIEHARD;
   if (strcmp (s, "fips") == 0)           return BAT_FIPS;
   if (strcmp (s, "list") == 0)           return BAT_LIST;
   return BAT_UNKNOWN;
}

static const char *battery_name (Battery b)
{
   switch (b) {
   case BAT_SMALLCRUSH:    return "SmallCrush";
   case BAT_CRUSH:         return "Crush";
   case BAT_BIGCRUSH:      return "BigCrush";
   case BAT_RABBIT:        return "Rabbit";
   case BAT_ALPHABIT:      return "Alphabit";
   case BAT_BLOCKALPHABIT: return "BlockAlphabit";
   case BAT_PSEUDODIEHARD: return "pseudoDIEHARD";
   case BAT_FIPS:          return "FIPS 140-2";
   default:                return "?";
   }
}

static void run_battery (Battery b, unif01_Gen *gen)
{
   switch (b) {
   case BAT_SMALLCRUSH:    bbattery_SmallCrush (gen);                break;
   case BAT_CRUSH:         bbattery_Crush (gen);                     break;
   case BAT_BIGCRUSH:      bbattery_BigCrush (gen);                  break;
   case BAT_RABBIT:        bbattery_Rabbit (gen, BITS_NB);           break;
   case BAT_ALPHABIT:      bbattery_Alphabit (gen, BITS_NB, 0, 32);  break;
   case BAT_BLOCKALPHABIT: bbattery_BlockAlphabit (gen, BITS_NB, 0, 32); break;
   case BAT_PSEUDODIEHARD: bbattery_pseudoDIEHARD (gen);             break;
   case BAT_FIPS:          bbattery_FIPS_140_2 (gen);                break;
   default:                                                          break;
   }
}

/*=========================================================================
 * Main.
 *=======================================================================*/

static void print_table (void)
{
   int i;
   printf ("%-4s  %-22s  %s\n", "#", "Generator", "Family");
   printf ("---------------------------------------------------------\n");
   for (i = 0; i < NGEN; i++)
      printf ("%-4d  %-22s  %s\n", i, GENERATORS[i].name,
              GENERATORS[i].family);
   printf ("\nTotal: %d generators.\n", NGEN);
}

static void usage (const char *prog)
{
   printf ("Usage: %s [battery] [filter]\n", prog);
   printf ("  battery: smallcrush (default) | crush | bigcrush | rabbit |\n");
   printf ("           alphabit | blockalphabit | pseudodiehard | fips | list\n");
   printf ("  filter : optional substring; only matching generator names run\n");
}

int main (int argc, char *argv[])
{
   Battery bat;
   const char *filter = NULL;
   int i, tested = 0;

   bat = parse_battery (argc > 1 ? argv[1] : NULL);
   if (bat == BAT_UNKNOWN) {
      printf ("Unknown battery: %s\n\n", argv[1]);
      usage (argv[0]);
      return EXIT_FAILURE;
   }
   if (argc > 2)
      filter = argv[2];

   if (bat == BAT_LIST) {
      print_table ();
      return EXIT_SUCCESS;
   }

   printf ("======================================================================\n");
   printf (" TestU01 comprehensive generator test\n");
   printf (" Battery : %s\n", battery_name (bat));
   printf (" Filter  : %s\n", filter ? filter : "(none: all generators)");
   printf (" Table   : %d predefined generators\n", NGEN);
   printf ("======================================================================\n");

   for (i = 0; i < NGEN; i++) {
      const GenEntry *e = &GENERATORS[i];
      unif01_Gen *gen;

      if (filter != NULL && strstr (e->name, filter) == NULL)
         continue;

      printf ("\n");
      printf ("**********************************************************************\n");
      printf ("[%d/%d] %s  (family %s)  --  %s\n",
              i, NGEN, e->name, e->family, battery_name (bat));
      printf ("**********************************************************************\n");
      fflush (stdout);

      gen = e->create ();
      if (gen == NULL) {
         printf ("  !! could not create generator %s -- skipped\n", e->name);
         continue;
      }

      run_battery (bat, gen);
      e->del (gen);
      tested++;
   }

   printf ("\n======================================================================\n");
   printf (" Done. %d generator(s) tested with %s.\n", tested, battery_name (bat));
   printf ("======================================================================\n");

   if (tested == 0 && filter != NULL)
      printf (" (No generator name matched the filter \"%s\".)\n", filter);

   return EXIT_SUCCESS;
}
