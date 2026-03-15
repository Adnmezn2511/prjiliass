#include <stdio.h>
#include <stdlib.h>
#include "game.h"
#include "game_aux.h"
#include "game_ext.h"
#include "game_tools.h"

int main(int argc, char* argv[])
{
    game g;

    if (argc > 1) {
        g = game_load(argv[1]);
        if (!g) {
            printf("Erreur chargement fichier\n");
            return EXIT_FAILURE;
        }
    } else {
        g = game_default();
    }

    int sortie = 0;

    while (!game_won(g) && !sortie) {
        game_print(g);

        char s;
        scanf(" %c", &s);

        if (s == 'h') {
            printf("Commandes :\n");
            printf("t i j : tente\n");
            printf("g i j : herbe\n");
            printf("e i j : vide\n");
            printf("r : restart\n");
            printf("f : fill grass\n");
            printf("z : undo\n");
            printf("y : redo\n");
            printf("s filename : sauvegarder\n");
            printf("q : quitter\n");
        }

        else if (s == 't' || s == 'g' || s == 'e') {
            int i, j;
            scanf("%d %d", &i, &j);

            if (s == 't')
                game_play_move(g, i, j, TENT);
            else if (s == 'g')
                game_play_move(g, i, j, GRASS);
            else
                game_play_move(g, i, j, EMPTY);
        }

        else if (s == 'r') {
            game_restart(g);
        }

        else if (s == 'f') {
            game_fill_grass(g);
        }

        else if (s == 'z') {
            game_undo(g);
        }

        else if (s == 'y') {
            game_redo(g);
        }

        else if (s == 's') {
            char filename[256];
            scanf("%255s", filename);
            game_save(g, filename);

        }

        else if (s == 'q') {
            sortie = 1;
        }
    }

    game_print(g);

    if (!sortie)
        printf("Congratulations!\n");

    game_delete(g);

    return EXIT_SUCCESS;
}