#include "utils.h"

iVector* iVector_Construct() {
        iVector* temp = malloc(sizeof(iVector));
        temp->length = 0;
        temp->ptr = NULL;

        return temp;
}

void iVector_Append(iVector* iv, int v) {    //v - new value
        iVector_Resize(iv, iv->length + 1);
        *iVector_Access(iv, iv->length - 1) = v;        
}

void iVector_Resize(iVector* iv, int l) {    //l - new length
        int* temp = malloc(l * sizeof(int));
        
        for (int i = 0; i < iv->length; i++) {
                if (i >= l) break;
                *(temp + i) = *(iv->ptr + i);
        }

        free(iv->ptr);
        iv->ptr = temp;
        iv->length = l;
}

void iVector_Print(iVector* iv) {
        for (int i = 0; i < iv->length; i++) {
                printf("%d. %d\n", i, *(iv->ptr + i));
        }
}

int* iVector_Access(iVector* iv, int index) {
        return (iv->ptr + index);
}

void iVector_Free(iVector* iv) {
        if (iv == NULL) return;
        if (iv->ptr != NULL) free(iv->ptr);
        free(iv);
}
