#include <iostream>
using namespace std;

int calculateActivityScore(int** forest, int rows, int cols, int row, int col) {
    int sum = forest[row][col];
    int evenCount = (forest[row][col] % 2 == 0) ? 1 : 0;

    // Up
    if (row > 0) {
        sum += forest[row - 1][col];
        if (forest[row - 1][col] % 2 == 0) ++evenCount;
    }
    
    // Down
    if (row + 1 < rows) {
        sum += forest[row + 1][col];
        if (forest[row + 1][col] % 2 == 0) ++evenCount;
    }

    // Left
    if (col > 0) {
        sum += forest[row][col - 1];
        if (forest[row][col - 1] % 2 == 0) ++evenCount;
    }

    // Right
    if (col + 1 < cols) {
        sum += forest[row][col + 1];
        if (forest[row][col + 1] % 2 == 0) ++evenCount;
    }

    return 2 * sum + evenCount;
}

bool findBestZone(int** forest, int rows, int cols, int target, int& bestRow, int& bestCol, int& bestScore) {
    bestScore = -1;

    // Row-major traversal preserves the first zone in case of a tie.
    for (int row = 0; row < rows; ++row) {
        for (int col = 0; col < cols; ++col) {
            int score = calculateActivityScore(forest, rows, cols, row, col);

            if (score <= target && score > bestScore) {
                bestScore = score;
                bestRow = row;
                bestCol = col;
            }
        }
    }

    return bestScore != -1;
}

void displayZoneReport(int** forest, int row, int col, int activityScore) {
    cout << "Best zone: (" << row + 1 << ", " << col + 1 << ")\n";
    cout << "Sightings: " << forest[row][col] << '\n';
    cout << "Activity score: " << activityScore << '\n';
}

int main() {
    int rows, cols;
    cin >> rows >> cols;

    int** forest = new int*[rows];
    for (int row = 0; row < rows; ++row)
        forest[row] = new int[cols];

    for (int row = 0; row < rows; ++row)
        for (int col = 0; col < cols; ++col)
            cin >> forest[row][col];

    int target;
    cin >> target;

    int bestRow = -1, bestCol = -1, bestScore = -1;
    if (findBestZone(forest, rows, cols, target, bestRow, bestCol, bestScore))
        displayZoneReport(forest, bestRow, bestCol, bestScore);
    else
        cout << "No zone has an activity score less than or equal to " << target << ".\n";

    for (int row = 0; row < rows; ++row) delete[] forest[row];
    delete[] forest;

    return 0;
}
