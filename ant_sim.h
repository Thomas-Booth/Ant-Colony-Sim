#include <stdlib.h>
#include <stdio.h>

typedef enum {SEARCHING = 0, RETURNING = 1} AntState;
typedef enum {EMPTY = 0, CARRYING = 1} AntJob;

typedef struct {
    float x, y;
    float direction;
    AntState state;
    AntJob carrying;
} Ant;

typedef struct {
    float x, y;
    float radius;
    int amount;
} FoodSource;

typedef struct {
    float x, y;
    float radius;
} Nest;

