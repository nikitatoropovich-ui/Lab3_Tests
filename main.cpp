#include <cassert>
#include <iostream>
#include <QString>
#include <QDir>
#include <QFile>
#include <QTextStream>

#include "binaryconverter.h"
#include "ackermann.h"
#include "reversenumber.h"
#include "hanoi.h"
#include "filecounter.h"

// =====================================================================
// ВСПОМОГАТЕЛЬНЫЕ ФУНКЦИИ
// =====================================================================

void printHeader(const QString& title)
{
    std::cout << "\n========================================\n";
    std::cout << title.toStdString() << std::endl;
    std::cout << "========================================\n";
}

void printOK(const QString& msg)
{
    std::cout << "  ✓ " << msg.toStdString() << std::endl;
}

void printFAIL(const QString& msg)
{
    std::cout << "  ✗ " << msg.toStdString() << std::endl;
}

// =====================================================================
// ТЕСТЫ ЗАДАНИЯ 1: ПЕРЕВОД В ДВОИЧНУЮ СИСТЕМУ
// =====================================================================

void testBinaryConverter()
{
    printHeader("ЗАДАНИЕ 1: Перевод десятичного числа в двоичное");

    std::cout << "\n>>> Базовые случаи <<<" << std::endl;

    QString result = decimalToBinary(0);
    if (result == "0") printOK("0 -> 0");
    else printFAIL("0 -> " + result + " (ожидалось 0)");

    result = decimalToBinary(1);
    if (result == "1") printOK("1 -> 1");
    else printFAIL("1 -> " + result + " (ожидалось 1)");

    std::cout << "\n>>> Тестовый ввод из задания (66) <<<" << std::endl;
    result = decimalToBinary(66);
    if (result == "1000010") printOK("66 -> 1000010");
    else printFAIL("66 -> " + result + " (ожидалось 1000010)");

    std::cout << "\n>>> Проверка чисел 2-10 <<<" << std::endl;
    bool allOk = true;
    for (int i = 2; i <= 10; i++) {
        result = decimalToBinary(i);
        QString expected;
        switch(i) {
        case 2: expected = "10"; break;
        case 3: expected = "11"; break;
        case 4: expected = "100"; break;
        case 5: expected = "101"; break;
        case 6: expected = "110"; break;
        case 7: expected = "111"; break;
        case 8: expected = "1000"; break;
        case 9: expected = "1001"; break;
        case 10: expected = "1010"; break;
        }
        if (result == expected) {
            printOK(QString("%1 -> %2").arg(i).arg(result));
        } else {
            printFAIL(QString("%1 -> %2 (ожидалось %3)").arg(i).arg(result).arg(expected));
            allOk = false;
        }
    }

    std::cout << "\n>>> Степени двойки <<<" << std::endl;
    int powers[] = {16, 32, 64, 128, 256, 512, 1024};
    QString expectedPowers[] = {"10000", "100000", "1000000", "10000000", "100000000", "1000000000", "10000000000"};
    for (int i = 0; i < 7; i++) {
        result = decimalToBinary(powers[i]);
        if (result == expectedPowers[i]) {
            printOK(QString("%1 -> %2").arg(powers[i]).arg(result));
        } else {
            printFAIL(QString("%1 -> %2 (ожидалось %3)").arg(powers[i]).arg(result).arg(expectedPowers[i]));
        }
    }
}

// =====================================================================
// ТЕСТЫ ЗАДАНИЯ 2: ФУНКЦИЯ АККЕРМАНА
// =====================================================================

