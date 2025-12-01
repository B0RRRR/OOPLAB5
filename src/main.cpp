#include <iostream>
#include <string>

#include "Stack.hpp"
#include "memory_resource.hpp"

struct Person {
    std::string name;
    int age;
};

namespace lab {

void HandleIntStack(Stack<int>& stack) {
    const std::string prompt = "int для push (или -1): ";
    int value{};
    std::cout << prompt;
    while (std::cin >> value && value != -1) {
        stack.Push(value);
        std::cout << prompt;
    }

    std::cout << "Содержимое стека int";
    for (const auto& v : stack) {
        std::cout << v << " ";
    }
    std::cout << "\n";
}

void HandlePersonStack(Stack<Person>& stack) {
    const std::string prompt = "имя и возраст для push или 'exit 0'\n";
    std::string name;
    int age{};
    std::cout << prompt;
    while (std::cin >> name >> age && !(name == "exit" && age == 0)) {
        stack.Emplace(name, age);
    }

    std::cout << "Person:\n";
    for (const auto& p : stack) {
        std::cout << p.name << " (" << p.age << ")\n";
    }
}

void RunInteractiveStack() {
    MyMemoryResource memoryResource;
    Stack<int> intStack(&memoryResource);
    Stack<Person> personStack(&memoryResource);

    int choice{};
    do {
        std::cout << "\nВыберите тип данных:\n"
                  << "1. int\n"
                  << "2. Person\n"
                  << "0. Выход\n> ";
        std::cin >> choice;

        switch (choice) {
            case 1:
                HandleIntStack(intStack);
                break;
            case 2:
                HandlePersonStack(personStack);
                break;
            case 0:
                break;
            default:
                std::cout << "Неверный выбор\n";
                break;
        }
    } while (choice != 0);
}

}  // namespace lab

int main() {
    lab::RunInteractiveStack();
    return 0;
}
