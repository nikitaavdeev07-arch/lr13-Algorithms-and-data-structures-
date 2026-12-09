// Project3.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include <iostream>
#include <vector>
#include <algorithm>
#include <map>
#include <string>
using namespace std;

struct Road {
    int u, v, cost;
    Road(int u, int v, int c) : u(u), v(v), cost(c) {}

    // Сортировка по стоимости (по возрастанию)
    bool operator<(const Road& other) const { return cost < other.cost; }
};

class DSU {
private:
    vector<int> parent;   // родитель вершины
    vector<int> rank_;    // ранг (высота) дерева множества

public:
    // Инициализация (каждая вершина своё множество, ранг 0)
    DSU(int n) {
        parent.resize(n);
        rank_.resize(n, 0);
        for (int i = 0; i < n; i++) parent[i] = i;
    }

    // find(x) с сжатием путей
    int find(int x) {
        if (parent[x] != x) parent[x] = find(parent[x]);
        return parent[x];
    }

    // Объединение по рангу
    void unite(int x, int y) {
        int rx = find(x), ry = find(y);
        if (rx == ry) return;
        if (rank_[rx] < rank_[ry]) parent[rx] = ry;
        else if (rank_[rx] > rank_[ry]) parent[ry] = rx;
        else { parent[ry] = rx; rank_[rx]++; }
    }

    // Проверка принадлежности одному множеству
    bool connected(int x, int y) { return find(x) == find(y); }
};

int main() {
    setlocale(LC_ALL, "RU_ru");
    vector<string> cityNames = { "A", "B", "C", "D", "E", "F" };
    map<string, int> cityIndex;
    for (int i = 0; i < (int)cityNames.size(); i++)
        cityIndex[cityNames[i]] = i;

    int N = cityNames.size(); // количество городов

    // Формирование списока возможных дорог по условию.
    vector<Road> roads;
    roads.push_back(Road(cityIndex["A"], cityIndex["B"], 4));
    roads.push_back(Road(cityIndex["A"], cityIndex["C"], 3));
    roads.push_back(Road(cityIndex["B"], cityIndex["C"], 2));
    roads.push_back(Road(cityIndex["B"], cityIndex["D"], 2));
    roads.push_back(Road(cityIndex["C"], cityIndex["E"], 3));
    roads.push_back(Road(cityIndex["D"], cityIndex["E"], 5));
    roads.push_back(Road(cityIndex["E"], cityIndex["F"], 5));

    // Сортировка дорог по стоимости
    sort(roads.begin(), roads.end());

    // Инициализация DSU и переменных результата
    DSU dsu(N);
    int totalCost = 0;             // суммарная стоимость строительства
    vector<Road> mstRoads;         // выбранные дороги

     // Выбор дорог
    for (const Road& r : roads) {
        if (!dsu.connected(r.u, r.v)) {
            dsu.unite(r.u, r.v);
            totalCost += r.cost;
            mstRoads.push_back(r);
            if ((int)mstRoads.size() == N - 1) break; // MST готов
        }
    }

    // Проверка связности.
    if ((int)mstRoads.size() != N - 1) {
        cout << "Граф не связный! Компоненты связности:" << endl;

        // Группировка городов по корню их множества
        map<int, vector<string>> components;
        for (int i = 0; i < N; i++) {
            components[dsu.find(i)].push_back(cityNames[i]);
        }

        // Печать каждого компонента
        int compNum = 1;
        for (auto& pair : components) {
            int root = pair.first;
            vector<string>& cities = pair.second;

            cout << "  Компонент " << compNum++ << ": ";
            for (size_t i = 0; i < cities.size(); i++) {
                if (i) cout << ", ";
                cout << cities[i];
            }
            cout << endl;
        }
    }
    else {
        // Вывод
        cout << "Минимальная стоимость: " << totalCost << endl;
        cout << "Дороги для строительства:" << endl;
        for (const Road& r : mstRoads) {
            cout << "  " << cityNames[r.u] << "-" << cityNames[r.v]
                << " (" << r.cost << ")" << endl;
        }
    }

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
