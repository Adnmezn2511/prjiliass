#include "game_ext.h"
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include "game.h"
#include "game_struct.h"

/**
 * @brief Crée un nouveau coup (move) pour l’historique undo/redo.
 *
 * Alloue et initialise une structure move_s contenant :
 * - la position (i, j),
 * - la valeur avant le coup,
 * - la valeur après le coup.
 *
 * @param i Ligne de la case modifiée.
 * @param j Colonne de la case modifiée.
 * @param before Valeur avant modification.
 * @param after Valeur après modification.
 *
 * @return Un pointeur vers le move créé, ou NULL en cas d’échec d’allocation.
 */

static struct move_s* new_move(uint i, uint j, square before, square after)
{
    struct move_s* m = malloc(sizeof(*m));
    if (!m)
        return NULL;
    m->i      = i;
    m->j      = j;
    m->before = before;
    m->after  = after;
    m->next   = NULL;
    return m;
}
/**
 * @brief Libère une pile chaînée de coups (undo ou redo).
 *
 * Parcourt la pile et libère chaque structure move_s.
 *
 * @param stack Pointeur vers le sommet de la pile à libérer.
 */

static void free_stack(struct move_s* stack)
{
    while (stack) {
        struct move_s* tmp = stack;
        stack              = stack->next;
        free(tmp);
    }
}
/**
 * @brief Alloue la structure interne du jeu.
 *
 * Alloue :
 * - la structure game,
 * - la grille de cases,
 * - les tableaux de contraintes par ligne et colonne.
 *
 * Les piles undo/redo sont initialisées à NULL.
 * Le contenu de la grille n’est pas initialisé ici.
 *
 * @param rows Nombre de lignes.
 * @param cols Nombre de colonnes.
 * @param wrapping Active ou non le wrapping.
 *
 * @return Un jeu alloué, ou NULL en cas d’échec d’allocation.
 */

static game alloc_game(uint rows, uint cols, bool wrapping)
{
    game g = malloc(sizeof(*g));
    if (!g)
        return NULL;

    g->nb_rows  = rows;
    g->nb_cols  = cols;
    g->wrapping = wrapping;

    g->squares      = malloc(rows * cols * sizeof(square));
    g->nb_tents_row = calloc(rows, sizeof(uint));
    g->nb_tents_col = calloc(cols, sizeof(uint));

    g->undo_stack = NULL;
    g->redo_stack = NULL;

    return g;
}
/**
 * @brief Crée un jeu vide (grille initialisée à EMPTY).
 *
 * @param rows Nombre de lignes.
 * @param cols Nombre de colonnes.
 * @param wrapping Active/désactive le wrapping.
 *
 * @return Un nouveau game dont toutes les cases sont EMPTY, ou NULL si échec.
 *
 * @note Assigné à Iliass Tadmouti.
 */
game game_new_empty_ext(uint rows, uint cols, bool wrapping)
{
    game g = alloc_game(rows, cols, wrapping);
    if (!g)
        return NULL;

    for (uint i = 0; i < rows * cols; i++)
        g->squares[i] = EMPTY;

    return g;
}
/**
 * @brief Crée un jeu à partir d'une grille et de contraintes données.
 *
 * Copie :
 * - la grille initiale (squares)
 * - le nombre de tentes attendues par ligne (rows_tents)
 * - le nombre de tentes attendues par colonne (cols_tents)
 *
 * @param rows Nombre de lignes.
 * @param cols Nombre de colonnes.
 * @param squares Tableau de taille rows*cols contenant la grille initiale.
 * @param rows_tents Tableau de taille rows (tentes attendues par ligne).
 * @param cols_tents Tableau de taille cols (tentes attendues par colonne).
 * @param wrapping Active/désactive le wrapping.
 *
 * @return Un nouveau game initialisé, ou NULL si échec.
 *
 */
