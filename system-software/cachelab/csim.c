/* 전동훈 */
#include <getopt.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdio.h>
#include <assert.h>
#include <math.h>
#include <limits.h>
#include <string.h>
#include <errno.h>
#include "cachelab.h"

#define ADDRESS_LENGTH 64

/* Type: Memory address */
typedef unsigned long long int mem_addr_t;

/* Type: Cache line
   LRU is a counter used to implement LRU replacement policy  */
typedef struct cache_line {
    char valid;
    mem_addr_t tag;
    unsigned long long int lru;
} cache_line_t;

typedef cache_line_t* cache_set_t;
typedef cache_set_t* cache_t;

/* Globals set by command line args */
int verbosity = 0; /* print trace if set */
int s = 0; /* set index bits */
int b = 0; /* block offset bits */
int E = 0; /* associativity */
char* trace_file = NULL;

/* Derived from command line args */
int S; /* number of sets */
int B; /* block size (bytes) */

/* Counters used to record cache statistics */
int miss_count = 0;
int hit_count = 0;
int eviction_count = 0;
unsigned long long int lru_counter = 1;

/* The cache we are simulating */
cache_t cache;
mem_addr_t set_index_mask;

/*
 * initCache - Allocate memory, write 0's for valid and tag and LRU
 * also computes the set_index_mask
 */
void initCache()
{
    int i,j;
    cache = (cache_set_t*) malloc(sizeof(cache_set_t) * S);
    for (i=0; i<S; i++){
        cache[i]=(cache_line_t*) malloc(sizeof(cache_line_t) * E);
        for (j=0; j<E; j++){
            cache[i][j].valid = 0;
            cache[i][j].tag = 0;
            cache[i][j].lru = 0;
        }
    }

    /* Computes set index mask */
    set_index_mask = (mem_addr_t) (pow(2, s) - 1);
}


/*
 * freeCache - free allocated memory
 */
void freeCache()
{
    int i;
    for (i=0; i<S; i++){
        free(cache[i]);
    }
    free(cache);
}
void accessData(mem_addr_t addr) {
    mem_addr_t set_index = (addr >> b) & set_index_mask;
    mem_addr_t tag = addr >> (s + b);

    cache_set_t set = cache[set_index];

    // Step 1: HIT 검사
    for (int i = 0; i < E; i++) {
        if (set[i].valid && set[i].tag == tag) {
            hit_count++;
            set[i].lru = lru_counter++;
            if (verbosity) printf(" hit");
            return;
        }
    }

    // Step 2: MISS 처리
    miss_count++;
    if (verbosity) printf(" miss");

    // 빈 line 찾기
    int replace_index = -1;
    unsigned long long min_lru = ULLONG_MAX;
    for (int i = 0; i < E; i++) {
        if (!set[i].valid) {
            replace_index = i;
            break;
        }
        if (set[i].lru < min_lru) {
            min_lru = set[i].lru;
            replace_index = i;
        }
    }

    // eviction 필요 시
    if (set[replace_index].valid) {
        eviction_count++;
        if (verbosity) printf(" eviction");
    }

    // 데이터 쓰기
    set[replace_index].valid = 1;
    set[replace_index].tag = tag;
    set[replace_index].lru = lru_counter++;
}

/*
 * replayTrace - replays the given trace file against the cache
 */
void replayTrace(char* trace_fn)
{
	//Enter your code
  FILE* trace_fp = fopen(trace_fn, "r");
    if (!trace_fp) {
        fprintf(stderr, "Error opening trace file: %s\n", trace_fn);
        exit(1);
    }

    char buf[1000];
    char type;
    mem_addr_t addr;
    int size;

    while (fgets(buf, 1000, trace_fp)) {
        if (sscanf(buf, " %c %llx,%d", &type, &addr, &size) != 3) continue;
        if (type == 'I') continue;

        if (verbosity) printf("%c %llx,%d", type, addr, size);

        accessData(addr);
        if (type == 'M') accessData(addr); // M은 load + store

        if (verbosity) printf("\n");
    }

    fclose(trace_fp);
}

/*
 * printUsage - Print usage info
 */
void printUsage(char* argv[])
{
    printf("Usage: %s [-hv] -s <num> -E <num> -b <num> -t <file>\n", argv[0]);
    printf("Options:\n");
    printf("  -h         Print the help message.\n");
    printf("  -v         Optional verbose flag.\n");
    printf("  -s <num>   Number of set index bits.\n");
    printf("  -E <num>   Number of lines per set.\n");
    printf("  -b <num>   Number of block offset bits.\n");
    printf("  -t <file>  Trace file.\n");
    printf("\nExamples:\n");
    printf("  linux>  %s -s 4 -E 1 -b 4 -t traces/yi2.trace\n", argv[0]);
    printf("  linux>  %s -v -s 8 -E 2 -b 4 -t traces/yi2.trace\n", argv[0]);
    exit(0);
}

/*
 * main - Main routine
 */
int main(int argc, char* argv[])
{
    char c;

    while( (c=getopt(argc,argv,"s:E:b:t:vh")) != -1){
        switch(c){
        case 's':
            s = atoi(optarg);
            break;
        case 'E':
            E = atoi(optarg);
            break;
        case 'b':
            b = atoi(optarg);
            break;
        case 't':
            trace_file = optarg;
            break;
        case 'v':
            verbosity = 1;
            break;
        case 'h':
            printUsage(argv);
            exit(0);
        default:
            printUsage(argv);
            exit(1);
        }
    }

    /* Make sure that all required command line args were specified */
    if (s == 0 || E == 0 || b == 0 || trace_file == NULL) {
        printf("%s: Missing required command line argument\n", argv[0]);
        printUsage(argv);
        exit(1);
    }

    /* Compute S, E and B from command line args */
    S = (unsigned int) pow(2, s);
    B = (unsigned int) pow(2, b);

    /* Initialize cache */
    initCache();

    replayTrace(trace_file);

    /* Free allocated memory */
    freeCache();

    /* Output the hit and miss statistics for the autograder */
    printSummary(hit_count, miss_count, eviction_count);
    return 0;
}

