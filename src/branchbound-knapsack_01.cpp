#include <algorithm>
#include <chrono>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <queue>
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

struct Node {
    int level;
    double currentWeight;
    double currentValue;
    double upperBound;
    vector<int> choice;
};

struct NodeCmp {
    bool operator()(const Node& a, const Node& b) const {
        return a.upperBound < b.upperBound;
    }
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

double bound(const Node& node, int n, double capacity, const vector<Item>& items) {
    double remaining = capacity - node.currentWeight;
    double upper = node.currentValue;
    int i = node.level;

    while (i < n && items[i].weight <= remaining) {
        upper += items[i].value;
        remaining -= items[i].weight;
        ++i;
    }

    if (i < n) {
        upper += items[i].density * remaining;
    }

    return upper;
}

void initializeBestByGreedy(double capacity, const vector<Item>& items, double& bestValue, vector<int>& bestChoice) {
    double remaining = capacity;
    bestValue = 0;
    bestChoice.assign(items.size(), 0);

    for (size_t i = 0; i < items.size(); ++i) {
        if (items[i].weight <= remaining) {
            bestChoice[i] = 1;
            bestValue += items[i].value;
            remaining -= items[i].weight;
        }
    }
}

void branchBound(int n,
                 double capacity,
                 const vector<Item>& items,
                 double& bestValue,
                 vector<int>& bestChoice,
                 long long& nodeCount,
                 long long& transitionCount,
                 long long& pruneCount,
                 bool& timedOut,
                 const Clock::time_point& deadline) {
    initializeBestByGreedy(capacity, items, bestValue, bestChoice);
    nodeCount = 0;
    transitionCount = 0;
    pruneCount = 0;

    priority_queue<Node, vector<Node>, NodeCmp> pq;
    Node root{0, 0, 0, 0, {}};
    root.upperBound = bound(root, n, capacity, items);
    pq.push(root);

    while (!pq.empty()) {
        if (Clock::now() >= deadline) {
            timedOut = true;
            return;
        }

        Node current = pq.top();
        pq.pop();
        ++nodeCount;

        if (current.upperBound <= bestValue) {
            ++pruneCount;
            break;
        }
        if (current.level == n) {
            continue;
        }

        int k = current.level;
        if (current.currentWeight + items[k].weight <= capacity) {
            ++transitionCount;
            Node left = current;
            left.level = k + 1;
            left.currentWeight += items[k].weight;
            left.currentValue += items[k].value;
            left.choice.push_back(1);
            left.upperBound = bound(left, n, capacity, items);

            if (left.currentValue > bestValue) {
                bestValue = left.currentValue;
                bestChoice = left.choice;
                bestChoice.resize(n, 0);
            }
            if (left.upperBound > bestValue) {
                pq.push(left);
            } else {
                ++pruneCount;
            }
        }

        ++transitionCount;
        Node right = current;
        right.level = k + 1;
        right.choice.push_back(0);
        right.upperBound = bound(right, n, capacity, items);
        if (right.upperBound > bestValue) {
            pq.push(right);
        } else {
            ++pruneCount;
        }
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

int main() {
    int n;
    double capacity;
    vector<Item> items;

    if (!readData("input.txt", n, capacity, items)) {
        return 1;
    }

    sort(items.begin(), items.end(), [](const Item& a, const Item& b) {
        return a.density > b.density;
    });

    double bestValue;
    vector<int> bestChoice;
    long long nodeCount;
    long long transitionCount;
    long long pruneCount;
    bool timedOut = false;

    auto startTime = Clock::now();
    auto deadline = startTime + chrono::milliseconds(TIME_LIMIT_MS);
    branchBound(n, capacity, items, bestValue, bestChoice, nodeCount, transitionCount, pruneCount, timedOut, deadline);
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
    csv << "分支限界法,input.txt,"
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
