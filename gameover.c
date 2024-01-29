#include <ncurses.h>
#include <time.h>
#include <string.h>
#include <stdio.h>
#include <unistd.h>
#include "gameover.h"
#include "menu.h"

void gameover_window(WINDOW *win, int max_y, int max_x, int score, time_t start_time){
    // Calculate the game duration
    time_t end_time = time(NULL);
    double duration = difftime(end_time, start_time);

    // Create a new window
    WINDOW *end_win = newwin(max_y, max_x, 0, 0);
    keypad(end_win, TRUE); // Enable the keypad of the user's terminal

    // Print "YOU LOSE" at the center of the new window
    mvwprintw(end_win, max_y / 2, (max_x - strlen("YOU LOSE")) / 2, "YOU LOSE");

    // Create a string to hold the score message
    char score_message[50];
    sprintf(score_message, "Score: %d", score);

    // Print the score below the "YOU LOSE" message
    mvwprintw(end_win, max_y / 2 + 1, (max_x - strlen(score_message)) / 2, score_message);

    // Ask for the player's name
    char player_name[50];
    mvwprintw(end_win, max_y / 2 + 5, (max_x - strlen("ENTER YOU NAME")) / 2, "ENTER YOU NAME");
    echo(); // Enable echoing of input characters
    wmove(end_win, max_y / 2 + 7, (max_x - strlen("ENTER YOU NAME")) / 2 + 4); // Move the cursor to the input position
    wgetnstr(end_win, player_name, 49); // Get the player's name

    // Print the player's name at the top of the screen
    mvwprintw(end_win, 0, 0, "Player: %s", player_name);

    // Save the player's name, score, start time, and game duration to a file
    FILE *file = fopen("records.txt", "a");
    fprintf(file, "Player: %s \nScore: %d \nStart time: %sGame duration: %.2f seconds\n\n", player_name, score, ctime(&start_time), duration);
    fclose(file);

    // Refresh the new window to show the message
    start_menu();
    refresh();
    // Wait for a while so the player can see the message
    usleep(1000000);
    // Delete the old window
    delwin(win);
    // End the ncurses mode
    endwin();
    // End the function
    return;
}

