#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game.h"
#include "game_aux.h"
#include "game_ext.h"

/*
 * Test dummy : ne fait rien, réussit toujours
 */
int test_dummy(void)
{
    return EXIT_SUCCESS;
}

/*
 * Tests sur les nombres de tentes ATTENDUS (expected)
 * pour le jeu par défaut (game_default).
 *
 * Rappel du dessin dans game_aux.h :
 *
 *    01234567
 *    --------
 * 0 |x    xx | 1
 * 1 |        | 2
 * 2 |      x | 1
 * 3 |x  x    | 2
 * 4 |     x  | 2
 * 5 |   x    | 0
 * 6 |        | 1
 * 7 | xx  xx | 3
 *    --------
 *    30212121
 *
 * → Contraintes par LIGNE :  [1,2,1,2,2,0,1,3]
 * → Contraintes par COLONNE : [3,0,2,1,2,1,2,1]
 */

/* ---------- expected_nb_tents_row ---------- */
bool test_expected_nb_tents_row(void)
{
    game g = game_default();
    if (!g) {
        fprintf(stderr, "game_default() returned NULL\n");
        return false;
    }

    unsigned int expected_row[8] = {1, 2, 1, 2, 2, 0, 1, 3};
    bool         ok              = true;

    for (unsigned int i = 0; i < 8; i++) {
        unsigned int v = game_get_expected_nb_tents_row(g, i);
        if (v != expected_row[i]) {
            fprintf(stderr, "expected_nb_tents_row: row %u -> got %u, expected %u\n", i, v,
                    expected_row[i]);
            ok = false;
        }
    }

    game_delete(g);
    return ok;
}

/* ---------- expected_nb_tents_col ---------- */
bool test_expected_nb_tents_col(void)
{
    game g = game_default();
    if (!g) {
        fprintf(stderr, "game_default() returned NULL\n");
        return false;
    }

    unsigned int expected_col[8] = {3, 0, 2, 1, 2, 1, 2, 1};
    bool         ok              = true;

    for (unsigned int j = 0; j < 8; j++) {
        unsigned int v = game_get_expected_nb_tents_col(g, j);
        if (v != expected_col[j]) {
            fprintf(stderr, "expected_nb_tents_col: col %u -> got %u, expected %u\n", j, v,
                    expected_col[j]);
            ok = false;
        }
    }

    game_delete(g);
    return ok;
}

/* ---------- expected_nb_tents_all ---------- */
bool test_expected_nb_tents_all(void)
{
    game g = game_default();
    if (!g) {
        fprintf(stderr, "game_default() returned NULL\n");
        return false;
    }

    // Somme des contraintes par ligne : 1+2+1+2+2+0+1+3 = 12
    unsigned int expected_total = 12;
    unsigned int v              = game_get_expected_nb_tents_all(g);

    if (v != expected_total) {
        fprintf(stderr, "expected_nb_tents_all: got %u, expected %u\n", v, expected_total);
        game_delete(g);
        return false;
    }

    game_delete(g);
    return true;
}

bool test_game_get_current_nb_tents(void)
{
    game g = game_new_empty();

    // Test 1: Vérifier avec un jeu vide
    bool test_empty_row = (game_get_current_nb_tents_row(g, 0) == 0);
    bool test_empty_col = (game_get_current_nb_tents_col(g, 0) == 0);

    // Test 2: Placer des tentes et vérifier toutes les lignes et colonnes
    game_play_move(g, 0, 0, TENT);
    game_play_move(g, 0, 2, TENT);
    game_play_move(g, 0, 4, TENT);
    game_play_move(g, 1, 0, TENT);
    game_play_move(g, 3, 5, TENT);
    game_play_move(g, 7, 7, TENT);

    // Vérifier TOUTES les lignes
    bool test_row0 = (game_get_current_nb_tents_row(g, 0) == 3);
    bool test_row1 = (game_get_current_nb_tents_row(g, 1) == 1);
    bool test_row2 = (game_get_current_nb_tents_row(g, 2) == 0);
    bool test_row3 = (game_get_current_nb_tents_row(g, 3) == 1);
    bool test_row4 = (game_get_current_nb_tents_row(g, 4) == 0);
    bool test_row5 = (game_get_current_nb_tents_row(g, 5) == 0);
    bool test_row6 = (game_get_current_nb_tents_row(g, 6) == 0);
    bool test_row7 = (game_get_current_nb_tents_row(g, 7) == 1);

    // Vérifier TOUTES les colonnes
    bool test_col0 = (game_get_current_nb_tents_col(g, 0) == 2);
    bool test_col1 = (game_get_current_nb_tents_col(g, 1) == 0);
    bool test_col2 = (game_get_current_nb_tents_col(g, 2) == 1);
    bool test_col3 = (game_get_current_nb_tents_col(g, 3) == 0);
    bool test_col4 = (game_get_current_nb_tents_col(g, 4) == 1);
    bool test_col5 = (game_get_current_nb_tents_col(g, 5) == 1);
    bool test_col6 = (game_get_current_nb_tents_col(g, 6) == 0);
    bool test_col7 = (game_get_current_nb_tents_col(g, 7) == 1);

    // Test 3: Remplacer une tente par GRASS et vérifier
    game_play_move(g, 0, 0, GRASS);
    bool test_after_remove_row = (game_get_current_nb_tents_row(g, 0) == 2);
    bool test_after_remove_col = (game_get_current_nb_tents_col(g, 0) == 1);

    // Test 4: Remplacer une tente par EMPTY et vérifier
    game_play_move(g, 0, 2, EMPTY);
    bool test_after_empty_row = (game_get_current_nb_tents_row(g, 0) == 1);
    bool test_after_empty_col = (game_get_current_nb_tents_col(g, 2) == 0);

    game_delete(g);

    return test_empty_row && test_empty_col && test_row0 && test_row1 && test_row2 && test_row3 &&
           test_row4 && test_row5 && test_row6 && test_row7 && test_col0 && test_col1 &&
           test_col2 && test_col3 && test_col4 && test_col5 && test_col6 && test_col7 &&
           test_after_remove_row && test_after_remove_col && test_after_empty_row &&
           test_after_empty_col;
}

