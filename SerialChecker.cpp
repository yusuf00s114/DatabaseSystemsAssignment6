#include <iostream>
#include <string>
#include <vector>
#include <cctype>
#include <algorithm>

struct Operation {
    int time;
    int operation; // 0 is read, 1 is write
    std::string op_target; // for example, if operation = 1 and op_target = "A", it means write(A)
    int transaction;
};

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


}