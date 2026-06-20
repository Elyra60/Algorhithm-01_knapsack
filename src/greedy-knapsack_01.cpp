#include <algorithm>
#include <chrono>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <vector>

using namespace std;
using Clock = chrono::high_resolution_clock;

constexpr long long TIME_LIMIT_MS = 30000;

struct Item {
    int id;
    double weight;
    double value;
    double density;
};

void skipUtf8Bom(ifstream& infile) {
    if (infile.peek() != 0xEF) {
        return;
    }

    char bom[3];
    infile.read(bom, 3);
    if (!(static_cast<unsigned char>(bom[0]) == 0xEF &&
          static_cast<unsigned char>(bom[1]) == 0xBB &&
          static_cast<unsigned char>(bom[2]) == 0xBF)) {
        infile.clear();
        infile.seekg(0);
    }
}

bool readData(const string& filename, int& n, double& capacity, vector<Item>& items) {
    ifstream infile(filename);
    if (!infile.is_open()) {
        cerr << "Error: cannot open file " << filename << endl;
        return false;
    }
    skipUtf8Bom(infile);

    if (!(infile >> n >> capacity)) {
        cerr << "Error: invalid input header" << endl;
        return false;
    }

    items.resize(n);
    for (int i = 0; i < n; ++i) {
        items[i].id = i + 1;
        if (!(infile >> items[i].weight >> items[i].value)) {
            cerr << "Error: invalid item data at item " << i + 1 << endl;
            return false;
        }
        items[i].density = items[i].value / items[i].weight;
    }

    return true;
}

void greedyKnapsack(double capacity,
                    vector<Item> items,
                    double& totalValue,
                    vector<Item>& selected,
                    long long& stateNodeCount,
                    bool& timedOut,
                    const Clock::time_point& deadline) {
    sort(items.begin(), items.end(), [](const Item& a, const Item& b) {
        return a.density > b.density;
    });

    totalValue = 0;
    double remaining = capacity;
    for (const auto& item : items) {
        if (Clock::now() >= deadline) {
            timedOut = true;
            break;
        }

        ++stateNodeCount;
        if (item.weight <= remaining) {
            selected.push_back(item);
            totalValue += item.value;
            remaining -= item.weight;
        }
    }

    sort(selected.begin(), selected.end(), [](const Item& a, const Item& b) {
        return a.id < b.id;
    });
}

int main() {
    int n;
    double capacity;
    vector<Item> items;

    if (!readData("input.txt", n, capacity, items)) {
        return 1;
    }

    double totalValue;
    vector<Item> selected;
    long long stateNodeCount = 0;
    bool timedOut = false;

    auto startTime = Clock::now();
    auto deadline = startTime + chrono::milliseconds(TIME_LIMIT_MS);
    greedyKnapsack(capacity, items, totalValue, selected, stateNodeCount, timedOut, deadline);
    auto endTime = Clock::now();
    double runningTimeMs = chrono::duration<double, milli>(endTime - startTime).count();

    ofstream fout("output.txt");
    if (!fout.is_open()) {
        cerr << "Error: cannot open output.txt" << endl;
        return 1;
    }
    ofstream csv("metrics.csv");
    if (!csv.is_open()) {
        cerr << "Error: cannot open metrics.csv" << endl;
        return 1;
    }

    fout << totalValue << '\n';
    double selectedWeight = 0;
    for (const auto& item : selected) {
        fout << item.weight << ' ' << item.value << '\n';
        selectedWeight += item.weight;
    }

    long long transitionCount = stateNodeCount;
    long long prunedNodeCount = 0;
    double pruningRate = 0.0;
    long long spaceBytes = static_cast<long long>(items.capacity() * sizeof(Item) +
                                                  selected.capacity() * sizeof(Item));
    double spaceMB = spaceBytes / 1024.0 / 1024.0;

    csv << "\xEF\xBB\xBF";
    csv << "算法,输入文件,物品数量,背包容量,最优总价值,解质量,"
        << "选中物品数量,选中物品总重量,选中物品总价值,"
        << "运行时间(毫秒),状态节点数,状态转移次数,"
        << "空间开销(字节),空间开销(MB),剪枝节点数,剪枝率\n";
    csv << "贪心算法,input.txt,"
        << n << ','
        << fixed << setprecision(0) << capacity << ','
        << totalValue << ','
        << (timedOut ? "未完成(超时-当前最好解)" : "近似解") << ','
        << selected.size() << ','
        << selectedWeight << ','
        << totalValue << ','
        << fixed << setprecision(3) << runningTimeMs << ','
        << stateNodeCount << ','
        << transitionCount << ','
        << spaceBytes << ','
        << fixed << setprecision(6) << spaceMB << ','
        << prunedNodeCount << ','
        << fixed << setprecision(6) << pruningRate << '\n';

    return 0;
}
