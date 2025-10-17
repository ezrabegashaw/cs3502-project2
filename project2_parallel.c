// project2_parallel.c
// Parallel (10 Pthreads) version for Project 2
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#define MAX 10240
#define NUM_THREADS 10

typedef struct {
    const char *s1;
    const char *s2;
    int n1, n2;
    int tid;
    int start; // inclusive
    int end;   // inclusive
    int *out;  // per-thread counts
} Task;

static void rstrip(char *s){
    if(!s) return;
    size_t n = strlen(s);
    while(n && (s[n-1]=='\n' || s[n-1]=='\r')) s[--n] = '\0';
}

static void* worker(void *arg){
    Task *t = (Task*)arg;
    int local = 0;

    // Only starting positions that allow full match inside [start..end]
    for(int i = t->start; i <= t->end - t->n2 + 1; ++i){
        if(memcmp(t->s1 + i, t->s2, (size_t)t->n2) == 0) local++;
    }

    t->out[t->tid] = local;
    // Per assignment examples: report each thread’s count (1-based display)
    printf("The number of substrings thread %d find is %d\n", t->tid + 1, local);
    return NULL;
}

int main(void){
    // --- Read input (two lines) ---
    FILE *fp = fopen("strings.txt","r");
    if(!fp){ printf("ERROR: can't open string.txt!\n"); return 1; }

    char *s1 = (char*)malloc(MAX);
    char *s2 = (char*)malloc(MAX);
    if(!s1 || !s2){ printf("ERROR: Out of memory!\n"); return 1; }

    if(!fgets(s1, MAX, fp) || !fgets(s2, MAX, fp)){ fclose(fp); return 1; }
    fclose(fp);
    rstrip(s1);
    rstrip(s2);

    int n1 = (int)strlen(s1);
    int n2 = (int)strlen(s2);
    if(n1 <= 0 || n2 <= 0 || n2 > n1){ return 1; }

    // --- Make 10 chunks and add (n2-1) overlap to all but the last chunk ---
    pthread_t th[NUM_THREADS];
    Task tasks[NUM_THREADS];
    int counts[NUM_THREADS] = {0};

    int chunk = n1 / NUM_THREADS;      // base size
    int rem   = n1 % NUM_THREADS;      // spread remainder over first 'rem' chunks

    int offset = 0;
    for(int t=0; t<NUM_THREADS; ++t){
        int size  = chunk + (t < rem ? 1 : 0);
        int start = offset;
        int end   = start + size - 1;
        if(t != NUM_THREADS - 1) end += (n2 - 1);        // boundary overlap
        if(end > n1 - 1) end = n1 - 1;

        tasks[t].s1 = s1; tasks[t].s2 = s2;
        tasks[t].n1 = n1; tasks[t].n2 = n2;
        tasks[t].tid = t; tasks[t].start = start; tasks[t].end = end;
        tasks[t].out = counts;

        pthread_create(&th[t], NULL, worker, &tasks[t]);
        offset += size;
    }

    for(int t=0; t<NUM_THREADS; ++t) pthread_join(th[t], NULL);

    int total = 0;
    for(int t=0; t<NUM_THREADS; ++t) total += counts[t];

    // Final total (assignment examples use this exact wording)
    printf("Total substrings is %d\n", total);

    free(s1); free(s2);
    return 0;
}
