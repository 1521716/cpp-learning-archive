/**
 * C++ 智能指针深度实践 — unique_ptr / shared_ptr / weak_ptr
 *
 * 编译：g++ -std=c++17 -o smart_ptr_demo 智能指针深度实践.cpp && ./smart_ptr_demo
 *
 * 学习目标：
 *   1. unique_ptr — 独占所有权、不可拷贝、可移动
 *   2. shared_ptr — 共享所有权、引用计数、控制块
 *   3. weak_ptr   — 打破循环引用、不增加引用计数
 *   4. make_unique / make_shared — 推荐的创建方式
 *   5. 自定义删除器 — 管理非内存资源（FILE*, socket, etc.）
 *
 * 整理于 2026-07-11
 */

#include <iostream>
#include <memory>    // unique_ptr, shared_ptr, weak_ptr, make_unique, make_shared
#include <string>
#include <vector>
#include <cassert>
#include <functional>

// ============================================================
// Part 1: unique_ptr — 独占所有权
// ============================================================

class Resource {
public:
    std::string name;
    explicit Resource(std::string n) : name(std::move(n)) {
        std::cout << "  [构造] " << name << "\n";
    }
    ~Resource() {
        std::cout << "  [析构] " << name << "\n";
    }
    void greet() const {
        std::cout << "  Hello from " << name << "\n";
    }
};

void demo_unique_ptr() {
    std::cout << "\n========== Part 1: unique_ptr ==========\n";

    // 1.1 推荐创建方式：make_unique (C++14)
    auto p1 = std::make_unique<Resource>("Res-A");

    // 1.2 不可拷贝，但可移动
    // auto p2 = p1;                    // ❌ 编译错误！unique_ptr 不可拷贝
    auto p2 = std::move(p1);            // ✅ 移动语义，所有权转移
    assert(p1 == nullptr);              // p1 被置空

    // 1.3 使用 -> 和 * 操作
    p2->greet();
    (*p2).greet();

    // 1.4 获取原始指针（不转移所有权）
    Resource* raw = p2.get();
    raw->greet();

    // 1.5 显式释放
    p2.reset();  // 立即析构 Res-A
    std::cout << "  p2.reset() 后: " << (p2 ? "非空" : "空指针") << "\n";

    // 1.6 reset 接管新对象
    p2.reset(new Resource("Res-B"));

    // 1.7 release 放弃所有权（不析构！）
    Resource* leaked = p2.release();     // p2 变空，Res-B 没被析构
    std::cout << "  release 后手动 delete\n";
    delete leaked;                       // 必须手动释放

    // 1.8 自定义删除器 — 管理 FILE*
    auto file_deleter = [](std::FILE* f) {
        if (f) {
            std::cout << "  [自定义删除器] 关闭文件\n";
            std::fclose(f);
        }
    };
    // unique_ptr 的删除器是模板参数，不占额外空间（零开销抽象）
    std::unique_ptr<std::FILE, decltype(file_deleter)> file_ptr(
        std::fopen("__dummy_test_file__.tmp", "w"), file_deleter
    );
    if (file_ptr) {
        std::fputs("Hello, RAII!\n", file_ptr.get());
    }
}  // file_ptr 离开作用域，自动调用 fclose


// ============================================================
// Part 2: shared_ptr — 共享所有权
// ============================================================

// 辅助：打印引用计数
template<typename T>
void print_ref_count(const std::string& label, const std::shared_ptr<T>& sp) {
    std::cout << "  " << label << ": use_count = " << sp.use_count() << "\n";
}

