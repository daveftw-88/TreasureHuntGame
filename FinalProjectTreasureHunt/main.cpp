#include <iostream>
#include <iomanip>
#include <cmath>
#include <ctime>
#include <vector>
#include <fstream>
using namespace std;

// Function to calculate distance between two points
double calculateDistance(double X1, double Y1, double X2, double Y2)
{
   return sqrt(pow(X1 - X2, 2) + pow(Y1 - Y2, 2));
}

int main() {
   srand(time(0)); // Seed random number generator

   // Random treasure location
   int treasureX = rand() % 21;
   int treasureY = rand() % 21;

   int guessX, guessY;
   int attempts = 0;
   double distance;

   // 2D vector for map (21x21 grid initialized with '.')
   vector<vector<char>> map(21, vector<char>(21, '.'));

   cout << "=== Welcome to The Treasure Hunt Game ===" << endl;
   cout << "Guess the Hidden Treasure location from (0-20)!\n";

   do {
       cout << "\nEnter X coordinate: ";
       cin >> guessX;
       cout << "Enter Y coordinate: ";
       cin >> guessY;

       attempts++;

       // Mark the guess on the map
       map[guessY][guessX] = 'X';  // 'X' = guessed location

       // Calculate distance
       distance = calculateDistance(guessX, guessY, treasureX, treasureY);

       cout << fixed << setprecision(2);
       cout << "Distance from Treasure: " << setw(6) << distance << endl;

       // Feedback to player
       if (distance == 0) {
           map[treasureY][treasureX] = 'T'; // Mark treasure on map
           cout << "\nYou found the Treasure in " << attempts << " attempts!" << endl;
       }
       else if (distance < 3) {
           cout << "Very close!" << endl;
       }
       else if (distance < 7) {
           cout << "Getting warmer..." << endl;
       }
       else {
           cout << "Cold!" << endl;
       }

       // Display map
       cout << "\nMap (X = guessed locations):\n";
       for (int y = 0; y < 21; y++) {
           for (int x = 0; x < 21; x++) {
               cout << map[y][x] << ' ';
           }
           cout << endl;
       }

   } while (distance != 0); // Loop exits after the treasure is found

   // Save map and results to file
   ofstream file("treasure_map.txt");
   file << "Treasure Location: (" << treasureX << ", " << treasureY << ")\n";
   file << "Attempts: " << attempts << "\n\n";
   file << "Map (X = guesses, T = treasure):\n";
   for (int y = 0; y < 21; y++) {
       for (int x = 0; x < 21; x++) {
           file << map[y][x] << ' ';
       }
       file << endl;
   }
   file.close();

   cout << "\nGame Over. Thanks for playing! Map saved to 'treasure_map.txt'.\n";

   return 0;
}
