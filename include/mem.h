#ifndef __MEMORY_H__
#define __MEMORY_H__
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>
#include "generic_types.h"

static inline v* umalloc(sz size, const char* file, int line)
{
    if(!(size)) 
        return NULL;

    v *p = malloc(size);

    if(!p)
    {
        fprintf(stderr, "(error)(in %s at %d) malloc failed (requested %zu bytes) [%s]\n",
                file, line, size, strerror(errno));
        exit(EXIT_FAILURE);
    }
    return p;
}

static inline v* ucalloc(sz __count, sz __size,const i8* file, int line)
{
    if((__count ==0 ) || (__size == 0))
        return NULL;

    v* p =  calloc(__count, __size);

    if(!p)
    {
        fprintf(stderr, "(error)(in %s at %d) malloc failed (requested %zu bytes) [%s]\n",
                file, line, __size, strerror(errno));
        exit(EXIT_FAILURE);
    }
    return p;
}   

#define uALLOC(__type, __count) ((__type*)umalloc(sizeof(__type) * (__count), __FILE__, __LINE__))
#define uCALLOC(__type, __count) ((__type*)ucalloc((__count),sizeof(type), __FILE__, __LINE__))

#endif