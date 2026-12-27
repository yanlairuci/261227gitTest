#include "lessons.h"
#include <fstream>
#include <iostream>
#include <sstream>
#include <type_traits>

// 这些断言在编译时检查“左边是不是右边的基类”。试着把 ostream 换成 istream。
// ios 是 basic_ios<char> 的别名，下面只讨论使用 char 的窄字符流。
static_assert(std::is_base_of_v<std::ios_base, std::ios>);
static_assert(std::is_base_of_v<std::ios, std::istream>);
static_assert(std::is_base_of_v<std::ios, std::ostream>);
static_assert(std::is_base_of_v<std::istream, std::iostream>);
static_assert(std::is_base_of_v<std::ostream, std::iostream>);
static_assert(std::is_base_of_v<std::istream, std::ifstream>);
static_assert(std::is_base_of_v<std::ostream, std::ofstream>);
static_assert(std::is_base_of_v<std::iostream, std::fstream>);

// 只依赖“能读”和“能写”这两种能力。流不能复制，所以传引用。
// >> 从流中提取数据，<< 往流里插入数据。两个运算符都返回流的引用，可以连用。
static void add(std::istream& input, std::ostream& output) {
    int a = 0, b = 0;
    if (input >> a >> b)
        output << a << " + " << b << " = " << a + b << '\n';
    else
        output << "需要两个整数。\n";
}

void lesson::hierarchy() {
    std::cout << "ios_base 管理格式，ios 提供流状态和缓冲区接口。\n"
                 "输入：istream  -> ifstream / istringstream\n"
                 "输出：ostream  -> ofstream / ostringstream\n"
                 "双向：iostream -> fstream  / stringstream\n"
                 "iostream 同时继承 istream 和 ostream。\n";

    std::istringstream first("12 30");
    add(first, std::cout);       // 直接显示在屏幕上

    std::istringstream second("3 5");
    std::ostringstream result;
    add(second, result);         // 同一函数，换成写入内存
    std::cout << "从内存取回的文本：" << result.str();
    // 练习：把 second 的内容改为 "3 five"，观察 if 分支如何变化。
}