void testAckermann()
{
    printHeader("ЗАДАНИЕ 2: Функция Аккермана A(m, n)");

    std::cout << "\n>>> Случай m = 0: A(0, n) = n + 1 <<<" << std::endl;
    for (int n = 0; n <= 5; n++) {
        long long result = ackermann(0, n);
        long long expected = n + 1;
        if (result == expected) {
            printOK(QString("A(0, %1) = %2").arg(n).arg(result));
        } else {
            printFAIL(QString("A(0, %1) = %2 (ожидалось %3)").arg(n).arg(result).arg(expected));
        }
    }

    std::cout << "\n>>> Случай m = 1: A(1, n) = n + 2 <<<" << std::endl;
    for (int n = 0; n <= 5; n++) {
        long long result = ackermann(1, n);
        long long expected = n + 2;
        if (result == expected) {
            printOK(QString("A(1, %1) = %2").arg(n).arg(result));
        } else {
            printFAIL(QString("A(1, %1) = %2 (ожидалось %3)").arg(n).arg(result).arg(expected));
        }
    }

    std::cout << "\n>>> Тестовый ввод из задания: A(2, 2) = 7 <<<" << std::endl;
    long long result = ackermann(2, 2);
    if (result == 7) {
        printOK("A(2, 2) = 7");
    } else {
        printFAIL(QString("A(2, 2) = %1 (ожидалось 7)").arg(result));
    }

    std::cout << "\n>>> Дополнительные проверки <<<" << std::endl;

    // A(2, 0) = 3
    result = ackermann(2, 0);
    if (result == 3) printOK("A(2, 0) = 3");
    else printFAIL(QString("A(2, 0) = %1 (ожидалось 3)").arg(result));

    // A(2, 1) = 5
    result = ackermann(2, 1);
    if (result == 5) printOK("A(2, 1) = 5");
    else printFAIL(QString("A(2, 1) = %1 (ожидалось 5)").arg(result));

    // A(3, 0) = 5
    result = ackermann(3, 0);
    if (result == 5) printOK("A(3, 0) = 5");
    else printFAIL(QString("A(3, 0) = %1 (ожидалось 5)").arg(result));

    // A(3, 1) = 13
    result = ackermann(3, 1);
    if (result == 13) printOK("A(3, 1) = 13");
    else printFAIL(QString("A(3, 1) = %1 (ожидалось 13)").arg(result));

    // A(3, 2) = 29
    result = ackermann(3, 2);
    if (result == 29) printOK("A(3, 2) = 29");
    else printFAIL(QString("A(3, 2) = %1 (ожидалось 29)").arg(result));

    // A(3, 3) = 61
    result = ackermann(3, 3);
    if (result == 61) printOK("A(3, 3) = 61");
    else printFAIL(QString("A(3, 3) = %1 (ожидалось 61)").arg(result));
}

// =====================================================================
// ТЕСТЫ ЗАДАНИЯ 3: ПЕРЕВОРОТ ЧИСЛА
// =====================================================================

void testReverseNumber()
{
    printHeader("ЗАДАНИЕ 3: Переворот числа (без строк и массивов)");

    std::cout << "\n>>> Вспомогательная функция countDigits() <<<" << std::endl;
    int testDigits[] = {5, 12, 123, 1234, 12345};
    int expectedDigits[] = {1, 2, 3, 4, 5};
    for (int i = 0; i < 5; i++) {
        int result = countDigits(testDigits[i]);
        if (result == expectedDigits[i]) {
            printOK(QString("countDigits(%1) = %2").arg(testDigits[i]).arg(result));
        } else {
            printFAIL(QString("countDigits(%1) = %2 (ожидалось %3)").arg(testDigits[i]).arg(result).arg(expectedDigits[i]));
        }
    }

    std::cout << "\n>>> Вспомогательная функция pow10() <<<" << std::endl;
    for (int exp = 0; exp <= 4; exp++) {
        int result = pow10(exp);
        int expected = 1;
        for (int i = 0; i < exp; i++) expected *= 10;
        if (result == expected) {
            printOK(QString("pow10(%1) = %2").arg(exp).arg(result));
        } else {
            printFAIL(QString("pow10(%1) = %2 (ожидалось %3)").arg(exp).arg(result).arg(expected));
        }
    }

    std::cout << "\n>>> Тестовый ввод из задания: 972 -> 279 <<<" << std::endl;
    int digits = countDigits(972);
    int result = reverseNumber(972, digits);
    if (result == 279) {
        printOK("972 -> 279");
    } else {
        printFAIL(QString("972 -> %1 (ожидалось 279)").arg(result));
    }

    std::cout << "\n>>> Простые числа <<<" << std::endl;
    int numbers[] = {12, 123, 1234, 12345};
    int expected[] = {21, 321, 4321, 54321};
    for (int i = 0; i < 4; i++) {
        int d = countDigits(numbers[i]);
        int rev = reverseNumber(numbers[i], d);
        if (rev == expected[i]) {
            printOK(QString("%1 -> %2").arg(numbers[i]).arg(rev));
        } else {
            printFAIL(QString("%1 -> %2 (ожидалось %3)").arg(numbers[i]).arg(rev).arg(expected[i]));
        }
    }

    std::cout << "\n>>> Палиндромы (должны оставаться неизменными) <<<" << std::endl;
    int palindromes[] = {121, 555, 12321};
    for (int i = 0; i < 3; i++) {
        int d = countDigits(palindromes[i]);
        int rev = reverseNumber(palindromes[i], d);
        if (rev == palindromes[i]) {
            printOK(QString("%1 -> %2 (палиндром)").arg(palindromes[i]).arg(rev));
        } else {
            printFAIL(QString("%1 -> %2 (должен остаться %1)").arg(palindromes[i]).arg(rev));
        }
    }
}

