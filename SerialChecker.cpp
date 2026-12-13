#include <iostream>
#include <string>
#include <vector>
#include <cctype>
#include <algorithm>
#include <set>

struct Operation {
    int time;
    int operation; // 0 is read, 1 is write
    std::string op_target; // for example, if operation = 1 and op_target = "A", it means write(A)
    int transaction;
};

bool hasCycle(int u, const std::vector<std::set<int>>& graph, std::vector<int>& color) {
    color[u] = 1;
    for (int v : graph[u]) {
        if (color[v] == 1) {
            return true;
        }

        if (color[v] == 0 && hasCycle(v, graph, color)) {
            return true;
        }
    }
    color[u] = 2;
    return false;
}

int main() {
    std::vector<Operation> ops;

    // read from the input file and construct the operations structs

    int txn = -1;
    std::string line;

    
    while (std::getline(std::cin, line)) {
        std::string s;
        for (char c : line) {
            if (!std::isspace(static_cast<unsigned char>(c))) {
                s += c;
            } 
        }

        if (s.empty()) continue;

        if (s == "T") {
            ++txn;
            continue;
        }

        // TIME,OPERATION(TARGET)
        std::size_t comma = s.find(',');
        std::size_t open = s.find('(', comma);
        std::size_t close = s.find(')', open);
        if (txn < 0 || comma == std::string::npos ||
            open == std::string::npos || close == std::string::npos) {
            continue;
        }

        Operation op;
        op.time = std::stoi(s.substr(0, comma));

        std::string name = s.substr(comma + 1, open - comma - 1);
        op.operation = (std::toupper(static_cast<unsigned char>(name[0])) == 'W') ? 1 : 0;

        op.op_target = s.substr(open + 1, close - open - 1);
        op.transaction = txn;

        ops.push_back(op);
    }

    std::stable_sort(
        ops.begin(), 
        ops.end(),
        [](const Operation& a, const Operation& b) 
        { return a.time < b.time; }
    );


	// construct graph of transactions

    int n = txn + 1;
    std::vector<std::set<int>> graph(n);

    for (int i = 0; i < ops.size(); ++i) {
        for (int j = i + 1; j < ops.size(); ++j) {
            const Operation& a = ops[i];
            const Operation& b = ops[j];

            if (a.transaction != b.transaction 
                && a.op_target == b.op_target 
                && (a.operation == 1 || b.operation == 1)) {
                graph[a.transaction].insert(b.transaction);
            }
        }
    }

    // 1 if conflict serialiable (theres no cycle), 0 if NOT conflict serailzable (there is a cycle)
    int result = 1;
    std::vector<int> color(graph.size(), 0);
    for (int u = 0; u < (int)graph.size(); ++u) {
        if (color[u] == 0 && hasCycle(u, graph, color)) {
            result = 0;
            break;
        }

    }

    std::cout << result << std::endl;

}