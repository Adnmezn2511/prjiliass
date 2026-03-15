#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "game.h"
#include "game_aux.h"
#include "game_tools.h"

int main(int argc, char* argv[])
{
    if (argc < 7) {
        fprintf(stderr, "Usage: ./game_random <nb_rows> <nb_cols> <wrapping> "
                        "<nb_trees> <nb_bigtrees> <solution> [<filename>]\n");
        return EXIT_FAILURE;
    }

    uint nb_rows     = (uint) atoi(argv[1]);
    uint nb_cols     = (uint) atoi(argv[2]);
    bool wrapping    = (bool) atoi(argv[3]);
    uint nb_trees    = (uint) atoi(argv[4]);
    uint nb_bigtrees = (uint) atoi(argv[5]);
    bool solution    = (bool) atoi(argv[6]);

    srand(time(NULL));

    game g = game_random(nb_rows, nb_cols, wrapping, nb_trees, nb_bigtrees, solution);

    game_print(g);

    if (argc == 8) {
        game_save(g, argv[7]);
    }

    game_delete(g);
    return EXIT_SUCCESS;
}
