#pragma once

#include <stdio.h>

#include "argus.h"
#include "tiny-json.h"

char * jsonType_str (jsonType_t type);
char * json_str (json_t * j);
void json_dump 
(FILE * f, json_t const* json, int indent, bool doIndent, char * prefix);

char * read_stream(FILE *fp, size_t *out_len);
void do_indent(FILE * f, int indent, char * prefix);

#define strcasecmp my_strcasecmp
int my_strcasecmp(const char *s1, const char *s2);
 
char * actionType_str (enum ActionType a);
void print_action(FILE * f, Action * a, char * prefix);
