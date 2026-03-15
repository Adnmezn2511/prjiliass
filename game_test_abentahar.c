#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "game.h"
#include "game_ext.h"
typedef unsigned int uint;

int test_dummy(void)
{
    return EXIT_SUCCESS;
}

void test_game_new()
{
    square squares[DEFAULT_SIZE * DEFAULT_SIZE];
    uint   nb_tents_row[DEFAULT_SIZE];
    uint   nb_tents_col[DEFAULT_SIZE];

    for (uint i = 0; i < DEFAULT_SIZE * DEFAULT_SIZE; i++)
        squares[i] = EMPTY;
    for (uint i = 0; i < DEFAULT_SIZE; i++) {
        nb_tents_row[i] = 0;
        nb_tents_col[i] = 0;
    }

    game g = game_new(squares, nb_tents_row, nb_tents_col);
    assert(g != NULL);
    game_delete(g);
}
void test_game_new_empty()
{
    game g = game_new_empty();
    assert(g != NULL);

    for (uint i = 0; i < DEFAULT_SIZE; i++)
        for (uint j = 0; j < DEFAULT_SIZE; j++)
            assert(game_get_square(g, i, j) == EMPTY);

    game_delete(g);
}
bool test_game_copy(void)
{
    // Test 1: Copie d'un jeu vide
    game g_empty    = game_new_empty();
    game copy_empty = game_copy(g_empty);
    bool test1      = game_equal(g_empty, copy_empty);
    game_delete(g_empty);
    game_delete(copy_empty);

    // Test 2: Copie d'un jeu avec configuration complexe
    game g = game_new_empty();

    // Configurer un jeu complexe avec tous les types de cases
    game_set_square(g, 0, 0, TREE);
    game_set_square(g, 0, 1, TENT);
    game_set_square(g, 0, 2, GRASS);
    game_set_square(g, 1, 0, EMPTY);
    game_set_square(g, 1, 1, TREE);
    game_set_square(g, 2, 2, TENT);
    game_set_square(g, 3, 3, GRASS);
    game_set_square(g, 5, 5, TREE);
    game_set_square(g, 7, 7, TENT);

    // Configurer les nombres attendus pour toutes les lignes/colonnes
    for (uint i = 0; i < DEFAULT_SIZE; i++) {
        game_set_expected_nb_tents_row(g, i, i % 3);
        game_set_expected_nb_tents_col(g, i, (i + 1) % 4);
    }

    // Copier le jeu
    game copy = game_copy(g);

    // Test 2a: Vérifier l'égalité initiale
    bool test2a = game_equal(g, copy);

    // Test 2b: Vérifier TOUTES les cases de la copie
    bool test2b = true;
    for (uint i = 0; i < DEFAULT_SIZE; i++) {
        for (uint j = 0; j < DEFAULT_SIZE; j++) {
            if (game_get_square(copy, i, j) != game_get_square(g, i, j)) {
                test2b = false;
            }
        }
    }

    // Test 2c: Vérifier TOUS les nombres attendus (lignes et colonnes)
    bool test2c = true;
    for (uint i = 0; i < DEFAULT_SIZE; i++) {
        if (game_get_expected_nb_tents_row(copy, i) != game_get_expected_nb_tents_row(g, i)) {
            test2c = false;
        }
        if (game_get_expected_nb_tents_col(copy, i) != game_get_expected_nb_tents_col(g, i)) {
            test2c = false;
        }
    }

    // Test 3: Modifier l'original et vérifier l'indépendance
    game_set_square(g, 0, 0, EMPTY);
    game_set_square(g, 0, 1, GRASS);
    game_set_square(g, 1, 1, TENT);
    game_set_expected_nb_tents_row(g, 0, 5);
    game_set_expected_nb_tents_col(g, 0, 7);

    bool test3a = !game_equal(g, copy);
    bool test3b = (game_get_square(copy, 0, 0) == TREE);
    bool test3c = (game_get_square(copy, 0, 1) == TENT);
    bool test3d = (game_get_square(copy, 1, 1) == TREE);
    bool test3e = (game_get_expected_nb_tents_row(copy, 0) == 0);
    bool test3f = (game_get_expected_nb_tents_col(copy, 0) == 1);

    // Test 4: Modifier la copie et vérifier que l'original n'est pas affecté
    game original_copy = game_copy(g);
    game_set_square(copy, 2, 2, GRASS);
    game_set_square(copy, 3, 3, TREE);
    game_set_expected_nb_tents_row(copy, 5, 9);

    bool test4a = (game_get_square(g, 2, 2) == TENT);
    bool test4b = (game_get_square(g, 3, 3) == GRASS);
    bool test4c = (game_get_expected_nb_tents_row(g, 5) == 2);

    game_delete(g);
    game_delete(copy);
    game_delete(original_copy);

    return test1 && test2a && test2b && test2c && test3a && test3b && test3c && test3d && test3e &&
           test3f && test4a && test4b && test4c;
}
void test_game_equal()
{
    game g1 = game_new_empty();
    game g2 = game_new_empty();
    assert(game_equal(g1, g2));

    game_set_square(g2, 0, 0, TREE);
    assert(!game_equal(g1, g2));

    game_delete(g1);
    game_delete(g2);
}
void test_game_delete()
{
    game g = game_new_empty();
    game_delete(g);
}
void test_game_set_square()
{
    game g = game_new_empty();
    game_set_square(g, 1, 1, TENT);
    assert(game_get_square(g, 1, 1) == TENT);
    game_delete(g);
}
void test_game_get_square()
{
    game g = game_new_empty();
    game_set_square(g, 2, 2, GRASS);
    assert(game_get_square(g, 2, 2) == GRASS);
    game_delete(g);
}
void test_game_new_empty_rectangular(void)
{
    game g = game_new_empty_ext(3, 5, false);
    assert(g != NULL);

    assert(game_nb_rows(g) == 3);
    assert(game_nb_cols(g) == 5);

    for (uint i = 0; i < 3; i++) {
        for (uint j = 0; j < 5; j++) {
            assert(game_get_square(g, i, j) == EMPTY);
        }
    }

    game_delete(g);
}

void test_game_set_get_rectangular(void)
{
    game g = game_new_empty_ext(2, 4, false);

    game_set_square(g, 1, 3, TENT);
    assert(game_get_square(g, 1, 3) == TENT);

    game_set_square(g, 0, 0, TREE);
    assert(game_get_square(g, 0, 0) == TREE);

    game_delete(g);
}

int main(int argc, char* argv[])
{
    const char* testname = "all";

    if (argc == 2) {
        testname = argv[1];
    }

    if (strcmp(testname, "dummy") == 0) {
        printf("Running dummy test...\n");
        test_dummy();
        printf("Dummy test passed!\n");
    } else if (strcmp(testname, "all") == 0) {
        printf("Running all unit tests for game.h...\n");

        test_game_new();
        printf("test_game_new passed.\n");

        test_game_new_empty();
        printf("test_game_new_empty passed.\n");

        test_game_copy();
        printf("test_game_copy passed.\n");

        test_game_equal();
        printf("test_game_equal passed.\n");

        test_game_delete();
        printf("test_game_delete passed.\n");

        test_game_set_square();
        printf("test_game_set_square passed.\n");

        test_game_get_square();
        printf("test_game_get_square passed.\n");

        test_game_new_empty_rectangular();
        printf("test_game_new_empty_rectangular passed.\n");

        test_game_set_get_rectangular();
        printf("test_game_set_get_rectangular passed.\n");

        printf("All tests passed successfully!\n");
    } else {
        fprintf(stderr, "Unknown test: %s\n", testname);
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