void demo_shared_ptr() {
    std::cout << "\n========== Part 2: shared_ptr ==========\n";

    // 2.1 推荐创建方式：make_shared（一次分配，控制块+对象在一起）
    auto sp1 = std::make_shared<Resource>("Shared-A");
    print_ref_count("sp1", sp1);  // 1

    {
        auto sp2 = sp1;             // 拷贝 → 引用计数 +1
        print_ref_count("sp1", sp1);  // 2
        print_ref_count("sp2", sp2);  // 2

        auto sp3 = sp2;             // 再拷贝 → +1
        print_ref_count("sp1", sp1);  // 3
    }  // sp2, sp3 析构 → 计数回到 1

    print_ref_count("sp1", sp1);  // 1
    std::cout << "  sp1 是唯一持有者: " << (sp1.unique() ? "是" : "否") << "\n";

    // 2.2 不要从原始指针创建多个 shared_ptr！
    // ❌ 危险示例（不要这么做）：
    // Resource* raw = new Resource("Bad");
    // std::shared_ptr<Resource> a(raw);
    // std::shared_ptr<Resource> b(raw);  // a 和 b 各自独立计数 → double free!

    // 2.3 shared_ptr 的删除器不占对象空间（类型擦除）
    auto sp4 = std::shared_ptr<Resource>(
        new Resource("Custom-Deleter"),
        [](Resource* r) {
            std::cout << "  [shared 自定义删除器] 清理 " << r->name << "\n";
            delete r;
        }
    );

    // 2.4 aliasing constructor — 共享所有权但指向子对象
    struct Container { Resource res{"Sub"}; int data = 42; };
    auto cont = std::make_shared<Container>();
    std::shared_ptr<Resource> alias(cont, &cont->res);  // 共享 Container 的所有权
    std::cout << "  alias use_count: " << alias.use_count() << "\n";  // 1
    alias->greet();  // 访问子对象
}  // 全部 shared_ptr 析构，最后一个释放资源


// ============================================================
// Part 3: weak_ptr — 打破循环引用
// ============================================================

struct Node;

struct Node {
    std::string name;
    std::shared_ptr<Node> next;     // 强引用
    std::weak_ptr<Node>   prev;     // 弱引用 ← 关键！用 weak_ptr 打破循环

    explicit Node(std::string n) : name(std::move(n)) {
        std::cout << "  [Node 构造] " << name << "\n";
    }
    ~Node() {
        std::cout << "  [Node 析构] " << name << "\n";
    }

    void connect(std::shared_ptr<Node> other) {
        next = other;
        other->prev = shared_from_this();  // 需要 enable_shared_from_this
    }
};

// 让 Node 支持 shared_from_this
struct NodeWithSFT : public std::enable_shared_from_this<NodeWithSFT> {
    std::string name;
    std::shared_ptr<NodeWithSFT> next;
    std::weak_ptr<NodeWithSFT>   prev;

    explicit NodeWithSFT(std::string n) : name(std::move(n)) {
        std::cout << "  [Node SFT 构造] " << name << "\n";
    }
    ~NodeWithSFT() {
        std::cout << "  [Node SFT 析构] " << name << "\n";
    }

    void connect(std::shared_ptr<NodeWithSFT> other) {
        next = other;
        other->prev = shared_from_this();
    }
};

void demo_weak_ptr() {
    std::cout << "\n========== Part 3: weak_ptr ==========\n";

    // 3.1 weak_ptr 基本用法：不增加引用计数
    auto sp = std::make_shared<Resource>("Weak-Target");
    std::weak_ptr<Resource> wp = sp;                // 不增加 use_count
    print_ref_count("sp (weak_ptr 不增加计数)", sp);  // 仍是 1

    // 3.2 lock() — 尝试升级为 shared_ptr
    if (auto locked = wp.lock()) {                   // 对象还在
        locked->greet();
        std::cout << "  lock 成功, use_count: " << locked.use_count() << "\n";  // 2
    }

    // 3.3 expired() — 检查对象是否已析构
    sp.reset();  // 释放对象
    std::cout << "  sp.reset() 后, wp.expired() = " << (wp.expired() ? "true" : "false") << "\n";

    if (auto locked = wp.lock()) {
        // 不会进入这里
    } else {
        std::cout << "  lock 失败 — 对象已析构\n";
    }

    // 3.4 关键场景：打破循环引用
    std::cout << "\n  --- 循环引用演示 ---\n";
    {
        auto n1 = std::make_shared<NodeWithSFT>("Node-1");
        auto n2 = std::make_shared<NodeWithSFT>("Node-2");
        n1->connect(n2);
        // n1 -> n2 (shared_ptr, 强引用)
        // n2 -> n1 (weak_ptr,   弱引用)  ← 没有形成循环！
        std::cout << "  n1 use_count: " << n1.use_count() << "\n";  // 2（n1 自身 + n2.prev.lock() 计数不增加）
        std::cout << "  n2 use_count: " << n2.use_count() << "\n";  // 2（n2 自身 + n1.next）
    }
    std::cout << "  离开作用域 → Node-1 和 Node-2 都正常析构 ✅\n";
    // 如果 prev 也用 shared_ptr，n1 和 n2 互相持有 → use_count 永远不会归零 → 内存泄漏！
}


