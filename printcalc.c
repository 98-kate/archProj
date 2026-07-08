#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "printcalc.h"

/** NOTES FOR PRINTCALC.C
*   This contains all the calculations & print statements for Milestone #1
*   The MATH for the calculations is contained in a comment block below
*   the print statements for better overall readability.                 **/

void printCalc(const Cache * cacheInput) {
   
   int i;
   int x = 40, y = 1;

   // Prints trace files entered; File count is tracked via variable "trace"
   printf("Cache Simulator - CS 3853 - Team #01\n\n");
   printf("Trace File(s): \n");
   for (i = 0; i < cacheInput->trace; i++) {
       printf("           %s\n", cacheInput->traceFiles[i]);
   }
 
   /** Cache Calculated Values **/
   int physicalAddr = log2(cacheInput->physicalMem * MB); 
   int totalBlocks = (cacheInput->cacheSz * KB) / cacheInput->blockSz;
   int totalRows = (cacheInput->cacheSz * KB) / (cacheInput->blockSz * cacheInput->associativity);
   int index = log2(totalRows);
   int offset = (log2(cacheInput->blockSz));
   int tag = physicalAddr - index - offset;
   int overhead = ((tag + 1) * totalBlocks)/8;
   int imMemSz = (((cacheInput->cacheSz * KB) + overhead));
   double cost = (imMemSz/KB) * 0.07;

   /** Physical Memory Calculations **/
   int totalFrames = (cacheInput->physicalMem * MB) / (4 * KB); // # frames
   int framesPercent = totalFrames * (cacheInput->memoryUsed/100);  // # pages
   int frameBits = log2(totalFrames);
   int numTraceFiles = cacheInput->trace;
   int totalRAM = ((512 * KB) * numTraceFiles * (frameBits + 1)) / 8;

   printf("\n***** Cache Input Parameters *****\n\n");
   printf("%-*s %*d KB\n", x, "Cache Size:", y, cacheInput->cacheSz); 
   printf("%-*s %*d bytes\n", x, "Block Size:", y, cacheInput->blockSz);
   printf("%-*s %*d\n", x, "Associativity:", y, cacheInput->associativity);
   printf("%-*s %*s\n", x, "Replacement Policy:", y, strcasecmp(cacheInput->replacePolicy,"rr") == 0 ? "Round Robin" : "Random");
   printf("%-*s %*d MB\n", x, "Physical Memory:", y, cacheInput->physicalMem);
   printf("%-*s %*.1f%%\n", x, "Percent Memory Used by System:", y, cacheInput->memoryUsed);
   printf("%-*s %*d\n", x, "Instrutions / Time Slice:", y, cacheInput->timeQuantum);
   
   printf("\n***** Cache Calculated Values *****\n\n");
   printf("%-*s %*d\n", x, "Total # Blocks:", y, totalBlocks);
   printf("%-*s %*d bits\n", x, "Tag Size:", y, tag);
   printf("%-*s %*d bits\n", x, "Index Size:", y, index);
   printf("%-*s %*d\n", x, "Total # Rows:", y, totalRows);
   printf("%-*s %*d bytes\n", x, "Overhead Size:", y, overhead);
   printf("%-*s %*.2f KB (%d bytes)\n", x, "Implementation Memory Size:", y, (double)(imMemSz/KB), imMemSz);
   printf("%-*s $%.2f @ $0.07 per KB\n\n", x, "Cost:", cost);
   
   printf("\n***** Physical Memory Calculated Values *****\n\n");
   printf("%-*s %*d\n", x, "Number of Physical Pages:", y, totalFrames);
   printf("%-*s %*d\n", x, "Number of Pages for System:", y, framesPercent);
   printf("%-*s %*d bits\n", x, "Size of Page Table Entry:", y, frameBits);
   printf("%-*s %*d bytes\n", x, "Total RAM for Page Table(s):", y, totalRAM);

   /** maths:
     physical address = log2(physical memory)
     total # blocks = cache size/block size
     total # rows = cache size / block size * associativity
     index = log2(# rows)
     offset = log2(block size)
     tag = physical address - index - offset
     overhead = ((tag + valid bit) * total # blocks)/8
     memory size = cache size + overhead
     --
     frames = physical memory/page table entry 
     	;percent is total frames * memory used/100
     	;frame bits = log2(total # frames)
     page table entry = 1 + frame bits
     pages = 512 * KB
     total ram = (# pages * # trace files * page table entry) / 8
   **/
}