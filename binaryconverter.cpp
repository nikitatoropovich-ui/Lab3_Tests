#include "binaryconverter.h"

QString decimalToBinary(long long n)
{
    if (n == 0) return "0";
    if (n == 1) return "1";
    return decimalToBinary(n / 2) + (n % 2 == 0 ? "0" : "1");
}
