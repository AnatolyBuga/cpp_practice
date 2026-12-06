#include "interviews/tree_traversion2.hpp"

#include <memory>
#include <print>
#include <queue>
#include <vector>
#include <stack>

namespace { // below names stay private to this file

    //         1
    //       /   \
    //      2     3
    //     / \     \
    //    4   5     6

struct Node {
    int val;
    std::unique_ptr<Node> left;
    std::unique_ptr<Node> right;

    // Brace-buildable:  Node root{1, {2, {4}, {5}}, {3, nullptr, {6}}};
    // NOT explicit any more: a bare {4} is copy-list-initialisation, which
    // refuses explicit constructors. (explicit made Node n = 7 an error, but
    // it also blocks the nested-brace syntax.)
    Node(int v) : val{v} {}
    Node(int v, Node l)                 : val{v}, left {hoist(std::move(l))} {}
    Node(int v, Node l, Node r)         : val{v}, left {hoist(std::move(l))},
                                                  right{hoist(std::move(r))} {}
    // nullptr marks "no left child", so a right-only node can be written too
    Node(int v, std::nullptr_t, Node r) : val{v}, right{hoist(std::move(r))} {}

    // A child arrives BY VALUE, on the stack. hoist moves it into the heap so
    // a unique_ptr can own it.
    static std::unique_ptr<Node> hoist(Node&& n) {
        return std::make_unique<Node>(std::move(n));
    }

    // static means belongs to class
    // and not to an instance
    // static func member doesn't get `this`
    // and that's what we want since this is not yet available
    static std::unique_ptr<Node> new_unique_prt_node(int v,
                                   std::unique_ptr<Node> l = nullptr,
                                   std::unique_ptr<Node> r = nullptr) {
        auto n = std::make_unique<Node>(v);
        // n->left = l; not allowed since 
        // copy constructor is deleted for unique_ptr
        // because ???
        n->left  = std::move(l);
        n->right = std::move(r);
        return n;
    }

    // this example
    void show() { std::println("{}", val); }   // what you write
    //void show() { std::println("{}", this->val); }   // what it means

    
    std::vector<int> depth_first() {
        std::vector<int> out;

        std::stack<const Node*> todo; // LIFO
        todo.push(this);

        // todo:
        // 1 
        // 3 2
        // 3 5 4
        // 3 5
        // 3
        // 6

        while (!todo.empty()) {
            const Node* n = todo.top();
            todo.pop(); // remove top element
            out.push_back(n->val);
            if (n->right) todo.push(n->right.get());
            if (n->left)  todo.push(n->left.get());
        }
        return out;


    }


    std::vector<int> breadth_first() {

        std::vector<int> out;

        std::queue<const Node*> todo; // FIFO
        todo.push(this);

        // todo: 
        // 1
        // 2 3
        // 3 4 5
        // 4 5 6
        // 5 6
        // 6

        while (!todo.empty()) {
            const Node* n = todo.front();
            todo.pop(); // remove first element
            out.push_back(n->val);
            if (n->left)  todo.push(n->left.get());
            if (n->right) todo.push(n->right.get());
        }
        return out;
    }
};

void copy_constructor_example(std::unique_ptr<Node> p) {
    std::println("  copy_constructor_example() now owns {}", p->val);
}   // p dies here -> the node is deleted

void copy_constructor_example2(std::unique_ptr<Node>& p) {
    std::println("  copy_constructor_example() now owns {}", p->val);
     auto mine = std::move(p);
}   // p dies here -> the node is deleted

} // namespace

void tree_traversion2_playground() {
    std::println("tree_traversion2_playground");

    // 1. A TEMPORARY. It has no name, so it is an rvalue: moved straight in.
    copy_constructor_example(Node::new_unique_prt_node(1));

    // 2. A NAMED variable is an lvalue. copy_constructor_example(owned) would need a COPY, and
    //    unique_ptr deletes its copy constructor, so it will not compile.
    auto owned = Node::new_unique_prt_node(2);
    // this calls copy constructor
    // not allowed on unique_ptr
    // copy_constructor_example(owned);                     // error: use of deleted function
                                                        //   unique_ptr(const unique_ptr&)
    copy_constructor_example(std::move(owned));             // ok: ownership handed over
    std::println("  owned is now {}", owned == nullptr ? "nullptr" : "still owning");

    // --- running breadth_first -------------------------------------------
    /*         1
              /   \
             2     3
            / \     \
           4   5     6   */
    Node root{1, {2, {4}, {5}},
                 {3, nullptr, {6}}};

                 std::println("breadth first:");
    for (int v : root.breadth_first()) std::print("{} ", v);
    std::println("\n### ### ###");
    std::println("depth first:");
    for (int v : root.depth_first()) std::print("{} ", v);
}
