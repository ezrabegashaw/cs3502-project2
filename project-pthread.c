#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 10240

static void rstrip(char *s){
    if(!s) return;
    size_t n = strlen(s);
    while(n && (s[n-1]=='\n' || s[n-1]=='\r')) s[--n] = '\0';
}

int main(void){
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

    int total = 0;
    for(int i = 0; i + n2 <= n1; ++i){
        if(memcmp(s1 + i, s2, (size_t)n2) == 0) total++;
    }

    printf("The number of substrings is: %d\n", total);

    free(s1); free(s2);
    return 0;
}
