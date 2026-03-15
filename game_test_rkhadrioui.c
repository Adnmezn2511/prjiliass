#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game_ext.h"

#include "game_aux.h"

#define RUN_TEST(func)                                                                             \
    do {                                                                                           \
        if (!(func())) {                                                                           \
            printf("Test échoué : %s\n", #func);                                                   \
            ok = false;                                                                            \
        }                                                                                          \
    } while (0)

int test_dummy(void)
{
    return EXIT_SUCCESS;
}

bool test_game_default(void)
{
    game g = game_default();
    if (!g)
        return false;

    bool ok = (game_get_square(g, 0, 0) == TREE);

    ok = ok && (game_get_square(g, 1, 1) != TREE);

    game_delete(g);
    return ok;
}

bool test_game_default_solution(void)
{
    game g = game_default_solution();
    if (!g)
        return false;

    bool ok = true;
    for (uint i = 0; i < DEFAULT_SIZE; i++) {
        for (uint j = 0; j < DEFAULT_SIZE; j++) {
            if (game_get_square(g, i, j) == EMPTY) {
                ok = false;
                break;
            }
        }
        if (!ok)
            break;
    }

    game_delete(g);
    return ok;
}

bool test_game_get_adjacent_square(void)
{
    game g = game_new_empty();
    uint i_next, j_next;
    bool inside = game_get_adjacent_square(g, 3, 3, UP, &i_next, &j_next);
    bool ok     = inside && i_next == 2 && j_next == 3;

    inside = game_get_adjacent_square(g, 0, 3, UP, &i_next, &j_next);
    ok &= !inside;
    game_delete(g);
    return ok;
}

bool test_game_is_neigh(void)
{
    game g = game_default();
    if (!g)
        return false;

    bool has_tree = game_is_neigh(g, 1, 1, TREE, true);
    bool ok       = has_tree;

    bool has_tent = game_is_neigh(g, 7, 7, TENT, true);
    ok            = ok && !has_tent;

    game_delete(g);
    return ok;
}

bool test_game_print(void)
{
    game g = game_default();
    if (!g)
        return false;

    printf("\n=== Affichage du jeu par game_print ===\n");
    game_print(g);

    game_delete(g);
    return true;
}
bool test_game_get_adjacent_square_wrapping(void)
{
    game g = game_new_empty_ext(3, 3, true);
    if (!g)
        return false;

    uint ni, nj;
    bool ok = true;

    ok = ok && game_get_adjacent_square(g, 0, 1, UP, &ni, &nj);
    ok = ok && (ni == 2 && nj == 1);

    ok = ok && game_get_adjacent_square(g, 2, 1, DOWN, &ni, &nj);
    ok = ok && (ni == 0 && nj == 1);

    ok = ok && game_get_adjacent_square(g, 1, 0, LEFT, &ni, &nj);
    ok = ok && (ni == 1 && nj == 2);

    ok = ok && game_get_adjacent_square(g, 1, 2, RIGHT, &ni, &nj);
    ok = ok && (ni == 1 && nj == 0);

    game_delete(g);
    return ok;
}
bool test_game_is_neigh_wrapping(void)
{
    game g = game_new_empty_ext(3, 3, true);
    if (!g)
        return false;

    game_set_square(g, 2, 1, TENT);

    bool ok = game_is_neigh(g, 0, 1, TENT, false);

    game_delete(g);
    return ok;
}

int main(int argc, char* argv[])
{
    if (argc >= 2 && strcmp(argv[1], "dummy") == 0) {
        return test_dummy();
    }

    bool ok = true;

    RUN_TEST(test_game_default);
    RUN_TEST(test_game_default_solution);
    RUN_TEST(test_game_get_adjacent_square);
    RUN_TEST(test_game_is_neigh);
    RUN_TEST(test_game_print);
    RUN_TEST(test_game_get_adjacent_square_wrapping);
    RUN_TEST(test_game_is_neigh_wrapping);

    if (ok)
        printf("Tous les tests auxiliaires ont réussi\n");
    else
        printf("Certains tests auxiliaires ont échoué\n");

    return ok ? EXIT_SUCCESS : EXIT_FAILURE;
}
