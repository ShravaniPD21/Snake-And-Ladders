#include <iostream>
#include <cstdlib>
#include <ctime>
#include <map>

using namespace std;

// Function to roll the dice (1–6)
int rollDice() {
    return rand() % 6 + 1;
}

// Function to move player according to snakes and ladders
int movePlayer(int position, const map<int, int>& snakes, const map<int, int>& ladders) {
    // Check for ladder
    if (ladders.count(position)) {
        cout << "Yay! Ladder from " << position << " to " << ladders.at(position) << endl;
        return ladders.at(position);
    }
    // Check for snake
    if (snakes.count(position)) {
        cout << "Oops! Snake from " << position << " to " << snakes.at(position) << endl;
        return snakes.at(position);
    }
    return position;
}

int main() {
    srand(time(0));

    // Define snakes and ladders
    map<int, int> ladders = {
        {4, 14}, {9, 31}, {20, 38}, {28, 84}, {40, 59},
        {63, 81}, {71, 91}
    };
    map<int, int> snakes = {
        {17, 7}, {54, 34}, {62, 19}, {64, 60},
        {87, 36}, {93, 73}, {95, 75}, {99, 78}
    };

    int playerPos = 0;
    int computerPos = 0;
    string input;

    cout << "====== Snake and Ladders ======\n";
    cout << "First to reach 100 wins!\n";

    while (true) {
        // Player turn
        cout << "\nYour turn! Press Enter to roll dice...";
        getline(cin, input);
        int dice = rollDice();
        cout << "You rolled: " << dice << endl;
        if (playerPos + dice <= 100) playerPos += dice;
        playerPos = movePlayer(playerPos, snakes, ladders);
        cout << "Your position: " << playerPos << endl;
        if (playerPos == 100) {
            cout << "\n🎉 You win!\n";
            break;
        }

        // Computer turn
        cout << "\nComputer's turn...\n";
        dice = rollDice();
        cout << "Computer rolled: " << dice << endl;
        if (computerPos + dice <= 100) computerPos += dice;
        computerPos = movePlayer(computerPos, snakes, ladders);
        cout << "Computer position: " << computerPos << endl;
        if (computerPos == 100) {
            cout << "\n💻 Computer wins!\n";
            break;
        }
    }
    return 0;
}
