#pragma once

enum ActionType {
  COMMAND,
  REPLY,
  DELAY, 
  WTO
};

typedef struct Action {
  enum ActionType actionType;
  union {
    char const * command;
    float delayAmount;
  } u;
  struct Action * next;
} Action;

typedef struct Watch {
  char const * trigger;
  struct Action * action;
  struct Watch * next;
} Watch;
