#pragma once

#include <stdio.h>

#include "argus.h"
#include "tiny-json.h"

char * jsonType_str (jsonType_t type);
char * json_str (json_t * j);

char * read_stream(FILE *fp, size_t *out_len);

// char * strdup(const char *s);
int str_cmp_upper(const char *s1, const char *s2)
#ifdef __CC370__
asm("STRCUPPR")
#endif
;

char * actionType_str (enum ActionType a);
void print_action(FILE * f, Action * a, char * prefix);
