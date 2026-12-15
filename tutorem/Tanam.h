/* Tanam.h
	ESE game adapter and Tanam ROM/RAM cartridge board */

/* Nonzero when an ESE image and a Tanam image replace the Tutor ROMs. */
extern int gTanamEnabled;

/* Reads --ese and --tanam. Returns zero if the options are usable. */
int Tanam_ParseArguments(int argc, char *argv[]);
/* Fills the 32K and 16K ROM buffers used by TMS9995_Init. */
int Tanam_LoadImages(char *ROM1, char *ROM2);
