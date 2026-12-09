#include <iostream>
#include <vector>

int main() {
    int value;
    std::vector<int> users;
    std::cout << "Name: ";
    std::cin >> value;
    users.push_back(value);
    return 0;
}
