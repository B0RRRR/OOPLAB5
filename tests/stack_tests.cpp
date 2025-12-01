#include <gtest/gtest.h>

#include <string>

#include "Stack.hpp"
#include "memory_resource.hpp"

struct Person {
    std::string name;
    int age;
};

TEST(StackTest, PushPopInt) {
    lab::MyMemoryResource memory;
    lab::Stack<int> stack(&memory);

    stack.Push(1);
    stack.Push(2);
    stack.Push(3);

    EXPECT_EQ(stack.Size(), 3);
    EXPECT_EQ(stack.Top(), 3);

    stack.Pop();
    EXPECT_EQ(stack.Top(), 2);
    EXPECT_EQ(stack.Size(), 2);

    stack.Pop();
    stack.Pop();
    EXPECT_TRUE(stack.Empty());
}

TEST(StackTest, PushPopStruct) {
    lab::MyMemoryResource memory;
    lab::Stack<Person> stack(&memory);

    stack.Emplace(Person{"Alice", 30});
    stack.Emplace(Person{"Bob", 45});

    EXPECT_EQ(stack.Size(), 2);
    EXPECT_EQ(stack.Top().name, "Bob");
    EXPECT_EQ(stack.Top().age, 45);

    stack.Pop();
    EXPECT_EQ(stack.Top().name, "Alice");
}

TEST(StackTest, IteratorTraversal) {
    lab::MyMemoryResource memory;
    lab::Stack<int> stack(&memory);

    stack.Push(10);
    stack.Push(20);
    stack.Push(30);

    int sum = 0;
    for (const auto& value : stack) {
        sum += value;
    }
    EXPECT_EQ(sum, 60);
}

TEST(StackTest, ClearStack) {
    lab::MyMemoryResource memory;
    lab::Stack<int> stack(&memory);

    stack.Push(1);
    stack.Push(2);

    EXPECT_FALSE(stack.Empty());
    stack.Clear();
    EXPECT_TRUE(stack.Empty());
}

TEST(StackTest, MoveConstructor) {
    lab::MyMemoryResource memory;
    lab::Stack<int> stack1(&memory);
    stack1.Push(100);
    stack1.Push(200);

    lab::Stack<int> stack2(std::move(stack1));
    EXPECT_EQ(stack2.Size(), 2);
    EXPECT_TRUE(stack1.Empty());
}

TEST(StackTest, MoveAssignment) {
    lab::MyMemoryResource memory;
    lab::Stack<int> stack1(&memory);
    stack1.Push(5);
    stack1.Push(10);

    lab::Stack<int> stack2(std::move(stack1));
    EXPECT_EQ(stack2.Size(), 2);
    EXPECT_TRUE(stack1.Empty());
}
