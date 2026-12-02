#include <iostream>
using namespace std;

int countDigits(int n) {
    if (n < 10) return 1;
    return 1 + countDigits(n / 10);
}

int countOccurrences(int n, int digit) {
    if (n == 0) return 0;
    return ((n % 10 == digit) ? 1 : 0) + countOccurrences(n / 10, digit);
}

bool isSelfDescribing(int n) {
    int digits = countDigits(n);
    int divisor = 1;

    for (int i = 1; i < digits; ++i) divisor *= 10;

    for (int position = 0; position < digits; ++position) {
        int expectedCount = (n / divisor) % 10;
        if (countOccurrences(n, position) != expectedCount) return false;
        divisor /= 10;
    }
    
    return true;
}

int main() {
    int n;
    cin >> n;

    if (isSelfDescribing(n))
        cout << n << " is a self describing number.\n";
    else
        cout << n << " is not a self describing number.\n";

    return 0;
}