game game_new_ext(uint rows, uint cols, square* squares, uint* rows_tents, uint* cols_tents,
                  bool wrapping)
{
    game g = alloc_game(rows, cols, wrapping);
    if (!g)
        return NULL;

    memcpy(g->squares, squares, rows * cols * sizeof(square));
    memcpy(g->nb_tents_row, rows_tents, rows * sizeof(uint));
    memcpy(g->nb_tents_col, cols_tents, cols * sizeof(uint));

    return g;
}
/**
 * @brief Retourne le nombre de lignes du jeu.
 *
 * @param g Un jeu constant.
 * @return Le nombre de lignes.
 */
uint game_nb_rows(cgame g)
{
    return g->nb_rows;
}
/**
 * @brief Retourne le nombre de colonnes du jeu.
 *
 * @param g Un jeu constant.
 * @return Le nombre de colonnes.
 */
uint game_nb_cols(cgame g)
{
    return g->nb_cols;
}
/**
 * @brief Indique si le wrapping est activé.
 *
 * Si wrapping = true, les bords de la grille se "touchent".
 *
 * @param g Un jeu constant (non modifié).
 * @return true si wrapping est activé, sinon false.
 *
 */
bool game_is_wrapping(cgame g)
{
    return g->wrapping;
}
/**
 * @brief Joue un coup sur la grille et l’enregistre dans l’historique.
 *
 * Modifie la case (i, j) en plaçant la valeur s.
 * Le coup est ajouté à la pile undo.
 * La pile redo est vidée.
 *
 * @param g Le jeu à modifier.
 * @param i Ligne de la case.
 * @param j Colonne de la case.
 * @param s Valeur à placer.
 *
 * @pre g != NULL.
 */

void game_play_move(game g, uint i, uint j, square s)
{
    square before = g->squares[i * g->nb_cols + j];
    if (before == s)
        return;

    struct move_s* m               = new_move(i, j, before, s);
    g->squares[i * g->nb_cols + j] = s;

    m->next       = g->undo_stack;
    g->undo_stack = m;

    free_stack(g->redo_stack);
    g->redo_stack = NULL;
}
/**
 * @brief Annule le dernier coup (undo).
 *
 * - Restaure la valeur "before" du dernier move.
 * - Déplace ce move de undo_stack vers redo_stack.
 *
 * @param g Le jeu à modifier.
 *
 * @pre g != NULL.
 * @note Si la pile undo est vide, la fonction ne fait rien.
 *
 */
void game_undo(game g)
{
    if (!g || !g->undo_stack)
        return;

    struct move_s* m = g->undo_stack;
    g->undo_stack    = m->next;

    g->squares[m->i * g->nb_cols + m->j] = m->before;

    m->next       = g->redo_stack;
    g->redo_stack = m;
}
/**
 * @brief Rejoue le dernier coup annulé (redo).
 *
 * - Restaure la valeur "after" du move.
 * - Déplace ce move de redo_stack vers undo_stack.
 *
 * @param g Le jeu à modifier.
 *
 * @pre g != NULL.
 * @note Si la pile redo est vide, la fonction ne fait rien.
 *
 * @note Assigné à Wassim El Khou.
 */
void game_redo(game g)
{
    if (!g || !g->redo_stack)
        return;

    struct move_s* m = g->redo_stack;
    g->redo_stack    = m->next;

    g->squares[m->i * g->nb_cols + m->j] = m->after;

    m->next       = g->undo_stack;
    g->undo_stack = m;
}
/**
 * @brief Libère toute la mémoire du jeu.
 *
 * Libère les piles undo/redo, les tableaux
 * et la structure game.
 *
 * @param g Le jeu à supprimer.
 */

void game_delete(game g)
{
    if (!g)
        return;

    free_stack(g->undo_stack);
    free_stack(g->redo_stack);

    free(g->squares);
    free(g->nb_tents_row);
    free(g->nb_tents_col);
    free(g);
}
