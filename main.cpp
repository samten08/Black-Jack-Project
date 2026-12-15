#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
#include "Game.h"

using namespace std;

int main() {
    srand(time(0));

    string name;
    cout << "What is your name? ";
    cin >> name;

    Game game(name);
    game.play();

    return 0;
}
