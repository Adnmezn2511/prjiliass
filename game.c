#include "game.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "game_aux.h"
#include "game_ext.h"
#include "game_struct.h"
/**
 * @brief Libère une pile de coups (undo ou redo).
 *
 * Parcourt la pile chaînée de coups et libère chaque élément.
 *
 * @param stack Pointeur vers le sommet de la pile à libérer.
 */

static void clear_stack(struct move_s* stack)
{
    while (stack) {
        struct move_s* tmp = stack;
        stack              = stack->next;
        free(tmp);
    }
}
/**
 * @brief Crée un jeu standard (taille DEFAULT_SIZE, sans wrapping).
 *
 * Cette fonction est une version "simple" qui appelle game_new_ext()
 * avec la taille par défaut et wrapping = false.
 *
 * @param squares Grille initiale (DEFAULT_SIZE * DEFAULT_SIZE).
 * @param rows Tableau des tentes attendues par ligne (DEFAULT_SIZE).
 * @param cols Tableau des tentes attendues par colonne (DEFAULT_SIZE).
 *
 * @return Un nouveau jeu, ou NULL si erreur d’allocation.
 */
game game_new(square* squares, uint* rows, uint* cols)
{
    return game_new_ext(DEFAULT_SIZE, DEFAULT_SIZE, squares, rows, cols, false);
}
/**
 * @brief Crée un jeu vide standard (DEFAULT_SIZE, sans wrapping).
 *
 * Appelle game_new_empty_ext() avec la taille par défaut.
 *
 * @return Un nouveau jeu vide, ou NULL si erreur d’allocation.
 */
game game_new_empty(void)
{
    return game_new_empty_ext(DEFAULT_SIZE, DEFAULT_SIZE, false);
}
/**
 * @brief Crée une copie d’un jeu existant.
 *
 * Copie la grille, les contraintes (tentes par ligne/colonne)
 * et l’option wrapping.
 *
 * @param g Jeu à copier (constant).
 * @return Une copie du jeu, ou NULL si g est NULL ou en cas d'erreur.
 */
game game_copy(cgame g)
{
    if (!g)
        return NULL;

    return game_new_ext(g->nb_rows, g->nb_cols, g->squares, g->nb_tents_row, g->nb_tents_col,
                        g->wrapping);
}

/**
 * @brief Compare deux jeux (égalité).
 *
 * Deux jeux sont égaux si :
 * - mêmes dimensions (rows/cols)
 * - même wrapping
 * - même contenu de grille (toutes les cases identiques)
 *
 * @param g1 Premier jeu.
 * @param g2 Deuxième jeu.
 * @return true si les jeux sont identiques, sinon false.
 */
bool game_equal(cgame g1, cgame g2)
{
    if (!g1 || !g2)
        return false;

    if (g1->nb_rows != g2->nb_rows)
        return false;
    if (g1->nb_cols != g2->nb_cols)
        return false;
    if (g1->wrapping != g2->wrapping)
        return false;

    for (uint i = 0; i < g1->nb_rows * g1->nb_cols; i++)
        if (g1->squares[i] != g2->squares[i])
            return false;

    return true;
}

/**
 * @brief Modifie la valeur d’une case (i, j).
 *
 * Si les indices sont hors limites ou si g est NULL, la fonction ne fait rien.
 *
 * @param g Jeu à modifier.
 * @param i Ligne.
 * @param j Colonne.
 * @param s Nouvelle valeur à mettre dans la case.
 */
void game_set_square(game g, uint i, uint j, square s)
{
    if (g == NULL || i >= g->nb_rows || j >= g->nb_cols) {
        return;
    }
    g->squares[i * g->nb_cols + j] = s;
}
/**
 * @brief Renvoie la valeur d’une case (i, j) de la grille.
 *
 * Si le jeu est NULL ou si les indices sont hors limites,
 * la fonction renvoie EMPTY.
 *
 * @param g Le jeu (constant).
 * @param i Ligne.
 * @param j Colonne.
 * @return La valeur de la case ou EMPTY si invalide.
 */

square game_get_square(cgame g, uint i, uint j)
{
    if (g == NULL || i >= g->nb_rows || j >= g->nb_cols) {
        return EMPTY;
    }
    return g->squares[i * g->nb_cols + j];
}
/**
 * @brief Modifie le nombre de tentes attendues sur une ligne.
 *
 * Ne fait rien si le jeu est NULL ou si l’indice est invalide.
 *
 * @param g Le jeu à modifier.
 * @param i Indice de la ligne.
 * @param nb_tents Nombre de tentes attendues.
 */

