#include "hanoi.h"

void hanoiRecursive(int n, char from, char to, char aux, QString& result)
{
    if (n == 1) {
        result += QString("Переместить кольцо 1 из %1 в %2\n").arg(from).arg(to);
        return;
    }
    hanoiRecursive(n - 1, from, aux, to, result);
    result += QString("Переместить кольцо %1 из %2 в %3\n").arg(n).arg(from).arg(to);
    hanoiRecursive(n - 1, aux, to, from, result);
}

QString hanoiSteps(int n)
{
    QString result;
    hanoiRecursive(n, 'A', 'C', 'B', result);
    return result;
}
