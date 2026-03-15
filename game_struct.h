#ifndef __GAME_STRUCT_H__
#define __GAME_STRUCT_H__

#include <stdbool.h>
#include "game.h"

struct game_s {
    uint nb_rows;
    uint nb_cols;

    square* squares;
    uint*   nb_tents_row;
    uint*   nb_tents_col;
    bool    wrapping;

    struct move_s* undo_stack;
    struct move_s* redo_stack;
};

struct move_s {
    uint           i, j;
    square         before;
    square         after;
    struct move_s* next;
};

#endif
