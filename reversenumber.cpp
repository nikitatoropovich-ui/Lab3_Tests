#include "reversenumber.h"

int countDigits(int n)
{
    if (n < 10) return 1;
    return 1 + countDigits(n / 10);
}

int pow10(int exp)
{
    if (exp == 0) return 1;
    return 10 * pow10(exp - 1);
}

int reverseNumber(int n, int digits)
{
    if (n < 10) return n;
    int lastDigit = n % 10;
    int remaining = n / 10;
    int reversedRemaining = reverseNumber(remaining, digits - 1);
    return lastDigit * pow10(digits - 1) + reversedRemaining;
}
