#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"
#include "Container.hpp"
#include "Stack.hpp"
#include "Queue.hpp"
#include "Algorithms.hpp"
#include <string>

using namespace containers;

TEST_CASE("Student - adding an existing element while expanding") {
    Container<std::string> c(1);
    c.add("abc");
    c.add(c.get(0));
    CHECK(c.get(1) == "abc");
    CHECK(c.getCapacity() == 2);
}

TEST_CASE("Student - clear then reuse expanded storage") {
    Container<int> c(1);
    c.add(5);
    c.add(6);
    c.clear();
    c.add(7);
    CHECK(c.getCapacity() == 2);
    CHECK(toString(c) == "[7]");
}

TEST_CASE("Student - copy preserves unused capacity") {
    Container<int> c(12);
    c.add(8);
    Container<int> copy(c);
    CHECK(copy.getCapacity() == 12);
    copy.get(0) = 9;
    CHECK(c.get(0) == 8);
}

TEST_CASE("Student - assignment from empty overwrites contents") {
    Container<int> a(8);
    Container<int> b;
    b.add(4);
    b = a;
    CHECK(b.isEmpty());
    CHECK(b.getCapacity() == 8);
}

TEST_CASE("Student - mutable iteration changes actual data") {
    Container<int> c;
    c.add(3);
    c.add(-2);
    for (int& x : c) { x += 10; }
    CHECK(toString(c) == "[13, 8]");
}

TEST_CASE("Student - const iteration after removal") {
    Container<char> c;
    c.add('a');
    c.add('b');
    c.add('c');
    c.removeAt(1);
    const auto& view = c;
    std::string result;
    for (const char& ch : view) { result += ch; }
    CHECK(result == "ac");
}

TEST_CASE("Student - iterators in different owners are different") {
    Container<int> a;
    Container<int> b;
    CHECK(a.begin() != b.begin());
}

TEST_CASE("Student - invalid get exact message") {
    Container<int> c;
    CHECK_THROWS_WITH_AS(c.get(0), "Index out of range", std::out_of_range);
}

TEST_CASE("Student - removal then addition preserves order") {
    Container<std::string> c;
    c.add("red");
    c.add("green");
    c.add("blue");
    c.removeAt(0);
    c.add("yellow");
    CHECK(toString(c) == "[green, blue, yellow]");
}

TEST_CASE("Student - stack grows and drains in reverse") {
    Stack<int> s(1);
    for (int i = 0; i < 17; ++i) { s.push(i); }
    for (int i = 16; i >= 0; --i) { CHECK(s.pop() == i); }
    CHECK(s.isEmpty());
}

TEST_CASE("Student - stack reuse after underflow") {
    Stack<int> s;
    CHECK_THROWS_WITH_AS(s.pop(), "Stack is empty", std::underflow_error);
    s.push(-5);
    CHECK(s.pop() == -5);
}

TEST_CASE("Student - stack assigned from empty") {
    Stack<std::string> a;
    Stack<std::string> b;
    a.push("old");
    a = b;
    CHECK(a.isEmpty());
    CHECK_THROWS_AS(a.top(), std::underflow_error);
}

TEST_CASE("Student - queue interleaved insertion and removal") {
    Queue<int> q(1);
    q.enqueue(1);
    q.enqueue(2);
    CHECK(q.dequeue() == 1);
    q.enqueue(3);
    CHECK(q.dequeue() == 2);
    CHECK(q.dequeue() == 3);
}

TEST_CASE("Student - queue mutable endpoints") {
    Queue<int> q;
    q.enqueue(1);
    q.enqueue(2);
    q.front() = 4;
    q.back() = 7;
    CHECK(q.dequeue() == 4);
    CHECK(q.dequeue() == 7);
}

TEST_CASE("Student - const queue endpoints") {
    Queue<char> q;
    q.enqueue('x');
    q.enqueue('y');
    const auto& view = q;
    CHECK(view.front() == 'x');
    CHECK(view.back() == 'y');
}

TEST_CASE("Student - queue error message and reuse") {
    Queue<int> q;
    CHECK_THROWS_WITH_AS(q.back(), "Queue is empty", std::underflow_error);
    q.enqueue(9);
    CHECK(q.front() == q.back());
}

TEST_CASE("Student - find returns first duplicate") {
    Container<int> c;
    c.add(-1);
    c.add(5);
    c.add(5);
    CHECK(find(c, 5) == 1);
}

TEST_CASE("Student - filter result independent of original") {
    Container<int> c;
    c.add(10);
    c.add(-4);
    auto result = filter(c, [](int x) { return x < 0; });
    result.get(0) = -8;
    CHECK(c.get(1) == -4);
}

TEST_CASE("Student - extrema with only negative values") {
    Container<int> c;
    c.add(-20);
    c.add(-3);
    c.add(-10);
    CHECK(min(c) == -20);
    CHECK(max(c) == -3);
    CHECK(sum(c) == -33);
}

TEST_CASE("Student - two reversals restore exact order") {
    Container<char> c;
    c.add('x');
    c.add('y');
    c.add('x');
    c.add('z');
    const auto old = toString(c);
    reverse(c);
    reverse(c);
    CHECK(toString(c) == old);
}

TEST_CASE("Student - transform with captured value followed by filter") {
    Container<int> c;
    c.add(-2);
    c.add(1);
    c.add(4);
    const int offset = 3;
    transform(c, [offset](int& x) { x += offset; });
    auto result = filter(c, [](int x) { return x > 3; });
    CHECK(toString(result) == "[4, 7]");
}

TEST_CASE("Student - print appends to an existing stream") {
    Queue<int> q;
    q.enqueue(4);
    std::ostringstream out;
    out << "Result: ";
    print(q, out);
    CHECK(out.str() == "Result: Queue(front -> back): [4]");
}

TEST_CASE("Student - custom copyable element type") {
    struct Point { int x = 0; int y = 0; };
    Container<Point> c(1);
    c.add(Point{1, 2});
    c.add(Point{3, 4});
    CHECK(c.get(1).y == 4);
    auto copy = c;
    copy.get(0).x = 8;
    CHECK(c.get(0).x == 1);
}

TEST_CASE("Student - counting and searching an empty string container") {
    const Container<std::string> c;
    const std::string target = "";
    CHECK(count(c, target) == 0);
    CHECK_FALSE(contains(c, target));
}
