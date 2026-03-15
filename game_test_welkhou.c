#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game.h"
#include "game_aux.h"
#include "game_ext.h"

typedef unsigned int uint; // Définit uint si non défini ailleurs
#define RUN_TEST(func)                                                                             \
    do {                                                                                           \
        bool result = func();                                                                      \
        if (!result) {                                                                             \
            printf("Test échoué : %s\n", #func);                                                   \
            ok = false;                                                                            \
        }                                                                                          \
    } while (0)

// --- test_dummy ---
int test_dummy(void)
{
    return EXIT_SUCCESS;
}

// --- test_game_fill_grass ---
bool test_game_fill_grass(void)
{
    game g = game_new_empty();
    // place un arbre et une tente
    game_set_square(g, 0, 0, TREE);
    game_set_square(g, 0, 1, TENT);

    // appliquer game_fill_grass
    game_fill_grass(g);

    // tous les EMPTY doivent devenir GRASS, les autres inchangés
    bool ok = true;
    for (uint i = 0; i < DEFAULT_SIZE; i++) {
        for (uint j = 0; j < DEFAULT_SIZE; j++) {
            square s = game_get_square(g, i, j);
            if ((i == 0 && j == 0 && s != TREE) || (i == 0 && j == 1 && s != TENT))
                ok = false;
            else if (!(i == 0 && j <= 1) && s != GRASS)
                ok = false;
        }
    }
    game_delete(g);
    return ok;
}

// --- test_game_restart ---
bool test_game_restart(void)
{
    game g = game_default();
    if (!g) {
        fprintf(stderr, "Erreur: game_default() a renvoyé NULL.\n");
        return false;
    }

    uint h = 8;
    uint w = 8;

    square* initial = malloc(h * w * sizeof(*initial));
    if (!initial) {
        fprintf(stderr, "Erreur malloc dans test_game_restart\n");
        game_delete(g);
        return false;
    }

    for (uint i = 0; i < h; i++) {
        for (uint j = 0; j < w; j++) {
            initial[i * w + j] = game_get_square(g, i, j);
        }
    }

    // modifier la grille
    game_fill_grass(g);

    // redémarrer
    game_restart(g);

    bool ok = true;
    for (uint i = 0; i < h; i++) {
        for (uint j = 0; j < w; j++) {
            square sq = game_get_square(g, i, j);
            if (sq != initial[i * w + j]) {
                fprintf(stderr,
                        "Erreur: différence après restart en (%u,%u): attendu %d, obtenu %d\n", i,
                        j, (int) initial[i * w + j], (int) sq);
                ok = false;
            }
        }
    }

    free(initial);
    game_delete(g);
    return ok;
}

// --- test_game_check_move ---
bool test_game_check_move(void)
{
    game g = game_default();
    if (!g) {
        fprintf(stderr, "Erreur: game_default() == NULL dans test_game_check_move\n");
        return false;
    }

    uint h            = 8;
    uint w            = 8;
    bool ok           = true;
    bool tested_tree  = false;
    bool tested_grass = false;

    for (uint i = 0; i < h; i++) {
        for (uint j = 0; j < w; j++) {
            square sq = game_get_square(g, i, j);

            // test: interdit TENT sur TREE
            if (!tested_tree && sq == TREE) {
                if (game_check_move(g, i, j, TENT)) {
                    fprintf(stderr, "Erreur: autorise TENT sur TREE en (%u,%u)\n", i, j);
                    ok = false;
                }
                tested_tree = true;
            }

            // test: autorise GRASS sur non-TREE
            if (!tested_grass && sq != TREE) {
                if (!game_check_move(g, i, j, GRASS)) {
                    fprintf(stderr, "Erreur: refuse GRASS sur case libre (%u,%u)\n", i, j);
                    ok = false;
                }
                tested_grass = true;
            }

            if (tested_tree && tested_grass)
                break;
        }
        if (tested_tree && tested_grass)
            break;
    }

    game_delete(g);
    return ok;
}

// --- test_game_play_move ---
bool test_game_play_move(void)
{
    game g = game_default();
    if (!g) {
        fprintf(stderr, "Erreur: game_default() == NULL dans test_game_play_move\n");
        return false;
    }

    uint h      = 8;
    uint w      = 8;
    bool ok     = true;
    bool played = false;

    for (uint i = 0; i < h && !played; i++) {
        for (uint j = 0; j < w && !played; j++) {
            square sq = game_get_square(g, i, j);
            if (sq != TREE && game_check_move(g, i, j, GRASS)) {
                game_play_move(g, i, j, GRASS);
                square after = game_get_square(g, i, j);
                if (after != GRASS) {
                    fprintf(stderr, "Erreur: game_play_move a échoué en (%u,%u)\n", i, j);
                    ok = false;
                }
                played = true;
            }
        }
    }

    if (!played) {
        fprintf(stderr, "Aucun coup valide trouvé pour test_game_play_move\n");
        ok = false;
    }

    game_delete(g);
    return ok;
}

// --- test_game_won ---
// --- test_game_won ---
bool test_game_won(void)
{
    bool ok = true;

    // 1) Le jeu par défaut NE doit PAS être gagné
    game g1 = game_default();
    if (!g1) {
        fprintf(stderr, "Erreur: game_default() a renvoyé NULL dans test_game_won\n");
        return false;
    }

    if (game_won(g1)) {
        fprintf(
            stderr,
            "Erreur: game_won(g1) est vrai alors que le jeu par défaut n'est pas une solution.\n");
        ok = false;
    }

    game_delete(g1);

    return ok;
}
bool test_game_fill_grass_rectangular(void)
{
    game g = game_new_empty_ext(3, 4, false);

    game_set_square(g, 1, 1, TREE);
    game_set_square(g, 2, 2, TENT);

    game_fill_grass(g);

    bool ok = true;
    for (uint i = 0; i < 3; i++) {
        for (uint j = 0; j < 4; j++) {
            square s = game_get_square(g, i, j);
            if ((i == 1 && j == 1 && s != TREE) || (i == 2 && j == 2 && s != TENT))
                ok = false;
            else if (!((i == 1 && j == 1) || (i == 2 && j == 2)) && s != GRASS)
                ok = false;
        }
    }

    game_delete(g);
    return ok;
}
bool test_game_undo(void)
{
    game g = game_new_empty_ext(3, 3, false);

    game_play_move(g, 1, 1, TENT);
    game_play_move(g, 1, 2, GRASS);

    game_undo(g);
    if (game_get_square(g, 1, 2) != EMPTY)
        return false;

    game_undo(g);
    if (game_get_square(g, 1, 1) != EMPTY)
        return false;

    game_delete(g);
    return true;
}
bool test_game_redo(void)
{
    game g = game_new_empty_ext(3, 3, false);

    game_play_move(g, 0, 0, TENT);
    game_undo(g);

    game_redo(g);
    bool ok = (game_get_square(g, 0, 0) == TENT);

    game_delete(g);
    return ok;
}

int main(int argc, char* argv[])
{
    if (argc >= 2 && strcmp(argv[1], "dummy") == 0)
        return test_dummy();

    bool ok = true;

    RUN_TEST(test_game_fill_grass);
    RUN_TEST(test_game_restart);
    RUN_TEST(test_game_check_move);
    RUN_TEST(test_game_play_move);
    RUN_TEST(test_game_won);
    RUN_TEST(test_game_fill_grass_rectangular);
    RUN_TEST(test_game_undo);
    RUN_TEST(test_game_redo);

    if (ok)
        printf("All welkhou tests passed.\n");
    else
        printf("Some welkhou tests failed.\n");

    return ok ? EXIT_SUCCESS : EXIT_FAILURE;
}
