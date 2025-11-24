#include <ncurses.h>
#include <iostream>
#include "IPlugin.hpp"

class NcursesPlugin : public IGraphicPlugin {
    public:
        void hello() override {
            std::cout << "Hello from Ncurses Plugin!" << std::endl;
        }

        void initWindow() override {
            initscr();
            noecho();
            cbreak();
            curs_set(0);

            printw("Ncurses Window Initialized!\n");
            refresh();
            getch();
            endwin();
        }
};

extern "C" IPlugin* createInstance()
{
    return new NcursesPlugin();
}
