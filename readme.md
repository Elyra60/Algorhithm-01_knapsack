# 代码文件说明

本目录的源代码位于 `src/` 文件夹中，均为 0-1 背包问题求解程序。项目中未提供独立的 `.h` 头文件，四个算法均以单个 `.cpp` 文件实现。

## `src/dp-knapsack_01.cpp`

**功能**：使用动态规划算法求解 0-1 背包问题。程序用一维滚动数组计算最优值，并用 `take` 表回溯选中物品；设置 30000 ms 时间限制。主要函数为 `skipUtf8Bom` 和 `main`。

**输入的参数及格式**：无命令行参数。程序在运行目录读取 `input.txt`。输入格式为：第一行 `n capacity`，表示物品数量和背包容量；之后 `n` 行每行 `weight value` ，表示一个物品的重量和价值。

**输出文件名称及格式**：
- `output.txt`：第一行为最优总价值，之后每行输出一个被选中物品的 `weight value`。
- `metrics.csv`：CSV 格式，记录算法名称、输入文件、物品数量、背包容量、解质量、选中物品数量、运行时间、状态节点数、状态转移次数、空间开销、剪枝节点数和剪枝率等指标。

## `src/greedy-knapsack_01.cpp`

**功能**：使用按价值密度降序排序的贪心算法求解 0-1 背包近似解。主要函数为 `skipUtf8Bom`、`readData`、`greedyKnapsack` 和 `main`。

**输入的参数及格式**：无命令行参数。程序在运行目录读取 `input.txt`。输入格式为：第一行 `n capacity`；之后 `n` 行每行 `weight value`。

**输出文件名称及格式**：
- `output.txt`：第一行为贪心得到的总价值，之后每行输出一个被选中物品的 `weight value`。
- `metrics.csv`：CSV 格式，记录贪心算法的实验指标，包括运行时间、状态节点数、状态转移次数、空间开销等。

## `src/branchbound-knapsack_01.cpp`

**功能**：使用优先队列分支限界法求解 0-1 背包问题。程序先按价值密度排序，用贪心解初始化下界，再用分数背包上界函数剪枝搜索。主要函数/结构为 `Item`、`Node`、`NodeCmp`、`skipUtf8Bom`、`bound`、`initializeBestByGreedy`、`branchBound`、`readData` 和 `main`。

**输入的参数及格式**：无命令行参数。程序在运行目录读取 `input.txt`。输入格式为：第一行 `n capacity`；之后 `n` 行每行 `weight value`。

**输出文件名称及格式**：
- `output.txt`：第一行为当前最优总价值，之后每行输出一个被选中物品的 `weight value`。
- `metrics.csv`：CSV 格式，记录分支限界法的实验指标，包括运行时间、状态节点数、状态转移次数、剪枝节点数、剪枝率和空间开销等。

## `src/traceback-knapsack_01.cpp`

**功能**：使用回溯法求解 0-1 背包问题。程序按价值密度排序，采用分数背包上界函数剪枝，并以贪心解初始化当前最优解。主要函数为 `skipUtf8Bom`、`bound`、`initializeBestByGreedy`、`backtrack`、`readData` 和 `main`。

**输入的参数及格式**：无命令行参数。程序在运行目录读取 `input.txt`。输入格式为：第一行 `n capacity`；之后 `n` 行每行 `weight value`。

**输出文件名称及格式**：
- `output.txt`：第一行为当前最优总价值，之后每行输出一个被选中物品的 `weight value`。
- `metrics.csv`：CSV 格式，记录回溯法的实验指标，包括运行时间、状态节点数、状态转移次数、剪枝节点数、剪枝率和空间开销等。

# 数据文件说明

数据文件位于 `data/` 文件夹中，均为 0-1 背包问题实例。文件统一采用文本格式：第一行包含两个数 `n capacity`，分别表示物品数量和背包容量；之后 `n` 行每行包含两个数 `weight value`，分别表示物品重量和物品价值。

## `data/knapsack_01-FSU-01.txt` 至 `data/knapsack_01-FSU-08.txt`

- **来源**：FSU 0-1 背包数据集，共 8 个实例。
- **格式**：文本文件，第一行 `n capacity`，后续每行 `weight value`。
- **主要规模参数**：物品数量 `n` 范围为 5-24；背包容量范围为 26-6404180。

## `data/knapsack_01-UU_low-01.txt` 至 `data/knapsack_01-UU_low-10.txt`

- **来源**：Pisinger low-dimensional uncorrelated 数据集，共 10 个小规模实例。
- **格式**：文本文件，第一行 `n capacity`，后续每行 `weight value`。
- **主要规模参数**：物品数量 `n` 范围为 4-23；背包容量范围为 11-10000。

