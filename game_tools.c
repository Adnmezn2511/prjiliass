#include "game_tools.h"

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "game.h"
#include "game_aux.h"
#include "game_ext.h"

#define MAX_TRIES 2000

static bool read_uint(FILE* f, uint* out)
{
    return fscanf(f, "%u", out) == 1;
}

static bool read_int(FILE* f, int* out)
{
    return fscanf(f, "%d", out) == 1;
}

static bool read_char(FILE* f, char* out)
{
    return fscanf(f, " %c", out) == 1;
}

static bool char_to_square_checked(char c, square* s)
{
    switch (c) {
        case 'E':
            *s = EMPTY;
            return true;
        case 'X':
            *s = TREE;
            return true;
        case 'T':
            *s = TENT;
            return true;
        case 'G':
            *s = GRASS;
            return true;
        case 'B':
            *s = BIGTREE;
            return true;
        default:
            return false;
    }
}

static char square_to_char(square s)
{
    switch (s) {
        case EMPTY:
            return 'E';
        case TREE:
            return 'X';
        case TENT:
            return 'T';
        case GRASS:
            return 'G';
        case BIGTREE:
            return 'B';
        default:
            return 'E';
    }
}

static void set_expected_from_current_tents(game g)
{
    uint rows = game_nb_rows(g);
    uint cols = game_nb_cols(g);

    for (uint i = 0; i < rows; i++)
        game_set_expected_nb_tents_row(g, i, 0);
    for (uint j = 0; j < cols; j++)
        game_set_expected_nb_tents_col(g, j, 0);

    for (uint i = 0; i < rows; i++) {
        for (uint j = 0; j < cols; j++) {
            if (game_get_square(g, i, j) == TENT) {
                game_set_expected_nb_tents_row(g, i, game_get_expected_nb_tents_row(g, i) + 1);
                game_set_expected_nb_tents_col(g, j, game_get_expected_nb_tents_col(g, j) + 1);
            }
        }
    }
}

game game_load(char* filename)
{
    if (!filename)
        return NULL;

    FILE* f = fopen(filename, "r");
    if (!f)
        return NULL;

    uint nb_rows, nb_cols;
    int  wrapping_int;

    if (!read_uint(f, &nb_rows) || !read_uint(f, &nb_cols) || !read_int(f, &wrapping_int)) {
        fclose(f);
        return NULL;
    }

    bool wrapping = (wrapping_int != 0);

    game g = game_new_empty_ext(nb_rows, nb_cols, wrapping);
    if (!g) {
        fclose(f);
        return NULL;
    }

    for (uint i = 0; i < nb_rows; i++) {
        uint val;
        if (!read_uint(f, &val)) {
            game_delete(g);
            fclose(f);
            return NULL;
        }
        game_set_expected_nb_tents_row(g, i, val);
    }

    for (uint j = 0; j < nb_cols; j++) {
        uint val;
        if (!read_uint(f, &val)) {
            game_delete(g);
            fclose(f);
            return NULL;
        }
        game_set_expected_nb_tents_col(g, j, val);
    }

    for (uint i = 0; i < nb_rows; i++) {
        for (uint j = 0; j < nb_cols; j++) {
            char   c;
            square s;
            if (!read_char(f, &c) || !char_to_square_checked(c, &s)) {
                game_delete(g);
                fclose(f);
                return NULL;
            }
            game_set_square(g, i, j, s);
        }
    }

    fclose(f);
    return g;
}

void game_save(cgame g, char* filename)
{
    if (!g || !filename)
        return;

    FILE* f = fopen(filename, "w");
    if (!f)
        return;

    uint h = game_nb_rows(g);
    uint w = game_nb_cols(g);

    fprintf(f, "%u %u %u\n", h, w, game_is_wrapping(g) ? 1 : 0);

    for (uint i = 0; i < h; i++) {
        if (i > 0)
            fprintf(f, " ");
        fprintf(f, "%u", game_get_expected_nb_tents_row(g, i));
    }
    fprintf(f, "\n");

    for (uint j = 0; j < w; j++) {
        if (j > 0)
            fprintf(f, " ");
        fprintf(f, "%u", game_get_expected_nb_tents_col(g, j));
    }
    fprintf(f, "\n");

    for (uint i = 0; i < h; i++) {
        for (uint j = 0; j < w; j++) {
            fprintf(f, "%c", square_to_char(game_get_square(g, i, j)));
        }
        fprintf(f, "\n");
    }

    fclose(f);
}

static bool inside(cgame g, int i, int j)
{
    if (game_is_wrapping(g))
        return true;
    return (i >= 0 && j >= 0 && i < (int) game_nb_rows(g) && j < (int) game_nb_cols(g));
}

static bool project_coord(cgame g, int i, int j, uint* oi, uint* oj)
{
    int rows = (int) game_nb_rows(g);
    int cols = (int) game_nb_cols(g);

    if (game_is_wrapping(g)) {
        i   = ((i % rows) + rows) % rows;
        j   = ((j % cols) + cols) % cols;
        *oi = (uint) i;
        *oj = (uint) j;
        return true;
    }

    if (!inside(g, i, j))
        return false;

    *oi = (uint) i;
    *oj = (uint) j;
    return true;
}

static bool can_place_tent(cgame g, uint i, uint j)
{
    if (game_get_square(g, i, j) != EMPTY)
        return false;
    if (game_is_neigh(g, i, j, TENT, true))
        return false;
    return true;
}

