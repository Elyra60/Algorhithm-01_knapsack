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

int n;
double capacity;
vector<Item> items;
vector<int> choice;
vector<int> bestChoice;
double currentWeight;
double currentValue;
double bestValue;
long long nodeCount;
long long transitionCount;
long long pruneCount;
Clock::time_point deadline;
bool timedOut;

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

double bound(int k) {
    double remaining = capacity - currentWeight;
    double upper = currentValue;

    for (int i = k; i < n && remaining > 0; ++i) {
        if (items[i].weight <= remaining) {
            upper += items[i].value;
            remaining -= items[i].weight;
        } else {
            upper += items[i].density * remaining;
            break;
        }
    }

    return upper;
}

void initializeBestByGreedy() {
    double remaining = capacity;
    bestValue = 0;
    fill(bestChoice.begin(), bestChoice.end(), 0);

    for (int i = 0; i < n; ++i) {
        if (items[i].weight <= remaining) {
            bestChoice[i] = 1;
            bestValue += items[i].value;
            remaining -= items[i].weight;
        }
    }
}

void backtrack(int k) {
    if (Clock::now() >= deadline) {
        timedOut = true;
        return;
    }

    ++nodeCount;

    if (bound(k) <= bestValue) {
        ++pruneCount;
        return;
    }

    if (k == n) {
        if (currentValue > bestValue) {
            bestValue = currentValue;
            bestChoice = choice;
        }
        return;
    }

    if (currentWeight + items[k].weight <= capacity) {
        ++transitionCount;
        choice[k] = 1;
        currentWeight += items[k].weight;
        currentValue += items[k].value;
        backtrack(k + 1);
        currentWeight -= items[k].weight;
        currentValue -= items[k].value;
        if (timedOut) {
            return;
        }
    }

    ++transitionCount;
    choice[k] = 0;
    backtrack(k + 1);
}

bool readData(const string& filename) {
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

int main() {
    if (!readData("input.txt")) {
        return 1;
    }

    sort(items.begin(), items.end(), [](const Item& a, const Item& b) {
        return a.density > b.density;
    });

    choice.assign(n, 0);
    bestChoice.assign(n, 0);
    currentWeight = 0;
    currentValue = 0;
    nodeCount = 0;
    transitionCount = 0;
    pruneCount = 0;
    timedOut = false;
    initializeBestByGreedy();

    auto startTime = Clock::now();
    deadline = startTime + chrono::milliseconds(TIME_LIMIT_MS);
    backtrack(0);
    auto endTime = Clock::now();
    double runningTimeMs = chrono::duration<double, milli>(endTime - startTime).count();

    vector<Item> selected;
    double selectedWeight = 0;
    for (int i = 0; i < n; ++i) {
        if (bestChoice[i] == 1) {
            selected.push_back(items[i]);
            selectedWeight += items[i].weight;
        }
    }
    sort(selected.begin(), selected.end(), [](const Item& a, const Item& b) {
        return a.id < b.id;
    });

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

    fout << bestValue << '\n';
    for (const auto& item : selected) {
        fout << item.weight << ' ' << item.value << '\n';
    }

    long long spaceBytes = static_cast<long long>(items.capacity() * sizeof(Item) +
                                                  choice.capacity() * sizeof(int) +
                                                  bestChoice.capacity() * sizeof(int) +
                                                  selected.capacity() * sizeof(Item));
    double spaceMB = spaceBytes / 1024.0 / 1024.0;
    double pruningRate = nodeCount + pruneCount == 0
                             ? 0.0
                             : static_cast<double>(pruneCount) / static_cast<double>(nodeCount + pruneCount);

    csv << "\xEF\xBB\xBF";
    csv << "算法,输入文件,物品数量,背包容量,最优总价值,解质量,"
        << "选中物品数量,选中物品总重量,选中物品总价值,"
        << "运行时间(毫秒),状态节点数,状态转移次数,"
        << "空间开销(字节),空间开销(MB),剪枝节点数,剪枝率\n";
    csv << "回溯法,input.txt,"
        << n << ','
        << fixed << setprecision(0) << capacity << ','
        << bestValue << ','
        << (timedOut ? "未完成(超时-当前最好解)" : "精确最优") << ','
        << selected.size() << ','
        << selectedWeight << ','
        << bestValue << ','
        << fixed << setprecision(3) << runningTimeMs << ','
        << nodeCount << ','
        << transitionCount << ','
        << spaceBytes << ','
        << fixed << setprecision(6) << spaceMB << ','
        << pruneCount << ','
        << fixed << setprecision(6) << pruningRate << '\n';

    return 0;
}
