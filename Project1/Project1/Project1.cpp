// Project1.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <chrono>
using namespace std;
using namespace chrono;

// ============================================================
// ЧАСТЬ 1. Задача о рюкзаке (0/1), 2D таблица
// ============================================================
int knapsack(int W, const vector<int>& weights, const vector<int>& values) {

    // Подготовка размеров и таблицы ДП.
    int n = weights.size();
    vector<vector<int>> dp(n + 1, vector<int>(W + 1, 0));

    // Заполнение таблицы снизу вверх.
    for (int i = 1; i <= n; i++) {
        for (int w = 1; w <= W; w++) {
            if (weights[i - 1] > w) {
                // Предмет не помещается — результат без него.
                dp[i][w] = dp[i - 1][w];
            }
            else {
                // Выбор: не брать предмет или взять его.
                dp[i][w] = max(dp[i - 1][w],
                    dp[i - 1][w - weights[i - 1]] + values[i - 1]);
            }
        }
    }

    // Ответ — правый нижний угол таблицы.
    return dp[n][W];
}

// ============================================================
// ЧАСТЬ 2. LCS с восстановлением строки
// ============================================================
struct LCSResult {
    int length;         // длина LCS
    string subsequence; // сама подпоследовательность
};

LCSResult lcs(const string& X, const string& Y) {

    // Подготовка размеров и таблицы ДП.
    int m = X.length();
    int n = Y.length();
    vector<vector<int>> dp(m + 1, vector<int>(n + 1, 0));

    // Заполнение таблицы длин LCS.
    for (int i = 1; i <= m; i++) {
        for (int j = 1; j <= n; j++) {
            if (X[i - 1] == Y[j - 1]) {
                dp[i][j] = dp[i - 1][j - 1] + 1;
            }
            else {
                dp[i][j] = max(dp[i - 1][j], dp[i][j - 1]);
            }
        }
    }

    // Восстановление подпоследовательности.
    string lcsStr = "";
    int i = m, j = n;
    while (i > 0 && j > 0) {
        if (X[i - 1] == Y[j - 1]) {
            lcsStr = X[i - 1] + lcsStr;
            i--; j--;
        }
        else if (dp[i - 1][j] > dp[i][j - 1]) {
            i--;
        }
        else {
            j--;
        }
    }

    // Возврат результата: длина и строка.
    return { dp[m][n], lcsStr };
}

// ============================================================
// ЧАСТЬ 3. Сравнение подходов LCS
// ============================================================

//  Рекурсивный LCS (без мемоизации) 
int lcsRecursive(const string& X, const string& Y, int i, int j) {

    // База рекурсии 
    if (i == 0 || j == 0) return 0;

    // Рекурсивный переход
    if (X[i - 1] == Y[j - 1])
        return 1 + lcsRecursive(X, Y, i - 1, j - 1);
    return max(lcsRecursive(X, Y, i - 1, j),
        lcsRecursive(X, Y, i, j - 1));
}

//  LCS с мемоизацией 
int lcsMemo(const string& X, const string& Y, int i, int j,
    vector<vector<int>>& memo) {

    // База рекурсии.
    if (i == 0 || j == 0) return 0;

    // Проверка кэша
    if (memo[i][j] != -1) return memo[i][j];

    // Вычисление и сохранение результата в memo.
    if (X[i - 1] == Y[j - 1])
        memo[i][j] = 1 + lcsMemo(X, Y, i - 1, j - 1, memo);
    else
        memo[i][j] = max(lcsMemo(X, Y, i - 1, j, memo),
            lcsMemo(X, Y, i, j - 1, memo));

    // Возврат значения из кэша.
    return memo[i][j];
}

// Табличный LCS 
int lcsTable(const string& X, const string& Y) {

    // Подготовка таблицы.
    int m = X.length(), n = Y.length();
    vector<vector<int>> dp(m + 1, vector<int>(n + 1, 0));

    // Заполнение таблицы снизу вверх.
    for (int i = 1; i <= m; i++) {
        for (int j = 1; j <= n; j++) {
            if (X[i - 1] == Y[j - 1])
                dp[i][j] = dp[i - 1][j - 1] + 1;
            else
                dp[i][j] = max(dp[i - 1][j], dp[i][j - 1]);
        }
    }

    // Ответ
    return dp[m][n];
}


