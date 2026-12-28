// #include <stdbool.h>
// #include <stdio.h>
// #include <stdlib.h>
// #include <string.h>
// #include <strings.h>
// #include <ctype.h>

// #include "tiny-json.h"
#include "utlist.h"

#include "argus.h"
#include "config.h"
#include "utils.h"


Watch * watchll;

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
    
    puts("Print JSON:");
    json_dump(stdout, json , 0, false, "");

    /*
    json_t const* startup = json_getProperty(json, "startup");
    if ( startup == NULL) {
      printf ("No startup\n");
    } else {
      printf ("Startup: \n");
      dump (startup, 5, true, "");
    }
    */
    
    if (1) {
      json_t const* watch = json_getProperty(json, "watch");
      if ( watch == NULL) {
        printf ("No watch\n");
      } else {
        printf ("Watch: \n");
        json_dump (stdout, watch, 5, true, "00");
      }
    
      if (1) {
        watchll = cfg_watch_list(watch);
        
        if (1) {
          Watch * w;
          LL_FOREACH(watchll, w) {
            fprintf(stdout, "%s %p\n", w->trigger, w->action);
            if (1) {
              Action * a;
              LL_FOREACH(w->action, a) {
                fprintf(stdout, "  action = %p -> %p: ", a, a->next);
                print_action(stdout, a, "");
              }
            }
          }
        }
      }
    }

    return EXIT_SUCCESS;
}