void game_set_expected_nb_tents_row(game g, uint i, uint nb_tents)
{
    if (g == NULL || i >= g->nb_rows) {
        return;
    }
    g->nb_tents_row[i] = nb_tents;
}
/**
 * @brief Modifie le nombre de tentes attendues sur une colonne.
 *
 * Ne fait rien si le jeu est NULL ou si l’indice est invalide.
 *
 * @param g Le jeu à modifier.
 * @param j Indice de la colonne.
 * @param nb_tents Nombre de tentes attendues.
 */

void game_set_expected_nb_tents_col(game g, uint j, uint nb_tents)
{
    if (g == NULL || j >= g->nb_cols) {
        return;
    }
    g->nb_tents_col[j] = nb_tents;
}

/**
 * @brief Renvoie le nombre de tentes attendu sur une ligne donnée.
 *
 * @param g Le jeu
 * @param i L’indice de la ligne
 * @return Le nombre de tentes attendues sur la ligne i, ou 0 si invalide
 */
uint game_get_expected_nb_tents_row(cgame g, uint i)
{
    if (g == NULL || i >= g->nb_rows) {
        return 0;
    }
    return g->nb_tents_row[i];
}

/**
 * @brief Renvoie le nombre de tentes attendu sur une colonne donnée.
 *
 * @param g Le jeu
 * @param j L’indice de la colonne
 * @return Le nombre de tentes attendues sur la colonne j, ou 0 si invalide
 */

uint game_get_expected_nb_tents_col(cgame g, uint j)
{
    if (g == NULL || j >= g->nb_cols) {
        return 0;
    }
    return g->nb_tents_col[j];
}

/**
 * @brief Renvoie le nombre total de tentes attendues sur toute la grille.
 *
 * Cette valeur correspond à la somme des nombres de tentes attendues
 * sur chaque ligne.
 *
 * @param g Le jeu
 * @return Le nombre total de tentes attendues, ou 0 si le jeu est invalide
 */

uint game_get_expected_nb_tents_all(cgame g)
{
    if (g == NULL) {
        return 0;
    }

    uint total = 0;
    for (uint i = 0; i < g->nb_rows; i++) {
        total += g->nb_tents_row[i];
    }
    return total;
}
/**
 * @brief Renvoie le nombre actuel de tentes sur une ligne donnée.
 *
 * @param g Le jeu (constant).
 * @param i Indice de la ligne.
 * @return Nombre de tentes présentes sur la ligne, ou 0 si invalide.
 */

uint game_get_current_nb_tents_row(cgame g, uint i)
{
    if (g == NULL || i >= g->nb_rows) {
        return 0;
    }

    uint count = 0;
    for (uint j = 0; j < g->nb_cols; j++) {
        if (g->squares[i * g->nb_cols + j] == TENT) {
            count++;
        }
    }
    return count;
}
/**
 * @brief Renvoie le nombre actuel de tentes sur une colonne donnée.
 *
 * @param g Le jeu (constant).
 * @param j Indice de la colonne.
 * @return Nombre de tentes présentes sur la colonne, ou 0 si invalide.
 */

uint game_get_current_nb_tents_col(cgame g, uint j)
{
    if (g == NULL || j >= g->nb_cols) {
        return 0;
    }

    uint count = 0;
    for (uint i = 0; i < g->nb_rows; i++) {
        if (g->squares[i * g->nb_cols + j] == TENT) {
            count++;
        }
    }
    return count;
}
/**
 * @brief Renvoie le nombre total de tentes actuellement placées.
 *
 * @param g Le jeu (constant).
 * @return Nombre total de tentes présentes dans la grille.
 */

uint game_get_current_nb_tents_all(cgame g)
{
    if (g == NULL) {
        return 0;
    }

    uint total = 0;
    for (uint i = 0; i < g->nb_rows; i++) {
        for (uint j = 0; j < g->nb_cols; j++) {
            if (g->squares[i * g->nb_cols + j] == TENT) {
                total++;
            }
        }
    }
    return total;
}
/**
 * @brief Vérifie si un coup est valide.
 *
 * Vérifie que la case ciblée est dans la grille, qu’elle
 * n’est pas un arbre, et que la valeur demandée est autorisée.
 *
 * @param g Le jeu (constant).
 * @param i Ligne.
 * @param j Colonne.
 * @param s Valeur à placer.
 * @return true si le coup est valide, false sinon.
 */

