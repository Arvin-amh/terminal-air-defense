#include <ncurses.h>
#include <stdlib.h>
#include <string.h>
#include "globals.h"
void start_menu() {
    WINDOW *menu_win;
    int n_choices = 3;
    int c, i;
    int rows, cols;
    int selected = 0;
    char *items[n_choices];
    items[0] = "              PLAY             ";
    items[1] = "         RECORD & LOGS         ";
    items[2] = "              EXIT             ";
    getmaxyx(stdscr, rows, cols);
    int menu_rows = n_choices + 20;
    int menu_cols = 100;
    int start_y = (rows - menu_rows) / 2;
    int start_x = (cols - menu_cols) / 2 ;
    menu_win = newwin(menu_rows, menu_cols, start_y, start_x);
    keypad(menu_win, TRUE);
    int ascii_art_lines = 4;
    int start_line = (menu_rows - ascii_art_lines - n_choices) / 2 -8 ; // draw in center
    wattron(menu_win, COLOR_PAIR(8)); //green
    mvwprintw(menu_win, start_line+1, (menu_cols - 51) / 2 , "   ___  ____  ___   ___  ___   ___ _   _______  __");
    mvwprintw(menu_win, start_line+2  , (menu_cols - 51) / 2, "  / _ \\/ __ \\/ _ | / _ \\/ _ | / _ \\ | / /  _/ |/ /");
    mvwprintw(menu_win, start_line+3   , (menu_cols - 51) / 2, " / , _/ /_/ / __ |/ // / __ |/ , _/ |/ // //    / ");
    mvwprintw(menu_win, start_line +4  , (menu_cols - 49) / 2 -1, "/_/|_|\\____/_/ |_/____/_/ |_/_/|_||___/___/_/|_/");
    box(menu_win, 0, 0);
    wattroff(menu_win, COLOR_PAIR(8));
    int menu_start_line = start_line + ascii_art_lines + 8;
    for(i = 0; i < n_choices; ++i) {
        if(i == selected) {
            wattron(menu_win, A_REVERSE);
        }
        mvwprintw(menu_win , menu_start_line + 2*i, 33, "%s", items[i]);

        wattroff(menu_win, A_REVERSE);
    }

    // Handle the input
    while((c = wgetch(menu_win))) {
        switch(c) {
            case KEY_DOWN:
                selected = (selected + 1) % n_choices;
                break;
            case KEY_UP:
                selected = (selected - 1 + n_choices) % n_choices;
                break;
            case '\n': 
                if (selected == 0) {
                    char *play_items[3];
                    play_items[0] = "         EASY         ";
                    play_items[1] = "        MEDIUM        ";
                    play_items[2] = "         HARD         ";
                    int play_selected = 0;
                    int play_menu_start_line = menu_start_line + 2; 

                    for(i = 0; i < 3; ++i) {
                        if(i == play_selected) {
                            wattron(menu_win, A_REVERSE);
                        }
                        mvwprintw(menu_win, play_menu_start_line + 2*i, 38, "%s", play_items[i]);
                        wattroff(menu_win, A_REVERSE);
                    }

                    while((c = wgetch(menu_win))) {
                        switch(c) {
                            case KEY_DOWN:
                                play_selected = (play_selected + 1) % 3;
                                break;
                            case KEY_UP:
                                play_selected = (play_selected - 1 + 3) % 3;
                                break;
                            case '\n':
                                if (play_selected == 0) {
                                    diff = 1 ;
                                }
                                else if (play_selected == 1) {
                                    diff = 2 ;
                                }
                                else if (play_selected == 2) {
                                    diff = 3 ;

                                }
                                endwin();
                                return;
                                break;
                        }
                        //redraw sub menu
                        for(i = 0; i < 3; ++i) {
                            if(i == play_selected) {
                                wattron(menu_win, A_REVERSE);
                            }
                            mvwprintw(menu_win, play_menu_start_line + 2*i, 38, "%s", play_items[i]);
                            wattroff(menu_win, A_REVERSE);
                        }
                    }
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
                    getch();
                    clear();
                }
                break;
        }

        // Redraw the menu
        for(i = 0; i < n_choices; ++i) {
            if(i == selected) {
                wattron(menu_win, A_REVERSE);
            }
            mvwprintw(menu_win, menu_start_line + 2*i, 33, "%s", items[i]);
            wattroff(menu_win, A_REVERSE);
        }
    }
    endwin();
}