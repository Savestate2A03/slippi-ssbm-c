#ifndef MEX_H_USEFUL
#define MEX_H_USEFUL

void OSReport(char *, ...);
int OSCheckHeap(int heap);
int HSD_GetHeapID();
int strcmp(const char *str1, const char *str2);
int strlen(const char* s);
int sprintf(char* s, const char* format, ...);

// Acknowledge and allow built-in function conflicting types
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wbuiltin-declaration-mismatch"

void *calloc(int size);
void memcpy(void *dst, void *src, int size);

#pragma GCC diagnostic pop

#endif
