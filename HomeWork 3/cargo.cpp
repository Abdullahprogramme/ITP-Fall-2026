#include <iostream>
using namespace std;

void printSubset(int chosen[], int count, int number) {
    cout << "Subset " << number << ':';
    for (int i = 0; i < count; ++i) cout << ' ' << chosen[i];
    cout << '\n';
}

void findSubsets(int w[], int n, int index, int remaining, int chosen[], int count, int& solutions) {
    if (remaining == 0) {
        ++solutions;
        printSubset(chosen, count, solutions);
        return;
    }

    if (index == n || remaining < 0) return;

    // Include this crate first.
    chosen[count] = w[index];
    findSubsets(w, n, index + 1, remaining - w[index], chosen, count + 1, solutions);

    // Then exclude this crate.
    findSubsets(w, n, index + 1, remaining, chosen, count, solutions);
}

int main() {
    int n;
    cin >> n;

    int* weights = new int[n];
    int* chosen = new int[n];

    for (int i = 0; i < n; ++i) cin >> weights[i];

    int target;
    cin >> target;

    int solutions = 0;
    findSubsets(weights, n, 0, target, chosen, 0, solutions);

    if (solutions == 0) cout << "No subset sums to " << target << ".\n";
    cout << "Total subsets: " << solutions << '\n';

    delete[] weights;
    delete[] chosen;

    return 0;
}
