#include <stdio.h>
#include <string.h>

#include <libmseed.h>
#include <tau/tau.h>

#include "mseedformat.h"

TEST (unpack, reject_sample_count_exceeding_payload)
{
  const char *path = "data/testdata-3channel-signal.mseed3";
  char record[414];
  FILE *fp;
  size_t nread;
  MS3Record *msr = NULL;
  int rv;

  fp = fopen (path, "rb");
  REQUIRE (fp != NULL, "Unable to open test data file");

  nread = fread (record, 1, sizeof (record), fp);
  fclose (fp);
  REQUIRE (nread == sizeof (record), "Unexpected number of bytes read from test data file");

  /* First record is Steim-2 encoded with 320 payload bytes (5 frames). Claim a
   * sample count far larger than the payload can hold, without allocating it. */
  {
    uint32_t bad_count = 704643571;
    uint8_t *p = (uint8_t *)pMS3FSDH_NUMSAMPLES (record);
    p[0] = (uint8_t)(bad_count & 0xFF);
    p[1] = (uint8_t)((bad_count >> 8) & 0xFF);
    p[2] = (uint8_t)((bad_count >> 16) & 0xFF);
    p[3] = (uint8_t)((bad_count >> 24) & 0xFF);
  }

  rv = msr3_parse (record, sizeof (record), &msr, MSF_UNPACKDATA, 0);

  CHECK (rv < 0, "msr3_parse() should reject a sample count exceeding payload capacity");
  CHECK (msr == NULL, "msr3_parse() should not leave a record allocated on failure");
}
