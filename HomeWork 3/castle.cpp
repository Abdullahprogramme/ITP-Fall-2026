#include <iostream>
using namespace std;

int simulate(int n, int k, int* order) {
    bool* alive = new bool[n];
    for (int i = 0; i < n; ++i) alive[i] = true;

    int remaining = n;
    int index = 0;
    int count = 0;
    int eliminated = 0;

    while (remaining > 1) {
        if (alive[index]) {
            ++count;
            if (count == k) {
                alive[index] = false;
                order[eliminated++] = index + 1;
                --remaining;
                count = 0;
            }
        }
        
        index = (index + 1) % n;
    }

    int survivor = 1;
    for (int i = 0; i < n; ++i) {
        if (alive[i]) {
            survivor = i + 1;
            break;
        }
    }

    delete[] alive;
    return survivor;
}

int josephus(int n, int k) {
    if (n == 1) return 0;
    return (josephus(n - 1, k) + k) % n;
}

void verify(int simulated, int recursive) {
    if (simulated == recursive)
        cout << "Verification: Match\n";
    else
        cout << "Verification: Mismatch\n";
}

int main() {
    int n, k;
    cin >> n >> k;

    if (n < 1 || k < 1) {
        cout << "Invalid input. N and k must be positive.\n";
        return 0;
    }

    int* order = new int[n];
    int simulatedSurvivor = simulate(n, k, order);
    int recursiveSurvivor = josephus(n, k) + 1;

    cout << "Elimination order:";
    for (int i = 0; i < n - 1; ++i) cout << ' ' << order[i];
    cout << '\n';
    cout << "Survivor (simulation): " << simulatedSurvivor << '\n';
    cout << "Survivor (recursive formula): " << recursiveSurvivor << '\n';
    verify(simulatedSurvivor, recursiveSurvivor);

    delete[] order;
    return 0;
}
