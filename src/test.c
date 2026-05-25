#include <stdio.h>
#include <assert.h>
#include "mymalloc.h"

int main(void) {
    printf("Test 1: simple allocation and deallocation\n");
    void *p1 = my_malloc(100);
    assert(p1 != NULL);
    my_free(p1);
    printf("  passed\n");

    printf("Test 2: memory reuse\n");
    void *p2 = my_malloc(50);
    my_free(p2);
    void *p3 = my_malloc(50);
    assert(p2 == p3);  // should get the same address
    my_free(p3);
    printf("  passed\n");

    printf("Test 3: calloc zeroes memory\n");
    int *arr = (int*)my_calloc(4, sizeof(int));
    assert(arr != NULL);
    int ok = 1;
    for (int i = 0; i < 4; i++) {
        if (arr[i] != 0) { ok = 0; break; }
    }
    assert(ok);
    my_free(arr);
    printf("  passed\n");

    printf("Test 4: realloc (increase size)\n");
    char *s = (char*)my_malloc(8);
    for (int i = 0; i < 8; i++) s[i] = 'A';
    s = (char*)my_realloc(s, 16);
    assert(s != NULL);
    // check that data was preserved
    for (int i = 0; i < 8; i++) assert(s[i] == 'A');
    my_free(s);
    printf("  passed\n");

    printf("Test 5: realloc (decrease size)\n");
    char *t = (char*)my_malloc(16);
    for (int i = 0; i < 16; i++) t[i] = 'B';
    t = (char*)my_realloc(t, 8);
    assert(t != NULL);
    for (int i = 0; i < 8; i++) assert(t[i] == 'B');
    my_free(t);
    printf("  passed\n");

    printf("Test 6: stress test (many allocations)\n");
    #define N 100
    void *ptrs[N];
    for (int i = 0; i < N; i++) {
        ptrs[i] = my_malloc(128);
        assert(ptrs[i] != NULL);
    }
    for (int i = 0; i < N; i++) {
        my_free(ptrs[i]);
    }
    printf("  passed\n");

    printf("\nAll tests successfully passed!\n");
    return 0;
}