/* ---------- set_expected_nb_tents_row ---------- */
/* Teste game_set_expected_nb_tents_row en modifiant une contrainte de ligne */
bool test_set_expected_nb_tents_row(void)
{
    game g = game_default();
    if (!g) {
        fprintf(stderr, "game_default() returned NULL in test_set_expected_nb_tents_row\n");
        return false;
    }

    bool ok = true;

    // on teste par exemple sur la ligne 0
    uint i       = 0;
    uint old_val = game_get_expected_nb_tents_row(g, i);
    uint new_val = (old_val + 1) % 9; // valeur différente mais raisonnable (< 9)

    game_set_expected_nb_tents_row(g, i, new_val);
    uint v = game_get_expected_nb_tents_row(g, i);

    if (v != new_val) {
        fprintf(stderr, "set_expected_nb_tents_row: row %u -> got %u, expected %u\n", i, v,
                new_val);
        ok = false;
    }

    game_delete(g);
    return ok;
}

/* ---------- set_expected_nb_tents_col ---------- */
/* Teste game_set_expected_nb_tents_col en modifiant une contrainte de colonne */
bool test_set_expected_nb_tents_col(void)
{
    game g = game_default();
    if (!g) {
        fprintf(stderr, "game_default() returned NULL in test_set_expected_nb_tents_col\n");
        return false;
    }

    bool ok = true;

    // on teste par exemple sur la colonne 0
    uint j       = 0;
    uint old_val = game_get_expected_nb_tents_col(g, j);
    uint new_val = (old_val + 1) % 9; // valeur différente mais raisonnable (< 9)

    game_set_expected_nb_tents_col(g, j, new_val);
    uint v = game_get_expected_nb_tents_col(g, j);

    if (v != new_val) {
        fprintf(stderr, "set_expected_nb_tents_col: col %u -> got %u, expected %u\n", j, v,
                new_val);
        ok = false;
    }

    game_delete(g);
    return ok;
}
bool test_game_won_rectangular(void)
{
    square squares[6] = {TREE, TENT, EMPTY, EMPTY, EMPTY, EMPTY};

    uint rows[2] = {1, 0};
    uint cols[3] = {0, 1, 0};

    game g  = game_new_ext(2, 3, squares, rows, cols, false);
    bool ok = game_won(g);

    game_delete(g);
    return ok;
}

/* ---------- main ---------- */
int main(int argc, char* argv[])
{
    /* Cas spécial : le test "dummy" appelé par CTest */
    if (argc >= 2 && strcmp(argv[1], "dummy") == 0) {
        return test_dummy();
    }

    /* Sinon, on lance tous les tests de ta partie */
    bool ok = true;

    ok = ok && test_expected_nb_tents_row();
    ok = ok && test_expected_nb_tents_col();
    ok = ok && test_expected_nb_tents_all();
    ok = ok && test_game_get_current_nb_tents();
    ok = ok && test_set_expected_nb_tents_row();
    ok = ok && test_set_expected_nb_tents_col();
    ok = ok && test_game_won_rectangular();

    if (ok) {
        printf("All itadmouti tests passed\n");
        return EXIT_SUCCESS;
    } else {
        printf("Some itadmouti tests failed\n");
        return EXIT_FAILURE;
    }
}
