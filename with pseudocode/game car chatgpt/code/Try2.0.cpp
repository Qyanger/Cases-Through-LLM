#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>

using namespace std;

// Game area dimensions
const int rows = 10;
const int cols = 20;

// Game area matrix
vector<vector<char>> gameArea(rows, vector<char>(cols, ' '));

// Car's position (row, column)
int carRow = 0;
int carCol = 0;
// Function to randomly generate obstacles
void generateObstacle() {
    srand(time(0));
    int randRow = rand() % rows;
    int randCol = rand() % (cols / 2) + cols / 2; // Obstacles are generated in the right half
    gameArea[randRow][randCol] = '|'; // '|' represents an obstacle
}

// Function to initialize the game area
void initializeGameArea() {
    gameArea = vector<vector<char>>(rows, vector<char>(cols, ' '));
    carRow = 0;
    carCol = 0;
    generateObstacle();
}


// Function to update obstacle positions
void updateObstacles() {
    for (int i = 0; i < rows; i++) {
        for (int j = 1; j < cols; j++) {
            if (gameArea[i][j] == '|') {
                gameArea[i][j - 1] = '|'; // Move obstacle left
                gameArea[i][j] = ' '; // Clear the original position
            }
        }
    }
}

// Function to move the car up
void moveUp() {
    if (carRow > 0 && gameArea[carRow - 1][carCol + 1] != '|') { // Check if the right-up cell has an obstacle
        if (gameArea[carRow][carCol + 1] == '|') {
            carCol -= 1; // Car is pushed to the left
        } else {
            carRow--;
        }
    }
}

// Function to move the car down
void moveDown() {
    if (carRow < rows - 1 && gameArea[carRow + 1][carCol + 1] != '|') { // Check if the right-down cell has an obstacle
        if (gameArea[carRow][carCol + 1] == '|') {
            carCol -= 1; // Car is pushed to the left
        } else {
            carRow++;
        }
    }
}

// Function to move the car left
void moveLeft() {
    carCol--;
}

// Function to move the car right
void moveRight() {
    if (gameArea[carRow][carCol + 1] == '|') { // Check if right is occupied
        if (gameArea[carRow][carCol + 2] == '|') { // Check if the next cell to the right is also occupied
            // Car stays in place
        } else {
            carCol++;
        }
    } else {
        carCol++;
    }
}

// Function to check if the car has left the left side of the screen
void checkCarExit() {
    if (carCol < 0) {
        cout << "Game Over! You Lost!" << endl;
        exit(0);
    }
}

// Function to print the game area
void printGameArea() {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            cout << gameArea[i][j];
        }
        cout << endl;
    }
}

// Main game loop
int main() {
    initializeGameArea();

    while (true) {
        // Print the game area
        printGameArea();

        // Get the player's input
        char input;
        cout << "Enter direction to move the car (w/a/s/d): ";
        cin >> input;

        // Clear the car's previous position
        gameArea[carRow][carCol] = ' ';

        // Move the car based on input
        if (input == 'w') {
            moveUp();
        } else if (input == 'a') {
            moveLeft();
        } else if (input == 's') {
            moveDown();
        } else if (input == 'd') {
            moveRight();
        }

        // Update obstacle positions
        updateObstacles();

        // Check if the car has left the left side
        checkCarExit();

        // Update the car's new position in the game area
        gameArea[carRow][carCol] = 'C';
    }

    return 0;
}