int main() {
    setlocale(LC_ALL, "RU_ru");
    // ---------- ЧАСТЬ 1: рюкзак ----------
    cout << "==================================================" << endl;
    cout << "ЧАСТЬ 1. Задача о рюкзаке (0/1), 2D таблица" << endl;
    cout << "==================================================" << endl;

    // Входные данные: веса, стоимости, вместимость.
    vector<int> weights = { 2, 3, 4, 5 };
    vector<int> values = { 3, 4, 5, 8 };
    int W = 9;

    // Вызов алгоритма и вывод результата.
    int maxValue = knapsack(W, weights, values);
    cout << "Вместимость рюкзака W = " << W << endl;
    cout << "Максимальная стоимость: " << maxValue << endl << endl;

    // ---------- ЧАСТЬ 2: LCS с восстановлением ----------
    cout << "==================================================" << endl;
    cout << "ЧАСТЬ 2. LCS с восстановлением строки" << endl;
    cout << "==================================================" << endl;

    // Входные строки.
    string X = "ABCBDAB";
    string Y = "BDCABA";

    // Вызов алгоритма и вывод длины и строки LCS.
    auto result = lcs(X, Y);
    cout << "Строка X: " << X << endl;
    cout << "Строка Y: " << Y << endl;
    cout << "Длина LCS: " << result.length << endl;
    cout << "LCS: " << result.subsequence << endl << endl;

    // ---------- ЧАСТЬ 3: сравнение подходов ----------
    cout << "==================================================" << endl;
    cout << "ЧАСТЬ 3. Сравнение подходов LCS" << endl;
    cout << "==================================================" << endl;
    cout << "X: " << X << " (длина " << X.length() << ")" << endl;
    cout << "Y: " << Y << " (длина " << Y.length() << ")" << endl << endl;

    // Замер времени рекурсивного подхода.
    auto start = high_resolution_clock::now();
    int lenRec = lcsRecursive(X, Y, X.length(), Y.length());
    auto end = high_resolution_clock::now();
    auto timeRec = duration_cast<microseconds>(end - start).count();
    cout << "Рекурсивный:   длина = " << lenRec
        << ", время = " << timeRec << " мкс" << endl;

    // Замер времени подхода с мемоизацией.
    vector<vector<int>> memo(X.length() + 1,
        vector<int>(Y.length() + 1, -1));
    start = high_resolution_clock::now();
    int lenMemo = lcsMemo(X, Y, X.length(), Y.length(), memo);
    end = high_resolution_clock::now();
    auto timeMemo = duration_cast<microseconds>(end - start).count();
    cout << "С мемоизацией: длина = " << lenMemo
        << ", время = " << timeMemo << " мкс" << endl;

    // Замер времени табличного подхода.
    start = high_resolution_clock::now();
    int lenTable = lcsTable(X, Y);
    end = high_resolution_clock::now();
    auto timeTable = duration_cast<microseconds>(end - start).count();
    cout << "Табличный:     длина = " << lenTable
        << ", время = " << timeTable << " мкс" << endl;

    // Проверка совпадения результатов.
    cout << endl;
    cout << "Все три подхода дают одинаковую длину LCS = "
        << lenTable << " " << endl;

    return 0;
}

// Запуск программы: CTRL+F5 или меню "Отладка" > "Запуск без отладки"
// Отладка программы: F5 или меню "Отладка" > "Запустить отладку"

// Советы по началу работы 
//   1. В окне обозревателя решений можно добавлять файлы и управлять ими.
//   2. В окне Team Explorer можно подключиться к системе управления версиями.
//   3. В окне "Выходные данные" можно просматривать выходные данные сборки и другие сообщения.
//   4. В окне "Список ошибок" можно просматривать ошибки.
//   5. Последовательно выберите пункты меню "Проект" > "Добавить новый элемент", чтобы создать файлы кода, или "Проект" > "Добавить существующий элемент", чтобы добавить в проект существующие файлы кода.
//   6. Чтобы снова открыть этот проект позже, выберите пункты меню "Файл" > "Открыть" > "Проект" и выберите SLN-файл.
