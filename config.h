#pragma once

#include "tiny-json.h"

Action * cfg_action_list (json_t const * action);
Watch * cfg_watch_list (json_t const * watch);