static bool try_place_tree(game g, uint i, uint j)
{
    if (game_get_square(g, i, j) != EMPTY)
        return false;

    int di[4] = {-1, 1, 0, 0};
    int dj[4] = {0, 0, -1, 1};

    int  k  = rand() % 4;
    int  ti = (int) i + di[k];
    int  tj = (int) j + dj[k];
    uint tui, tuj;

    if (!project_coord(g, ti, tj, &tui, &tuj))
        return false;
    if (!can_place_tent(g, tui, tuj))
        return false;

    game_set_square(g, i, j, TREE);
    game_set_square(g, tui, tuj, TENT);
    return true;
}

static bool try_place_bigtree(game g, uint i, uint j)
{
    if (game_get_square(g, i, j) != EMPTY)
        return false;

    int di[4] = {-1, 1, 0, 0};
    int dj[4] = {0, 0, -1, 1};

    int k1 = rand() % 4;
    int k2 = (k1 + 2) % 4;

    int  t1i = (int) i + di[k1];
    int  t1j = (int) j + dj[k1];
    int  t2i = (int) i + di[k2];
    int  t2j = (int) j + dj[k2];
    uint t1ui, t1uj, t2ui, t2uj;

    if (!project_coord(g, t1i, t1j, &t1ui, &t1uj) || !project_coord(g, t2i, t2j, &t2ui, &t2uj))
        return false;

    if (t1ui == t2ui && t1uj == t2uj)
        return false;
    if (!can_place_tent(g, t1ui, t1uj))
        return false;
    if (!can_place_tent(g, t2ui, t2uj))
        return false;

    game_set_square(g, t1ui, t1uj, TENT);
    if (game_is_neigh(g, t2ui, t2uj, TENT, true)) {
        game_set_square(g, t1ui, t1uj, EMPTY);
        return false;
    }

    game_set_square(g, i, j, BIGTREE);
    game_set_square(g, t2ui, t2uj, TENT);
    return true;
}

game game_random(uint nb_rows, uint nb_cols, bool wrapping, uint nb_trees, uint nb_bigtrees,
                 bool solution)
{
    game g = game_new_empty_ext(nb_rows, nb_cols, wrapping);
    if (!g)
        return NULL;

    uint placed_trees = 0;
    for (uint tries = 0; tries < MAX_TRIES && placed_trees < nb_trees; tries++) {
        uint i = rand() % nb_rows;
        uint j = rand() % nb_cols;
        if (try_place_tree(g, i, j))
            placed_trees++;
    }

    uint placed_big = 0;
    for (uint tries = 0; tries < MAX_TRIES && placed_big < nb_bigtrees; tries++) {
        uint i = rand() % nb_rows;
        uint j = rand() % nb_cols;
        if (try_place_bigtree(g, i, j))
            placed_big++;
    }

    set_expected_from_current_tents(g);

    if (solution) {
        game_fill_grass(g);
    } else {
        for (uint i = 0; i < nb_rows; i++) {
            for (uint j = 0; j < nb_cols; j++) {
                square s = game_get_square(g, i, j);
                if (s == TENT || s == GRASS)
                    game_set_square(g, i, j, EMPTY);
            }
        }
    }

    return g;
}

static bool can_still_win(cgame g)
{
    uint rows = game_nb_rows(g);
    uint cols = game_nb_cols(g);

    for (uint i = 0; i < rows; i++) {
        if (game_get_current_nb_tents_row(g, i) > game_get_expected_nb_tents_row(g, i))
            return false;
    }
    for (uint j = 0; j < cols; j++) {
        if (game_get_current_nb_tents_col(g, j) > game_get_expected_nb_tents_col(g, j))
            return false;
    }
    return true;
}

static uint solve_rec(game g, uint pos, bool stop)
{
    uint rows = game_nb_rows(g);
    uint cols = game_nb_cols(g);

    if (pos == rows * cols) {
        if (game_won(g))
            return 1;
        return 0;
    }

    if (!can_still_win(g))
        return 0;

    uint i = pos / cols;
    uint j = pos % cols;

    square s = game_get_square(g, i, j);

    if (s == TREE || s == BIGTREE)
        return solve_rec(g, pos + 1, stop);

    uint count = 0;

    square options[2] = {TENT, GRASS};

    for (int k = 0; k < 2; k++) {
        game_set_square(g, i, j, options[k]);

        uint res = solve_rec(g, pos + 1, stop);

        if (stop && res > 0)
            return 1;
        game_set_square(g, i, j, s);

        count += res;
    }

    return count;
}

bool game_solve(game g)
{
    game copy = game_copy(g);
    if (!copy)
        return false;

    uint rows = game_nb_rows(copy);
    uint cols = game_nb_cols(copy);
    for (uint i = 0; i < rows; i++) {
        for (uint j = 0; j < cols; j++) {
            square s = game_get_square(copy, i, j);
            if (s != TREE && s != BIGTREE) {
                game_set_square(copy, i, j, EMPTY);
            }
        }
    }

    uint found = solve_rec(copy, 0, true);

    if (found > 0) {
        for (uint i = 0; i < rows; i++) {
            for (uint j = 0; j < cols; j++) {
                game_set_square(g, i, j, game_get_square(copy, i, j));
            }
        }
    }

    game_delete(copy);
    return found > 0;
}

uint game_nb_solutions(cgame g)
{
    game copy = game_copy(g);
    if (!copy)
        return 0;

    uint rows = game_nb_rows(copy);
    uint cols = game_nb_cols(copy);
    for (uint i = 0; i < rows; i++) {
        for (uint j = 0; j < cols; j++) {
            square s = game_get_square(copy, i, j);
            if (s != TREE && s != BIGTREE)
                game_set_square(copy, i, j, EMPTY);
        }
    }

    uint n = solve_rec(copy, 0, false);

    game_delete(copy);

    return n;
}
