#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "game.h"
#include "game_aux.h"
#include "game_tools.h"

int main(int argc, char* argv[])
{
    if (argc < 3) {
        fprintf(stderr, "Usage: %s <option> <input> [output]\n", argv[0]);
        return EXIT_FAILURE;
    }

    char* option = argv[1];
    char* input  = argv[2];
    char* output = (argc >= 4) ? argv[3] : NULL;

    game g = game_load(input);
    if (!g) {
        fprintf(stderr, "Error: cannot load file %s\n", input);
        return EXIT_FAILURE;
    }

    if (strcmp(option, "-s") == 0) {
        if (!game_solve(g)) {
            game_delete(g);
            return EXIT_FAILURE;
        }
        if (output)
            game_save(g, output);
        else
            game_print(g);

    } else if (strcmp(option, "-c") == 0) {
        uint n = game_nb_solutions(g);
        if (output) {
            FILE* f = fopen(output, "w");
            if (!f) {
                game_delete(g);
                return EXIT_FAILURE;
            }
            fprintf(f, "%u\n", n);
            fclose(f);
        } else {
            printf("%u\n", n);
        }
    } else {
        fprintf(stderr, "Unknown option %s\n", option);
        game_delete(g);
        return EXIT_FAILURE;
    }

    game_delete(g);
    return EXIT_SUCCESS;
}