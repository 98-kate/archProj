#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include "printcalc.h"

#define LOG2(X) ((unsigned) (8 * sizeof (unsigned long) - __builtin_clzll((X)) - 1))
#define RANGE(input, low, high) (((int)(input)) > (low) && ((int)(input)) < (high))

void errExit(const char szFmt[], ...);
/**
  To allow more flexibility for the order in which arguments are entered, getopt() is used instead of atoi().
  Syntax: getopt(int argc, char *const argv[], const char *optstring)
  The characters are case sensitive - optstring is an "encoding (of sorts) that contains all of the single-letter
  options that a program wants to accept." (e.g. -a -b -X can be accepted in any order on the cmd line.)
													**/
void check_parameters(Cache * cacheInput) {   
   // Checks whether or not cache size is between 8KB && 8MB && a power of 2
   unsigned long cache_size = cacheInput->cacheSz;
   if (!(cache_size > 0 && (cache_size & (cache_size - 1)) == 0) || (cache_size < 8 || cache_size > 8192 )) { 
	errExit("Invalid Cache Size Entered. Must be between 8KB and 8MB in powers of 2."); 
   }

   // Checks whether or not block size is between 2^3 and 2^6
   if (!(RANGE(LOG2(cacheInput->blockSz), 2, 7))) {
        errExit("Invalid block size entered: < 8, 16, 32, or 64 > byte blocks only.\n");
   }  
   
   // Checks whether or not associativity is between 2^0 and 2^4
   if (!(RANGE(LOG2(cacheInput->associativity), -1, 5))) {
        errExit("Invalid value for associativity entered: <1, 2, 4, 8, 16 > \n");
   }
   
   // Checks Replacement Policy Entered. Remove either RR or RND, depending on which we choose.
   if (strcasecmp(cacheInput->replacePolicy, "rr") != 0 && strcasecmp(cacheInput->replacePolicy, "rnd") != 0) {
        errExit("Invalid replacement policy entered: < RR or RND >");
   }

   if (!(RANGE(cacheInput->memoryUsed, -1, 99))) {
        errExit("Percentage of memory used must be between 0 and 99.");
   }
}

int main(int argc, char * argv[]) {
    Cache cacheInput = {0}; 
    int opt;
 
    while ((opt = getopt(argc, argv, "s:b:a:r:p:u:n:f:")) != -1) {
	switch (opt) {
		case 's':
		    cacheInput.cacheSz = atoi(optarg);
		    break;
		case 'b':
		    cacheInput.blockSz = atoi(optarg);
		    break;
		case 'a':
		    cacheInput.associativity = atoi(optarg);
		    break;
		case 'r':
		    strcpy(cacheInput.replacePolicy, optarg);
		    break;	
		case 'p':
		    cacheInput.physicalMem = atoi(optarg);
		    break;
		case 'u':
		    cacheInput.memoryUsed = atof(optarg);
		    break;
		case 'n':
		    cacheInput.timeQuantum = atoi(optarg);
		    break;
		case 'f':
		        if (cacheInput.trace < 3) {
			strcpy(cacheInput.traceFiles[cacheInput.trace++], optarg);
		    }
		    break;
		default:
		    errExit("ERROR: Check Parameters Entered: %s", strerror(errno));
	} // End of switch case
    } // End of while loop
	
check_parameters(&cacheInput);
printCalc(&cacheInput);

return 0;
}
