#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#include "tiny-json.h"
#include "utlist.h"

#include "argus.h"
#include "utils.h"


static void do_indent(FILE * f, int indent, char * prefix) {
  int i;
  if (prefix != NULL) fprintf(f, "%s", prefix);
  for (i = 0; i < indent; i++) {
    fprintf(f, " ");
  }
}

/** Print the value os a json object or array.
  * @param json The handler of the json object or array. */
static void dump (FILE * f, json_t const* json, int indent, bool doIndent, char * prefix) {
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
    dump(f, child, indent+1, should_indent, prefix);
  }

  do_indent(f, indent, prefix);
  fprintf(f, "%s%s\n", type == JSON_OBJ? "}": "]", last ? "" : "," );
}

Watch * watchll;

Action * build_action (json_t const * action) {
  Action * rv = NULL;
  jsonType_t type = json_getType(action);
  if (type == JSON_TEXT) {
    rv = malloc(sizeof(*rv));
    rv->actionType = COMMAND;
    rv->u.command = strdup(json_getValue(action));
  } else if (type == JSON_OBJ) {
    bool ok = true;
    Action rv_temp;
    json_t const * child = json_getChild(action);
    char const * key = json_getName(child);
    
    if (str_cmp_upper(key, "command") == 0 || str_cmp_upper(key, "reply") == 0 || str_cmp_upper(key, "wto") == 0) {
      char c1 = toupper(key[0]);
      switch (c1) {
        case 'C': rv_temp.actionType = COMMAND; break;
        case 'R': rv_temp.actionType = REPLY; break;
        case 'W': rv_temp.actionType = WTO; break;
      };
      type = json_getType(child);
      if (type == JSON_TEXT) {
        rv_temp.u.command = json_getValue(child); // strdup?
      } else {
        ok = false;
        fprintf(stderr, "Action '%s' needs a string, got %s\n", key, jsonType_str(type));
      }
    } else if (str_cmp_upper(key, "delay") == 0) {
      rv_temp.actionType = DELAY;
      type = json_getType(child);
      if (type == JSON_TEXT) {
        rv_temp.u.delayAmount = 9999;  // TODO
      } else if (type == JSON_REAL) {
        rv_temp.u.delayAmount = json_getReal(child);
      } else if (type == JSON_INTEGER) {
        rv_temp.u.delayAmount = json_getInteger(child);
      } else {
        ok = false;
        fprintf(stderr, "Action '%s' needs a string or number, got %s\n", key, jsonType_str(type));
      }
    } else {
      fprintf(stderr, "Got bad action '%s'\n", key);
    }
    
    if (ok) {
      rv = malloc(sizeof(*rv));
      memcpy (rv, &rv_temp, sizeof(*rv));
      rv->next = NULL;
    }
  } else {
    fprintf(stderr, "Can't parse action, got %s\n", jsonType_str(type));
  }
  return rv;
}

static Action * build_action_list (json_t const * action) {
  Action * rv = NULL;
  jsonType_t type = json_getType(action);
  if (type == JSON_ARRAY) {
    json_t const * child = json_getChild(action);
    while (child) {
      Action * rv1 = build_action(child);
      if (rv1 != NULL) {
        LL_APPEND(rv, rv1);
      }
      child = json_getSibling(child);
    }
  } else {
    rv = build_action(action);
  }
  return rv;
}

static int build_watch (json_t const * watch) {
  jsonType_t type = json_getType(watch);
  if (type != JSON_ARRAY) {
    fprintf (stderr, "watch configuration must be an array, not a %s\n", jsonType_str(type));
    return 1;
  }
  
  json_t const * child = json_getChild(watch);
  
  while (child) {
    type = json_getType(child);
    
    if (type == JSON_TEXT) {
      // that's ok, it's a comment
    } else if (type == JSON_OBJ) {
      json_t const * trigger = json_getProperty(child, "trigger");
      char const * trigger_str = NULL;
      if (trigger == NULL) {
        fprintf(stderr, "can't find a trigger\n");
      } else {
        type = json_getType(trigger);
        if (type == JSON_TEXT) {
          trigger_str = json_getValue(trigger);
        } else {
          fprintf(stderr, "trigger is not text\n");
        }
        
        Action * a = NULL;

        if (trigger_str != NULL) {
          json_t const * j_action = json_getProperty(child, "action");
          if (j_action != NULL) {
            a = build_action_list(j_action);
          }
        }
        
        if (a != NULL) {
          Watch *ptr = malloc(sizeof(*ptr));
          if (ptr == NULL) {
            fprintf(stderr, "unable to malloc a Watch\n");
            return 1;
          }
          ptr->trigger = strdup(trigger_str);
          ptr->action = a;
          LL_APPEND(watchll, ptr);
        }
      }
    } else {
      fprintf (stderr, "watch configuration array contains non-object: %s\n", json_str((json_t*) child));
    }
    
    child = json_getSibling(child);
  }
}

/* Parser a json string. */
int main( void ) {
    char *str;
    json_t mem[100];
    str = read_stream(stdin, NULL);
    puts( str );
    json_t const* json = json_create( str, mem, sizeof mem / sizeof *mem );
    if ( !json ) {
        puts("Error json create.");
        return EXIT_FAILURE;
    }
    
    /*
    puts("Print JSON:");
    dump( json , 0, false, "");

    json_t const* startup = json_getProperty(json, "startup");
    if ( startup == NULL) {
      printf ("No startup\n");
    } else {
      printf ("Startup: \n");
      dump (startup, 5, true, "");
    }
    */

    json_t const* watch = json_getProperty(json, "watch");
    if ( watch == NULL) {
      printf ("No watch\n");
    } else {
      printf ("Watch: \n");
      dump (stdout, watch, 5, true, "00");
    }
    
    build_watch(watch);
    
    Watch * w;
    LL_FOREACH(watchll, w) {
      fprintf(stdout, "%s %p\n", w->trigger, w->action);
      Action * a;
      LL_FOREACH(w->action, a) {
        print_action(stdout, a, "  ");
      }
    }

    return EXIT_SUCCESS;
}
