#include <algorithm>
#include <chrono>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <vector>

using namespace std;
using Clock = chrono::high_resolution_clock;

constexpr long long TIME_LIMIT_MS = 30000;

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

int main() {
    ifstream fin("input.txt");
    ofstream fout("output.txt");
    ofstream csv("metrics.csv");

    if (!fin.is_open()) {
        cerr << "Error: cannot open input.txt" << endl;
        return 1;
    }
    if (!fout.is_open()) {
        cerr << "Error: cannot open output.txt" << endl;
        return 1;
    }
    if (!csv.is_open()) {
        cerr << "Error: cannot open metrics.csv" << endl;
        return 1;
    }

    skipUtf8Bom(fin);

    int n;
    long long capacityInput;
    if (!(fin >> n >> capacityInput)) {
        cerr << "Error: invalid input header" << endl;
        return 1;
    }
    if (capacityInput < 0 || capacityInput > numeric_limits<int>::max()) {
        cerr << "Error: capacity is too large" << endl;
        return 1;
    }
    int capacity = static_cast<int>(capacityInput);

    vector<int> weight(n + 1);
    vector<long long> value(n + 1);
    for (int i = 1; i <= n; ++i) {
        long long weightInput;
        if (!(fin >> weightInput >> value[i])) {
            cerr << "Error: invalid item data at item " << i << endl;
            return 1;
        }
        if (weightInput < 0 || weightInput > numeric_limits<int>::max()) {
            cerr << "Error: item weight is too large at item " << i << endl;
            return 1;
        }
        weight[i] = static_cast<int>(weightInput);
    }

    auto startTime = Clock::now();
    auto deadline = startTime + chrono::milliseconds(TIME_LIMIT_MS);

    vector<long long> previous(capacity + 1, 0);
    vector<long long> current(capacity + 1, 0);
    vector<vector<unsigned char>> take(n + 1, vector<unsigned char>(capacity + 1, 0));

    long long stateNodeCount = 0;
    long long transitionCount = 0;
    bool timedOut = false;
    int processedItems = 0;

    for (int i = 1; i <= n; ++i) {
        if (Clock::now() >= deadline) {
            timedOut = true;
            break;
        }

        current = previous;
        bool rowCompleted = true;
        for (int c = 0; c <= capacity; ++c) {
            if ((c & 4095) == 0 && Clock::now() >= deadline) {
                timedOut = true;
                rowCompleted = false;
                break;
            }

            ++stateNodeCount;
            if (c >= weight[i]) {
                long long candidate = previous[c - weight[i]] + value[i];
                ++transitionCount;
                if (candidate > current[c]) {
                    current[c] = candidate;
                    take[i][c] = 1;
                }
            }
        }

        if (!rowCompleted) {
            break;
        }

        previous.swap(current);
        processedItems = i;
    }

    vector<int> selected;
    int c = capacity;
    long long selectedWeight = 0;
    long long selectedValue = 0;
    for (int i = processedItems; i >= 1; --i) {
        if (take[i][c]) {
            selected.push_back(i);
            c -= weight[i];
            selectedWeight += weight[i];
            selectedValue += value[i];
        }
    }
    reverse(selected.begin(), selected.end());

    auto endTime = Clock::now();
    double runningTimeMs = chrono::duration<double, milli>(endTime - startTime).count();

    long long bestValue = previous[capacity];
    long long takeCellCount = 1LL * (n + 1) * (capacity + 1);
    long long spaceBytes = 2LL * (capacity + 1) * static_cast<long long>(sizeof(long long)) +
                           takeCellCount * static_cast<long long>(sizeof(unsigned char)) +
                           1LL * (n + 1) * static_cast<long long>(sizeof(int)) +
                           1LL * (n + 1) * static_cast<long long>(sizeof(long long)) +
                           static_cast<long long>(selected.capacity()) * static_cast<long long>(sizeof(int));
    double spaceMB = spaceBytes / 1024.0 / 1024.0;

    long long prunedNodeCount = 0;
    double pruningRate = 0.0;

    fout << bestValue << '\n';
    for (int index : selected) {
        fout << weight[index] << ' ' << value[index] << '\n';
    }

    csv << "\xEF\xBB\xBF";
    csv << "算法,输入文件,物品数量,背包容量,最优总价值,解质量,"
        << "选中物品数量,选中物品总重量,选中物品总价值,"
        << "运行时间(毫秒),状态节点数,状态转移次数,"
        << "空间开销(字节),空间开销(MB),剪枝节点数,剪枝率\n";
    csv << "动态规划,input.txt,"
        << n << ','
        << capacity << ','
        << bestValue << ','
        << (timedOut ? "未完成(超时-当前最好解)" : "精确最优") << ','
        << selected.size() << ','
        << selectedWeight << ','
        << selectedValue << ','
        << fixed << setprecision(3) << runningTimeMs << ','
        << stateNodeCount << ','
        << transitionCount << ','
        << spaceBytes << ','
        << fixed << setprecision(6) << spaceMB << ','
        << prunedNodeCount << ','
        << fixed << setprecision(6) << pruningRate << '\n';

    return 0;
}
