// Project2.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

// СТРУКТУРА Edge 
struct Edge {
    int u, v, weight;
    Edge(int u, int v, int w) : u(u), v(v), weight(w) {}

    // Cортировка по весу (по возрастанию)
    bool operator<(const Edge& other) const {
        return weight < other.weight;
    }
};

class SimpleDSU {
private:
    vector<int> parent; // parent[i] — представитель множества для i

public:
    // Инициализация (каждая вершина отдельное множество)
    SimpleDSU(int n) {
        parent.resize(n);
        for (int i = 0; i < n; i++) parent[i] = i;
    }

    // Поиск корня множества, содержащего x.
    int find(int x) {
        if (parent[x] != x) {
            parent[x] = find(parent[x]); // сжатие пути
        }
        return parent[x];
    }

    // Объединение множества, содержащие x и y.
    void unite(int x, int y) {
        int rx = find(x);
        int ry = find(y);
        if (rx != ry) parent[ry] = rx;
    }

    // Проверка
    bool connected(int x, int y) {
        return find(x) == find(y);
    }
};

class KruskalMST {
private:
    int V;                  // количество вершин
    vector<Edge> edges;     // список всех рёбер графа

public:
    KruskalMST(int vertices) : V(vertices) {}

    // Добавление ребра в общий список
    void addEdge(int u, int v, int weight) {
        edges.push_back(Edge(u, v, weight));
    }

    int kruskalMST() {
        // Сортировка всех рёбер по весу.
        sort(edges.begin(), edges.end());

        // Инициализация DSU.
        SimpleDSU dsu(V);
        int totalWeight = 0;   // суммарный вес MST
        int edgesUsed = 0;     // сколько рёбер уже добавлено в MST

        cout << "Рёбра MST в порядке добавления:" << endl;

        // Перебор рёбер в порядке возрастания веса.
        for (const Edge& e : edges) {
            if (!dsu.connected(e.u, e.v)) {
                dsu.unite(e.u, e.v);         // объединяем компоненты
                totalWeight += e.weight;      // учитываем вес
                edgesUsed++;

                cout << "  " << e.u << " - " << e.v
                    << " (вес: " << e.weight << ")" << endl;
            }
            // Ранний выход: в MST ровно V-1 рёбер
            if (edgesUsed == V - 1) break;
        }

        // Проверка связности.
        if (edgesUsed != V - 1) {
            cout << "Граф не связный!" << endl;
            return -1;
        }

        return totalWeight;
    }
};

int main() {
    setlocale(LC_ALL, "RU_ru");
    KruskalMST g(6);

    // Заполнение
    g.addEdge(0, 1, 4); // A-B
    g.addEdge(0, 2, 3); // A-C
    g.addEdge(1, 2, 2); // B-C
    g.addEdge(1, 3, 2); // B-D
    g.addEdge(2, 4, 3); // C-E
    g.addEdge(3, 4, 5); // D-E
    g.addEdge(4, 5, 5); // E-F

    int total = g.kruskalMST();
    cout << "Минимальная стоимость: " << total << endl;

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
