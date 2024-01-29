#include <ncurses.h>
#include <stdlib.h>
#include <string.h>

void start_menu() {
    WINDOW *menu_win;
    int n_choices = 3;
    int c, i;
    int rows, cols;
    int selected = 0;
    // Create the items for the menu
    char *items[n_choices];
    items[0] = "        PLAY       ";
    items[1] = "   RECORD & LOGS   ";
    items[2] = "        EXIT       ";

    // Create the window for the menu
    getmaxyx(stdscr, rows, cols); // get the maximum number of rows and columns
    int menu_rows = n_choices + 20;
    int menu_cols = 100; // adjust this value based on the width of your menu
    int start_y = (rows - menu_rows) / 2;
    int start_x = (cols - menu_cols) / 2;
    menu_win = newwin(menu_rows, menu_cols, start_y, start_x); // create a new window for the menu in the center of the screen
    keypad(menu_win, TRUE);

    // Draw the ASCII art and the menu
    int ascii_art_lines = 8; // number of lines in your ASCII art
    int start_line = (menu_rows - ascii_art_lines - n_choices) / 2; // start drawing from this line to center the menu
    mvwprintw(menu_win, start_line++, (menu_cols - strlen(" _______  _______          _________ _")) / 2 - 3, "_______  _______          _________ _");
    mvwprintw(menu_win, start_line++, (menu_cols - strlen("(  ___  )(  ____ )|\\     /|\\__   __/( (    /|")) / 2, "(  ___  )(  ____ )|\\     /|\\__   __/( (    /|");
    mvwprintw(menu_win, start_line++, (menu_cols - strlen("| (   ) || (    )|| )   ( |   ) (   |  \\  ( |")) / 2, "| (   ) || (    )|| )   ( |   ) (   |  \\  ( |");
    mvwprintw(menu_win, start_line++, (menu_cols - strlen("| (___) || (____)|| |   | |   | |   |   \\ | |")) / 2, "| (___) || (____)|| |   | |   | |   |   \\ | |");
    mvwprintw(menu_win, start_line++, (menu_cols - strlen("|  ___  ||     __)( (   ) )   | |   | (\\ \\) |")) / 2, "|  ___  ||     __)( (   ) )   | |   | (\\ \\) |");
    mvwprintw(menu_win, start_line++, (menu_cols - strlen("| (   ) || (\\ (    \\ \\_/ /    | |   | | \\   |")) / 2, "| (   ) || (\\ (    \\ \\_/ /    | |   | | \\   |");
    mvwprintw(menu_win, start_line++, (menu_cols - strlen("| )   ( || ) \\ \\__  \\   /  ___) (___| )  \\  |")) / 2, "| )   ( || ) \\ \\__  \\   /  ___) (___| )  \\  |");
    mvwprintw(menu_win, start_line++, (menu_cols - strlen("|/     \\||/   \\__/   \\_/   \\_______/|/    )_)")) / 2, "|/     \\||/   \\__/   \\_/   \\_______/|/    )_)");
    // Draw the menu
    int menu_start_line = start_line + ascii_art_lines - 5; // start drawing the menu 2 lines below the ASCII art
    for(i = 0; i < n_choices; ++i) {
        if(i == selected) {
            wattron(menu_win, A_REVERSE);
        }
        mvwprintw(menu_win , menu_start_line + i, 39, "%s", items[i]);
        wattroff(menu_win, A_REVERSE);
    }

    // Handle the input
    while((c = wgetch(menu_win)) != KEY_F(1)) {
        switch(c) {
            case KEY_DOWN:
                selected = (selected + 1) % n_choices;
                break;
            case KEY_UP:
                selected = (selected - 1 + n_choices) % n_choices;
                break;
            case 10: /* Enter */
                // Handle the selected option
                if (selected == 0) {
                    endwin();
                    return;
                }
                else if (selected == 2) {
                    endwin();
                    exit(0);
                }
                else if (selected == 1) {
                    // Display the records
                    FILE *file = fopen("records.txt", "r");
                    char line[256];
                    while (fgets(line, sizeof(line), file)) {
                        printw("%s", line);
                    }
                    fclose(file);
                    getch(); // Wait for the user to press a key
                    clear(); // Clear the screen
                }
                break;
        }

        // Redraw the menu
        for(i = 0; i < n_choices; ++i) {
            if(i == selected) {
                wattron(menu_win, A_REVERSE);
            }
            mvwprintw(menu_win, menu_start_line + i, 39, "%s", items[i]);
            wattroff(menu_win, A_REVERSE);
        }
    }

    // Clean up
    endwin();
}