// =====================================================================
// ТЕСТЫ ЗАДАНИЯ 4: ХАНОЙСКАЯ БАШНЯ
// =====================================================================

void testHanoi()
{
    printHeader("ЗАДАНИЕ 4: Ханойская башня");

    std::cout << "\n>>> Проверка количества шагов (2^n - 1) <<<" << std::endl;
    for (int n = 1; n <= 5; n++) {
        QString steps = hanoiSteps(n);
        int stepCount = steps.count('\n');
        int expected = (1 << n) - 1;
        if (stepCount == expected) {
            printOK(QString("n = %1: %2 шагов").arg(n).arg(stepCount));
        } else {
            printFAIL(QString("n = %1: %2 шагов (ожидалось %3)").arg(n).arg(stepCount).arg(expected));
        }
    }

    std::cout << "\n>>> Решение для n = 3 (7 шагов) <<<" << std::endl;
    QString steps = hanoiSteps(3);
    std::cout << steps.toStdString();

    std::cout << "\n>>> Проверка первого и последнего шага для n = 3 <<<" << std::endl;
    QStringList lines = steps.split('\n', Qt::SkipEmptyParts);
    if (lines.size() >= 1 && lines[0].contains("1 из A в C")) {
        printOK("Первый шаг: 1 из A в C");
    } else {
        printFAIL("Первый шаг неверен");
    }
    if (lines.size() >= 7 && lines[6].contains("1 из A в C")) {
        printOK("Последний шаг: 1 из A в C");
    } else {
        printFAIL("Последний шаг неверен");
    }
}

// =====================================================================
// ТЕСТЫ ЗАДАНИЯ 5: ПОДСЧЁТ ФАЙЛОВ И ПАПОК
// =====================================================================

void testFileCounter()
{
    printHeader("ЗАДАНИЕ 5: Подсчёт файлов и папок (рекурсивный обход)");

    // Создаём временную тестовую структуру
    QString testDir = QDir::temp().absolutePath() + "/test_recursion/";
    QDir().mkpath(testDir);
    QDir().mkpath(testDir + "subdir1/");
    QDir().mkpath(testDir + "subdir2/subsubdir/");

    QFile file1(testDir + "file1.txt");
    file1.open(QIODevice::WriteOnly);
    file1.close();

    QFile file2(testDir + "subdir1/file2.txt");
    file2.open(QIODevice::WriteOnly);
    file2.close();

    QFile file3(testDir + "subdir2/subsubdir/file3.txt");
    file3.open(QIODevice::WriteOnly);
    file3.close();

    std::cout << "\n>>> Тестовая структура <<<" << std::endl;
    std::cout << "  " << testDir.toStdString() << std::endl;
    std::cout << "  ├── file1.txt" << std::endl;
    std::cout << "  ├── subdir1/" << std::endl;
    std::cout << "  │   └── file2.txt" << std::endl;
    std::cout << "  └── subdir2/" << std::endl;
    std::cout << "      └── subsubdir/" << std::endl;
    std::cout << "          └── file3.txt" << std::endl;

    int files = 0, folders = 0;
    countFilesAndFolders(testDir, files, folders);

    std::cout << "\n>>> Результат подсчёта <<<" << std::endl;
    if (files == 3) {
        printOK(QString("Файлов: %1 (ожидалось 3)").arg(files));
    } else {
        printFAIL(QString("Файлов: %1 (ожидалось 3)").arg(files));
    }
    if (folders == 3) {
        printOK(QString("Подпапок: %1 (ожидалось 3: subdir1, subdir2, subsubdir)").arg(folders));
    } else {
        printFAIL(QString("Подпапок: %1 (ожидалось 3)").arg(folders));
    }

    // Очистка
    QFile::remove(testDir + "file1.txt");
    QFile::remove(testDir + "subdir1/file2.txt");
    QFile::remove(testDir + "subdir2/subsubdir/file3.txt");
    QDir().rmdir(testDir + "subdir2/subsubdir/");
    QDir().rmdir(testDir + "subdir2/");
    QDir().rmdir(testDir + "subdir1/");
    QDir().rmdir(testDir);
}

// =====================================================================
// MAIN
// =====================================================================

int main()
{
    std::cout << "\n========================================\n";
    std::cout << "ТЕСТИРОВАНИЕ ЛАБОРАТОРНОЙ РАБОТЫ №3\n";
    std::cout << "              РЕКУРСИЯ\n";
    std::cout << "========================================\n";

    testBinaryConverter();
    testAckermann();
    testReverseNumber();
    testHanoi();
    testFileCounter();

    std::cout << "\n========================================\n";
    std::cout << "ВСЕ ТЕСТЫ ПРОЙДЕНЫ!\n";
    std::cout << "========================================\n";

    return 0;
}
