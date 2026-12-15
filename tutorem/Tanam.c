/* Tanam.c
	ESE game adapter (set to 2/16) and Tanam ROM/RAM cartridge board.

	>0000->3FFF	ESE image, first 16K
	>4000->5FFF	Tanam image, offset 0x4000
	>6000->7FFF	Tanam RAM
	>8000->BFFF	Tanam image, offset 0x0000
	>C000->DFFF	Tanam RAM, separate from >6000
*/

#include <stdio.h>
#include <string.h>

#include "Tanam.h"

int gTanamEnabled = 0;

static const char *esePath = NULL;
static const char *tanamPath = NULL;
static char eseImage[65536];
static char tanamImage[65536];

int Tanam_ParseArguments(int argc, char *argv[])
{
	int i;

	for (i = 1; i < argc; i++) {
		const char **path = NULL;

		if (!strcmp(argv[i], "--ese")) path = &esePath;
		else if (!strcmp(argv[i], "--tanam")) path = &tanamPath;
		else continue;

		if (++i >= argc) {
			fprintf(stderr, "%s needs a file name.\n", argv[i-1]);
			return -1;
		}
		*path = argv[i];
	}
	if (!esePath != !tanamPath) {
		fprintf(stderr, "Use --ese and --tanam together.\n");
		return -1;
	}
	gTanamEnabled = (esePath != NULL);
	return 0;
}

/* Returns the size of the file, or -1 if it is missing or over 64K. */
static long ReadImage(const char *path, char *image)
{
	FILE *file = fopen(path, "rb");
	long size;

	if (!file) {
		fprintf(stderr, "Can't open %s.\n", path);
		return -1;
	}
	size = (long)fread(image, 1, 65536, file);
	if (size == 65536 && fgetc(file) != EOF) size = -1;
	fclose(file);
	return size;
}

int Tanam_LoadImages(char *ROM1, char *ROM2)
{
	long size = ReadImage(esePath, eseImage);

	if (size != 16384 && size != 65536) {
		fprintf(stderr, "The ESE image must be 16K or 64K.\n");
		return -1;
	}
	if (ReadImage(tanamPath, tanamImage) != 65536) {
		fprintf(stderr, "The Tanam image must be 64K.\n");
		return -1;
	}

	memcpy(ROM1, eseImage, 0x4000);
	memcpy(ROM1 + 0x4000, tanamImage + 0x4000, 0x2000);
	memset(ROM1 + 0x6000, 0xF0, 0x2000);
	memcpy(ROM2, tanamImage, 0x4000);
	return 0;
}