// ============================================================
// Part 4: 常见陷阱与最佳实践
// ============================================================

void demo_pitfalls() {
    std::cout << "\n========== Part 4: 陷阱与最佳实践 ==========\n";

    // 4.1 ✅ 使用 make_unique / make_shared，不要用 new
    auto good1 = std::make_unique<Resource>("Good-UP");
    auto good2 = std::make_shared<Resource>("Good-SP");

    // 4.2 ✅ 函数参数传递：不转移所有权 → 传裸指针或引用
    auto use_resource = [](const Resource& r) {
        r.greet();  // 只读不持有
    };
    use_resource(*good1);

    // 4.3 ✅ 转移所有权：unique_ptr 按值传参
    auto take_ownership = [](std::unique_ptr<Resource> p) {
        std::cout << "  接管了: " << p->name << "\n";
    };  // p 在此析构
    take_ownership(std::move(good1));  // good1 变为 nullptr

    // 4.4 ✅ shared_ptr 按值传参（增加引用计数，延长生命周期）
    auto share_with = [](std::shared_ptr<Resource> p) {
        std::cout << "  use_count inside: " << p.use_count() << "\n";
    };
    share_with(good2);

    // 4.5 ❌ 不要用 get() 创建的 shared_ptr
    // Resource* raw = good2.get();
    // std::shared_ptr<Resource> bad(raw);  // 双重所有权，崩！

    // 4.6 ✅ 容器中的智能指针
    std::vector<std::unique_ptr<Resource>> vec;
    vec.push_back(std::make_unique<Resource>("Vec-A"));
    vec.push_back(std::make_unique<Resource>("Vec-B"));
    for (const auto& p : vec) {
        p->greet();
    }
    // 离开作用域，vector 析构 → 所有 Resource 自动释放
}


// ============================================================
// Part 5: 性能小结
// ============================================================

void demo_performance_notes() {
    std::cout << "\n========== Part 5: 性能对比 ==========\n";

    std::cout << R"(
    ┌─────────────────┬──────────┬──────────┬──────────────────────┐
    │ 特性            │ unique   │ shared   │ 备注                 │
    ├─────────────────┼──────────┼──────────┼──────────────────────┤
    │ sizeof(ptr)     │ 1 个指针 │ 2 个指针 │ unique 可=裸指针大小  │
    │ 拷贝开销        │ 不可拷贝 │ 原子+1   │ shared 有原子操作开销 │
    │ 控制块分配      │ 无       │ 有       │ make_shared 合并分配  │
    │ 支持数组 T[]    │ ✅       │ ❌(C++17前)│ shared_ptr<T[]> C++17+ │
    │ 自定义删除器    │ 模板参数 │ 类型擦除 │ unique 零额外开销     │
    │ 循环引用        │ N/A      │ 需 weak  │ weak_ptr 是必须的     │
    └─────────────────┴──────────┴──────────┴──────────────────────┘

    推荐法则：
    - 默认用 unique_ptr — 90% 的场景，零开销
    - 需要共享用 shared_ptr — 注意循环引用
    - 打破循环用 weak_ptr — 观察者模式、缓存、双向链表
    - 永远不要写 new/delete — 交给 make_unique/make_shared
    )" << "\n";
}


// ============================================================
// main
// ============================================================

int main() {
    std::cout << "╔══════════════════════════════════════╗\n";
    std::cout << "║  C++ 智能指针深度实践               ║\n";
    std::cout << "║  unique_ptr / shared_ptr / weak_ptr ║\n";
    std::cout << "╚══════════════════════════════════════╝\n";

    demo_unique_ptr();
    demo_shared_ptr();
    demo_weak_ptr();
    demo_pitfalls();
    demo_performance_notes();

    std::cout << "\n全部演示完成，所有资源已自动释放 ✅\n";
    return 0;
}
