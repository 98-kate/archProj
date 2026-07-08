#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifndef PRINTCALC_H
#define PRINTCALC_H
#define VA 32
#define KB 1024
#define MB (1024 * 1024)

typedef struct {
   int cacheSz; 
   int blockSz;
   int associativity; 
   char replacePolicy[8]; // RR or RND
   int physicalMem;
   double memoryUsed; // Percent of memory used by system
   int timeQuantum;   // For RR
   char traceFiles[3][128];
   int trace; // Count for num of trace files
} Cache;

void printCalc(const Cache * cacheInput); 

#endif
