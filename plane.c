#include <ncurses.h>
void planeshape(int y, int x) {
    attron(A_BOLD);
    mvprintw(y, x, "        |   ");
    mvprintw(y + 1, x, "       / \\");
    mvprintw(y + 2, x, "      / _ \\");
    mvprintw(y + 3, x, "     |.o '.|");
    mvprintw(y + 4, x, "     |'._.'|");
    mvprintw(y + 5, x, "     |     |");
    mvprintw(y + 6, x, "   ,'|  |  |`.");
    mvprintw(y + 7, x, "  /  |  |  |  \\");
    mvprintw(y + 8, x, "  |,-'--|--'-.|");
    attroff(A_BOLD);
}

void planeshape2(int y, int x) {
    attron(A_BOLD);
    mvprintw(y, x, "        |");
    mvprintw(y + 1, x, "       / \\");
    mvprintw(y + 2, x, "      / _ \\");
    mvprintw(y + 3, x, "     |.o '.|");
    mvprintw(y + 4, x, "     |'._.'|");
    mvprintw(y + 5, x, "     |     |");
    mvprintw(y + 6, x, "   ,'|  |  |`.");
    mvprintw(y + 7, x, "  /  |  |  |  \\");
    mvprintw(y + 8, x, "  |,-'--|--'-.|");
    attron(COLOR_PAIR(4));
    mvprintw(y + 9, x, "   @ @ @ @ @ @ ");
    mvprintw(y + 10, x, "     @ @ @ @   ");
    mvprintw(y + 11, x, "       @ @   ");
    attroff(COLOR_PAIR(4));
    attroff(A_BOLD);
}
void planeshape3(int y, int x) {
    
    attron(COLOR_PAIR(11));
    mvprintw(y-3, x, "     ( ( ) )");
    mvprintw(y-2, x, "     ) ) ( (");
    mvprintw(y-1, x, "     ) ( ) )");
    attroff(COLOR_PAIR(11));
    attron(A_BOLD);
    mvprintw(y + 1, x, "       / \\");
    mvprintw(y + 2, x, "      / _ \\");
    mvprintw(y + 3, x, "     |.o '.|");
    mvprintw(y + 4, x, "     |'._.'|");
    mvprintw(y + 5, x, "     |     |");
    mvprintw(y + 6, x, "   ,'|  |  |`.");
    mvprintw(y + 7, x, "  /  |  |  |  \\");
    mvprintw(y + 8, x, "  |,-'--|--'-.|");
    attroff(A_BOLD);
}