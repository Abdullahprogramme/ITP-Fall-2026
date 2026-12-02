#include <iostream>
using namespace std;

// Required
int sumEvenDigits(int n) {
    if (n == 0) return 0;
    int digit = n % 10;
    return (digit % 2 == 0 ? digit : 0) + sumEvenDigits(n / 10);
}

// Required
int sumOddDigits(int n) {
    if (n == 0) return 0;
    int digit = n % 10;
    return (digit % 2 != 0 ? digit : 0) + sumOddDigits(n / 10);
}

int recursiveDigitSum(int n) {
    if (n == 0) return 0;
    return (n % 10) + recursiveDigitSum(n / 10);
}

// Required
int digitalRoot(int n) {
    if (n < 10) return n;
    return digitalRoot(recursiveDigitSum(n));
}

// digital root function which uses no helper and still recursive
// int digitalRootNoHelper(int n) {
//     if (n < 10) return n;

//     int sum = 0;

//     while (n > 0) {
//         sum += n % 10;
//         n /= 10;
//     }

//     return digitalRootNoHelper(sum);
// }

int reverseHelper(int n, int reversed) {
    if (n == 0) return reversed;
    return reverseHelper(n / 10, reversed * 10 + n % 10);
}

// Required
int reverseNumber(int n) {
    return reverseHelper(n, 0);
}

bool isPrimeDigit(int digit) {
    return digit == 2 || digit == 3 || digit == 5 || digit == 7;
}

// Required
bool isCipherNumber(int n) {
    return sumEvenDigits(n) == sumOddDigits(n) && isPrimeDigit(digitalRoot(n)) && reverseNumber(n) > n;
}

int main() {
    int n;
    cin >> n;

    int* numbers = new int[n];
    for (int i = 0; i < n; ++i) cin >> numbers[i];

    cout << "Cipher Numbers:";
    int total = 0;
    for (int i = 0; i < n; ++i) {
        if (isCipherNumber(numbers[i])) {
            cout << ' ' << numbers[i];
            ++total;
        }
    }
    
    if (total == 0) cout << " None";
    cout << "\nTotal Cipher Numbers: " << total << '\n';

    delete[] numbers;
    return 0;
}
