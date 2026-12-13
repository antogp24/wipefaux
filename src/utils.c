#include "utils.h"
#include "globals.h"
#include <sys/types.h>
#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include <libcd.h>

void *read_entire_file(const char *filename, u_long *bytes_read)
{
	CdlFILE filepos;
	if (!CdSearchFile(&filepos, (char*)filename)) {
		printf("[ERROR]: %s file not found in the CD.\n", filename);
		return NULL;
	}
	printf("[INFO]: Found %s in the CD.\n", filename);
	const u_long sector_count = (filepos.size + 2047) / 2048;
	void *buffer = malloc3(2048 * sector_count);
	if (!buffer) {
		printf("[ERROR]: Failed allocating %d sectors in %s\n", sector_count, filename);
	}
	CdControl(CdlSetloc, (u_char*)&filepos.pos, 0);      // set read target to the file
	CdRead(sector_count, (u_long*)buffer, CdlModeSpeed); // start reading from the CD
	CdReadSync(0, 0);                                    // wait until the read is complete

	if (bytes_read) {
		*bytes_read = filepos.size;
	}
	return buffer;
}
