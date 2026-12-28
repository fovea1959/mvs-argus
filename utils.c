#include "utils.h"

#include <string.h>
#include <ctype.h>


char * jsonType_str (jsonType_t type) {
  switch (type) {
    case JSON_ARRAY:   return "Arry";
    case JSON_BOOLEAN: return "Bool";
    case JSON_INTEGER: return "Int ";
    case JSON_NULL:    return "Null";
    case JSON_OBJ:     return "Obj ";
    case JSON_REAL:    return "Real";
    case JSON_TEXT:    return "Text";
    default:           printf("bad jsonType_t: %d\n", type); return "????";
  }
}

char * json_str (json_t * j) {
  // not thread-safe, but that should not be an issue
  static char rv[80] = "";
  jsonType_t type = json_getType(j);
  strcat(rv, jsonType_str(type));
  return rv;
}

void json_dump (FILE * f, json_t const* json, int indent, bool doIndent, char * prefix) {
  jsonType_t const type = json_getType( json );
  bool const last = !json_getSibling( json );

  // printf("** type %d, indent %d, first %d, last %d\n", type, indent, isFirst, isLast);
  if ( type != JSON_OBJ && type != JSON_ARRAY ) {
    char const* value = json_getValue( json );
    if ( value ) {
      char const* fmt = type == JSON_TEXT ? "\"%s\"": "%s";
      if (doIndent) do_indent(f, indent, prefix);
      fprintf(f, fmt, value);
      if ( !last ) putchar(',');
      fprintf(f, "\n");
    }
    return;
  }

  if (doIndent) do_indent(f, indent, prefix);
  fprintf(f, "%s\n", type == JSON_OBJ? "{": "[" );

  json_t const* child;
  for( child = json_getChild( json ); child != 0; child = json_getSibling( child ) ) {
    jsonType_t propertyType = json_getType( child );
    char const* name = json_getName( child );
    bool should_indent = true;
    if ( name ) {
      do_indent(f, indent+1, prefix);
      fprintf(f, "\"%s\": ", name );
      should_indent = false;
    }
    json_dump(f, child, indent+1, should_indent, prefix);
  }

  do_indent(f, indent, prefix);
  fprintf(f, "%s%s\n", type == JSON_OBJ? "}": "]", last ? "" : "," );
}
  

#ifndef INITIAL_CAP
#define INITIAL_CAP 4096
#endif

char *read_stream(FILE *fp, size_t *out_len) {
  size_t capacity = INITIAL_CAP;
  size_t total_read = 0;
  size_t bytes_read;
  char *buffer;
  char *temp;

  buffer = malloc(capacity);
  if (!buffer) {
      return NULL;
  }

  while (1) {
    /* Ensure at least 1 byte of free space remains for the null terminator */
    if (total_read + 1 >= capacity) {
      capacity *= 2;
      temp = realloc(buffer, capacity);
      if (!temp) {
        free(buffer);
        return NULL;
      }
      buffer = temp;
    }

    /* Read up to the remaining available capacity */
    bytes_read = fread(buffer + total_read, 1, capacity - total_read - 1, fp);
    total_read += bytes_read;

    /* Stop if we hit EOF or encountered a read error */
    if (bytes_read == 0) {
      if (ferror(fp)) {
        free(buffer);
        return NULL;
      }
      break;
    }
  }

  buffer[total_read] = '\0';

  /* Optional: Shrink buffer to exact size to save memory */
  /*
  temp = realloc(buffer, total_read + 1);
  if (temp) {
      buffer = temp;
  }
  */

  if (out_len) {
    *out_len = total_read;
  }

  return buffer;
}

void do_indent(FILE * f, int indent, char * prefix) {
  int i;
  if (prefix != NULL) fprintf(f, "%s", prefix);
  for (i = 0; i < indent; i++) {
    fprintf(f, " ");
  }
}

int my_strcasecmp(const char *s1, const char *s2) {
    while (*s1 && *s2) {
        int diff = tolower((unsigned char)*s1) - tolower((unsigned char)*s2);
        if (diff != 0) {
            return diff;
        }
        s1++;
        s2++;
    }
    return tolower((unsigned char)*s1) - tolower((unsigned char)*s2);
}

char * actionType_str (enum ActionType at) {
  switch (at) {
    case COMMAND: return "COMMAND";
    case DELAY:   return "DELAY";
    case REPLY:   return "REPLY";
    case WTO:     return "WTO";
    default:      return "????";
  }
}

void print_action(FILE * f, Action * a, char * prefix) {
  if (prefix != NULL) fprintf(f, "%s", prefix);

  enum ActionType at = a->actionType;
  fprintf(f, "%s ", actionType_str(at));
  switch (at) {
    case COMMAND:
    case REPLY:
    case WTO:
      fprintf(f, "%s\n", a->u.command);
      break;
    case DELAY:
      fprintf(f, "%f\n", a->u.delayAmount);
      break;
    default:
      fprintf(f, "\n");
  }
}
