#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "utlist.h"

#include "argus.h"
#include "config.h"
#include "utils.h"

static Action * cfg_action (json_t const * action) {
  Action * rv = NULL;
  jsonType_t type = json_getType(action);
  if (type == JSON_TEXT) {
    rv = malloc(sizeof(*rv));
    rv->actionType = COMMAND;
    rv->u.command = strdup(json_getValue(action));
    rv->next = NULL;
  } else if (type == JSON_OBJ) {
    bool ok = true;
    Action rv_temp;
    json_t const * child = json_getChild(action);
    char const * key = json_getName(child);
    
    if (strcasecmp(key, "command") == 0 || strcasecmp(key, "reply") == 0 || strcasecmp(key, "wto") == 0) {
      char c1 = toupper(key[0]);
      switch (c1) {
        case 'C': rv_temp.actionType = COMMAND; break;
        case 'R': rv_temp.actionType = REPLY; break;
        case 'W': rv_temp.actionType = WTO; break;
      };
      type = json_getType(child);
      if (type == JSON_TEXT) {
        rv_temp.u.command = strdup(json_getValue(child));
      } else {
        ok = false;
        fprintf(stderr, "Action '%s' needs a string, got %s\n", key, jsonType_str(type));
      }
    } else if (strcasecmp(key, "delay") == 0) {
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

Action * cfg_action_list (json_t const * action) {
  Action * rv = NULL;
  jsonType_t type = json_getType(action);
  if (type == JSON_ARRAY) {
    json_t const * child = json_getChild(action);
    while (child) {
      Action * rv1 = cfg_action(child);
      if (rv1 != NULL) {
        LL_APPEND(rv, rv1);
      }
      child = json_getSibling(child);
    }
  } else {
    rv = cfg_action(action);
  }
  return rv;
}

Watch * cfg_watch_list (json_t const * watch) {
  Watch * rv = NULL;
  
  jsonType_t type = json_getType(watch);
  if (type != JSON_ARRAY) {
    fprintf (stderr, "watch configuration must be an array, not a %s\n", jsonType_str(type));
    return NULL;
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
            a = cfg_action_list(j_action);
          }
        }
        
        if (a != NULL) {
          Watch *ptr = malloc(sizeof(*ptr));
          if (ptr == NULL) {
            fprintf(stderr, "unable to malloc a Watch\n");
            return NULL;
          }
          ptr->trigger = strdup(trigger_str);
          ptr->action = a;
          LL_APPEND(rv, ptr);
        }
      }
    } else {
      fprintf (stderr, "watch configuration array contains non-object: %s\n", json_str((json_t*) child));
    }
    
    child = json_getSibling(child);
  }
  
  return rv;
}