bool game_check_move(cgame g, uint i, uint j, square s)
{
    if (g == NULL || i >= g->nb_rows || j >= g->nb_cols) {
        return false;
    }

    if (g->squares[i * g->nb_cols + j] == TREE) {
        return false;
    }

    if (s == TREE) {
        return false;
    }

    if (s != EMPTY && s != GRASS && s != TENT) {
        return false;
    }

    return true;
}
/**
 * @brief Indique si le jeu est gagné.
 *
 * Le jeu est considéré comme gagné si :
 * - le nombre de tentes par ligne correspond aux contraintes,
 * - le nombre de tentes par colonne correspond aux contraintes,
 * - aucune tente n’est adjacente (orthogonalement ou diagonalement) à une autre tente,
 * - chaque arbre (TREE) est adjacent à au moins une tente,
 * - chaque grand arbre (BIGTREE) est adjacent à exactement deux tentes.
 *
 * @param g Le jeu (constant).
 * @return true si le jeu est gagné, false sinon.
 */

bool game_won(cgame g)
{
    assert(g);

    uint h = g->nb_rows;
    uint w = g->nb_cols;

    for (uint i = 0; i < h; i++) {
        uint tents_in_row = 0;
        for (uint j = 0; j < w; j++) {
            if (game_get_square(g, i, j) == TENT)
                tents_in_row++;
        }
        if (tents_in_row != game_get_expected_nb_tents_row(g, i))
            return false;
    }

    for (uint j = 0; j < w; j++) {
        uint tents_in_col = 0;
        for (uint i = 0; i < h; i++) {
            if (game_get_square(g, i, j) == TENT)
                tents_in_col++;
        }
        if (tents_in_col != game_get_expected_nb_tents_col(g, j))
            return false;
    }
    direction dirs[8] = {UP, DOWN, LEFT, RIGHT, UP_LEFT, UP_RIGHT, DOWN_LEFT, DOWN_RIGHT};

    for (uint i = 0; i < h; i++) {
        for (uint j = 0; j < w; j++) {
            if (game_get_square(g, i, j) != TENT)
                continue;

            for (int d = 0; d < 8; d++) {
                uint ni, nj;
                if (game_get_adjacent_square(g, i, j, dirs[d], &ni, &nj)) {
                    if (game_get_square(g, ni, nj) == TENT)
                        return false;
                }
            }
        }
    }
    direction ortho[4] = {UP, DOWN, LEFT, RIGHT};

    for (uint i = 0; i < h; i++) {
        for (uint j = 0; j < w; j++) {
            square sq = game_get_square(g, i, j);

            if (sq != TREE && sq != BIGTREE)
                continue;

            int tent_count = 0;

            for (int d = 0; d < 4; d++) {
                uint ni, nj;
                if (game_get_adjacent_square(g, i, j, ortho[d], &ni, &nj)) {
                    if (game_get_square(g, ni, nj) == TENT)
                        tent_count++;
                }
            }

            if (sq == TREE && tent_count < 1)
                return false;

            if (sq == BIGTREE && tent_count != 2)
                return false;
        }
    }

    return true;
}

/**
 * @brief Remplit toutes les cases vides du jeu avec de l’herbe.
 *
 * Cette fonction parcourt l’intégralité de la grille et remplace chaque
 * case de type EMPTY par une case de type GRASS. Les autres types de cases
 * (TREE, TENT, etc.) ne sont pas modifiés.
 *
 * @param g Le jeu à modifier (ne doit pas être NULL).
 */

void game_fill_grass(game g)
{
    if (g == NULL) {
        return;
    }

    for (uint i = 0; i < g->nb_rows; i++) {
        for (uint j = 0; j < g->nb_cols; j++) {
            if (g->squares[i * g->nb_cols + j] == EMPTY) {
                g->squares[i * g->nb_cols + j] = GRASS;
            }
        }
    }
}
/**
 * @brief Réinitialise le jeu à son état initial.
 *
 * Cette fonction remet toutes les cases du plateau à EMPTY, à l’exception
 * des arbres (TREE) qui sont conservés. Elle efface également l’historique
 * des coups en libérant les piles undo et redo.
 *
 * @param g Le jeu à réinitialiser (ne doit pas être NULL).
 */

void game_restart(game g)
{
    if (g == NULL) {
        return;
    }
    for (uint i = 0; i < g->nb_rows; i++) {
        for (uint j = 0; j < g->nb_cols; j++) {
            if (g->squares[i * g->nb_cols + j] != TREE) {
                g->squares[i * g->nb_cols + j] = EMPTY;
            }
        }
    }
    clear_stack(g->undo_stack);
    clear_stack(g->redo_stack);
    g->undo_stack = NULL;
    g->redo_stack = NULL;
}