## `data/knapsack_01-UU_large-01.txt` 至 `data/knapsack_01-UU_large-21.txt`

- **来源**：Pisinger large uncorrelated 数据集，共 21 个较大规模实例。
- **格式**：文本文件，第一行 `n capacity`，后续每行 `weight value`。
- **主要规模参数**：物品数量 `n` 范围为 100-10000；背包容量范围为 995-49877。

## `data/knapsack_01-JJ-01.txt` 至 `data/knapsack_01-JJ-50.txt`

- **来源**：Jooken-Janssen 0-1 背包数据集，共 50 个实例。
- **格式**：文本文件，第一行 `n capacity`，后续每行 `weight value`。
- **主要规模参数**：物品数量 `n` 范围为 400-1200；背包容量范围为 1000000-10000000000。

## `data/knapsack_01-Pi_hard-01.txt` 至 `data/knapsack_01-Pi_hard-11.txt`

- **来源**：Pisinger hard instances 数据集，共 11 个困难实例。
- **格式**：文本文件，第一行 `n capacity`，后续每行 `weight value`。
- **主要规模参数**：物品数量 `n` 范围为 20-10000；背包容量范围为 5247-3358440。

# 结果文件说明

实验结果文件位于 `experiments/` 文件夹中，均为 `.txt` 文本文件。文件命名格式为 `算法名称-数据源名称-序号.txt`，其中算法名称包括 `dp`、`greedy`、`branchbound`、`traceback`，数据源名称包括 `FSU`、`UU_low`、`UU_large`、`JJ`、`Pi_hard`。每个结果文件对应一个算法在一个数据实例上的一次运行结果。

## `experiments/dp-*.txt`

- **使用的应用程序名称**：`dp-knapsack_01.cpp` 编译生成的动态规划程序。
- **调用的函数名称**：`main` 中执行动态规划状态转移，并调用 `skipUtf8Bom` 处理输入 BOM。
- **参数设置**：输入文件为对应数据实例复制成的 `input.txt`；时间限制为 30000 ms；容量需可转换为 `int`。
- **文件格式**：文本文件，每行采用 `字段名: 值` 格式，记录算法、数据集、实例名称、物品数量、背包容量、最优总价值、解质量、选中物品数量、运行时间、状态节点数、状态转移次数、空间开销等指标。

## `experiments/greedy-*.txt`

- **使用的应用程序名称**：`greedy-knapsack_01.cpp` 编译生成的贪心算法程序。
- **调用的函数名称**：`readData` 读取数据，`greedyKnapsack` 求解，`main` 写出结果。
- **参数设置**：输入文件为对应数据实例复制成的 `input.txt`；时间限制为 30000 ms；按 `value / weight` 的价值密度降序选择物品。
- **文件格式**：文本文件，每行采用 `字段名: 值` 格式，记录算法、数据集、实例名称、物品数量、背包容量、解质量、选中物品数量、总重量、总价值、运行时间和空间开销等指标。

## `experiments/branchbound-*.txt`

- **使用的应用程序名称**：`branchbound-knapsack_01.cpp` 编译生成的分支限界法程序。
- **调用的函数名称**：`readData` 读取数据，`initializeBestByGreedy` 初始化下界，`bound` 计算上界，`branchBound` 搜索，`main` 写出结果。
- **参数设置**：输入文件为对应数据实例复制成的 `input.txt`；时间限制为 30000 ms；使用优先队列按上界扩展节点。
- **文件格式**：文本文件，每行采用 `字段名: 值` 格式，记录算法、数据集、实例名称、物品数量、背包容量、最优总价值、解质量、节点数、状态转移次数、剪枝节点数、剪枝率、空间开销等指标。当前目录中 `branchbound-Pi_hard-11.txt` 未提供，其余分支限界结果共 99 个文件。

## `experiments/traceback-*.txt`

- **使用的应用程序名称**：`traceback-knapsack_01.cpp` 编译生成的回溯法程序。
- **调用的函数名称**：`readData` 读取数据，`initializeBestByGreedy` 初始化最优值，`bound` 计算上界，`backtrack` 递归搜索，`main` 写出结果。
- **参数设置**：输入文件为对应数据实例复制成的 `input.txt`；时间限制为 30000 ms；使用上界函数进行剪枝。
- **文件格式**：文本文件，每行采用 `字段名: 值` 格式，记录算法、数据集、实例名称、物品数量、背包容量、最优总价值、解质量、节点数、状态转移次数、剪枝节点数、剪枝率、空间开销等指标。

结果文件数量统计：`dp` 100 个，`greedy` 100 个，`traceback` 100 个，`branchbound` 99 个；总计 399 个实验结果文件。

# Algorhithm-01_knapsack
