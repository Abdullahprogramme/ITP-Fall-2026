#include <iostream>
using namespace std;

int reverseInBase(int n, int base, int rev) {
    if (n == 0) return rev;
    return reverseInBase(n / base, base, rev * base + n % base);
}

bool isPalindromeInBase(int n, int base) {
    return n == reverseInBase(n, base, 0);
}

int main() {
    int L, R;
    cin >> L >> R;

    int total = 0;
    cout << "Double-base palindromes:";
    for (int number = L; number <= R; ++number) {
        if (isPalindromeInBase(number, 10) && isPalindromeInBase(number, 2)) {
            cout << ' ' << number;
            ++total;
        }
    }

    if (total == 0) cout << " None";
    cout << "\nTotal: " << total << '\n';

    return 0;
}
