#include "game_aux.h"
#include <assert.h>
#include <stdio.h>
#include "game.h"
#include "game_ext.h"
#include "game_struct.h"

/**
 * @brief Affiche la grille du jeu en mode texte.
 *
 * Cette fonction affiche l’état actuel du jeu sur la sortie standard.
 * Chaque ligne de la grille est affichée avec son indice et le nombre
 * attendu de tentes pour cette ligne. Les indices des colonnes et le
 * nombre attendu de tentes par colonne sont également affichés.
 *
 * Symboles utilisés :
 *  - 'x' pour un arbre (TREE)
 *  - '*' pour une tente (TENT)
 *  - '-' pour de l’herbe (GRASS)
 *  - ' ' pour une case vide (EMPTY)
 *
 * @param g Le jeu à afficher (ne doit pas être NULL).
 */

void game_print(cgame g)
{
    if (!g)
        return;

    uint rows = game_nb_rows(g);
    uint cols = game_nb_cols(g);

    printf("   ");
    for (uint j = 0; j < cols; j++)
        printf("-");
    printf("\n");

    printf("   ");
    for (uint j = 0; j < cols; j++)
        printf("%u", game_get_expected_nb_tents_col(g, j));
    printf("\n");

    printf("   ");
    for (uint j = 0; j < cols; j++)
        printf("%u", j);
    printf("\n");

    printf("   ");
    for (uint j = 0; j < cols; j++)
        printf("-");
    printf("\n");

    for (uint i = 0; i < rows; i++) {
        printf("%u |", i);

        for (uint j = 0; j < cols; j++) {
            square s = game_get_square(g, i, j);
            char   c = ' ';

            if (s == TREE)
                c = 'x';
            else if (s == TENT)
                c = '*';
            else if (s == GRASS)
                c = '-';

            printf("%c", c);
        }

        printf("| %u\n", game_get_expected_nb_tents_row(g, i));
    }

    printf("   ");
    for (uint j = 0; j < cols; j++)
        printf("-");
    printf("\n");

    printf("   ");
    for (uint j = 0; j < cols; j++)
        printf("%u", game_get_expected_nb_tents_col(g, j));
    printf("\n");
}

/**
 * @brief Crée et retourne le jeu par défaut.
 *
 * Cette fonction construit la configuration par défaut du jeu (grille 8x8)
 * à partir de tableaux prédéfinis contenant les cases et le nombre attendu
 * de tentes par ligne et par colonne.
 *
 * @return Un nouveau jeu initialisé avec la configuration par défaut.
 */

game game_default(void)
{
    square squares[64] = {
        TREE,  EMPTY, EMPTY, EMPTY, EMPTY, TREE,  TREE,  EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY,
        EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, TREE,  EMPTY, TREE,  EMPTY,
        TREE,  EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, TREE,  EMPTY, EMPTY,
        EMPTY, EMPTY, EMPTY, TREE,  EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY,
        EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, TREE,  TREE,  EMPTY, EMPTY, TREE,  TREE,  EMPTY};

    uint tents_row[8] = {1, 2, 1, 2, 2, 0, 1, 3};
    uint tents_col[8] = {3, 0, 2, 1, 2, 1, 2, 1};

    return game_new(squares, tents_row, tents_col);
}

/**
 * @brief Crée et retourne la solution du jeu par défaut.
 *
 * Cette fonction crée le jeu par défaut puis remplit toutes les cases vides
 * (EMPTY) avec de l’herbe (GRASS), ce qui correspond à une solution complète
 * de la grille.
 *
 * @return Un nouveau jeu correspondant à la solution du jeu par défaut.
 */

game game_default_solution(void)
{
    game g = game_default();

    for (uint i = 0; i < DEFAULT_SIZE; i++) {
        for (uint j = 0; j < DEFAULT_SIZE; j++) {
            if (game_get_square(g, i, j) == EMPTY) {
                game_set_square(g, i, j, GRASS);
            }
        }
    }

    return g;
}

/**
 * @brief Calcule les coordonnées d’une case adjacente.
 *
 * À partir d’une case de coordonnées (i, j) et d’une direction donnée,
 * cette fonction calcule les coordonnées de la case voisine. Si l’option
 * de wrapping est activée, les bords de la grille se rejoignent. Sinon,
 * la fonction retourne false lorsque la case adjacente est hors de la grille.
 *
 * @param g Le jeu.
 * @param i Indice de ligne de la case courante.
 * @param j Indice de colonne de la case courante.
 * @param d Direction à suivre.
 * @param pi_next Pointeur pour stocker l’indice de ligne de la case adjacente.
 * @param pj_next Pointeur pour stocker l’indice de colonne de la case adjacente.
 *
 * @return true si la case adjacente existe, false sinon.
 */

bool game_get_adjacent_square(cgame g, uint i, uint j, direction d, uint* pi_next, uint* pj_next)
{
    assert(g != NULL);
    int di[9] = {0, -1, 1, 0, 0, -1, -1, 1, 1};
    int dj[9] = {0, 0, 0, -1, 1, -1, 1, -1, 1};

    int ni = (int) i + di[d];
    int nj = (int) j + dj[d];

    if (g->wrapping) {
        if (ni < 0)
            ni += g->nb_rows;
        if (ni >= (int) g->nb_rows)
            ni -= g->nb_rows;
        if (nj < 0)
            nj += g->nb_cols;
        if (nj >= (int) g->nb_cols)
            nj -= g->nb_cols;
    } else {
        if (ni < 0 || nj < 0 || ni >= (int) g->nb_rows || nj >= (int) g->nb_cols)
            return false;
    }

    *pi_next = (uint) ni;
    *pj_next = (uint) nj;
    return true;
}

/**
 * @brief Compte le nombre de voisins d’une case.
 */
uint game_nb_neigh(cgame g, uint i, uint j, square s, bool diag)
{
    assert(g != NULL);

    uint      count   = 0;
    direction dirs[4] = {UP, DOWN, LEFT, RIGHT};

    for (uint k = 0; k < 4; k++) {
        uint ni, nj;
        if (game_get_adjacent_square(g, i, j, dirs[k], &ni, &nj)) {
            if (game_get_square(g, ni, nj) == s)
                count++;
        }
    }

    if (diag) {
        direction dirs_diag[4] = {UP_LEFT, UP_RIGHT, DOWN_LEFT, DOWN_RIGHT};
        for (int k = 0; k < 4; k++) {
            uint ni, nj;
            if (game_get_adjacent_square(g, i, j, dirs_diag[k], &ni, &nj)) {
                if (game_get_square(g, ni, nj) == s)
                    count++;
            }
        }
    }

    return count;
}

/**
 * @brief Vérifie si une case possède au moins un voisin d’un type donné.
 */
bool game_is_neigh(cgame g, uint i, uint j, square s, bool diag)
{
    return game_nb_neigh(g, i, j, s, diag) > 0;
}
