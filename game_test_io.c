#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

#include "game.h"
#include "game_aux.h"
#include "game_ext.h"
#include "game_tools.h"

int main()
{
    const char* filename = "test_save.txt";

    game g = game_new_empty_ext(3, 4, true);
    assert(g);

    game_set_expected_nb_tents_row(g, 0, 1);
    game_set_expected_nb_tents_row(g, 1, 2);
    game_set_expected_nb_tents_row(g, 2, 0);
    game_set_expected_nb_tents_col(g, 0, 1);
    game_set_expected_nb_tents_col(g, 1, 0);
    game_set_expected_nb_tents_col(g, 2, 1);
    game_set_expected_nb_tents_col(g, 3, 1);

    game_set_square(g, 0, 0, TREE);
    game_set_square(g, 0, 1, TENT);
    game_set_square(g, 1, 2, BIGTREE);
    game_set_square(g, 1, 3, GRASS);

    game_save(g, (char*) filename);
    game g2 = game_load((char*) filename);
    assert(g2);
    assert(game_equal(g, g2));

    game_delete(g);
    game_delete(g2);
    remove(filename);

    printf("Tests game_load/game_save OK \n");
    return 0;
}
