#include <iostream>
#include <memory>
#include <queue>
#include <stack>
#include <vector>
#include "interviews/tree_traversion.hpp"

namespace {   // internal linkage: these names stay private to this file

// ---------------------------------------------------------------------------
// The node
// ---------------------------------------------------------------------------
// unique_ptr owns the children, so the whole tree is freed automatically when
// the root goes out of scope. No delete anywhere, no leaks.
struct Node {
    int value;
    std::unique_ptr<Node> left;
    std::unique_ptr<Node> right;

    explicit Node(int v) : value{v} {}
};

// Helper so the tree below reads cleanly.
std::unique_ptr<Node> make(int v,
                           std::unique_ptr<Node> l = nullptr,
                           std::unique_ptr<Node> r = nullptr) {
    auto n = std::make_unique<Node>(v);
    n->left  = std::move(l);
    n->right = std::move(r);
    return n;
}

// ---------------------------------------------------------------------------
// DEPTH FIRST - go as deep as possible before backtracking
// ---------------------------------------------------------------------------

// Recursive. The call stack IS the stack: each recursive call remembers where
// to come back to. Order of the three lines below decides pre/in/post-order.
void dfs_preorder(const Node* n, std::vector<int>& mut_out) {
    if (n == nullptr) return;          // base case: nothing to do
    mut_out.push_back(n->value);           // visit self  FIRST -> preorder
    dfs_preorder(n->left.get(), mut_out);
    dfs_preorder(n->right.get(), mut_out);
}

void dfs_inorder(const Node* n, std::vector<int>& out) {
    if (n == nullptr) return;
    dfs_inorder(n->left.get(), out);
    out.push_back(n->value);           // visit self BETWEEN -> inorder
    dfs_inorder(n->right.get(), out);
}

void dfs_postorder(const Node* n, std::vector<int>& out) {
    if (n == nullptr) return;
    dfs_postorder(n->left.get(), out);
    dfs_postorder(n->right.get(), out);
    out.push_back(n->value);           // visit self LAST -> postorder
}

// Iterative preorder, to make the hidden stack explicit.
// Same result as dfs_preorder, but the stack is ours instead of the CPU's.
std::vector<int> dfs_iterative(const Node* root) {
    std::vector<int> out;
    if (root == nullptr) return out;

    std::stack<const Node*> todo;      // LIFO: last in, first out
    todo.push(root);

    //   A STACK grows and shrinks at ONE end. top() reads that end, and it is
    //   the same end push() writes to, so the LAST thing in is the FIRST out.
    //
    //          push ->  +---+  <- top(), pop()
    //                   | 4 |     both act HERE
    //                   +---+
    //                   | 5 |
    //                   +---+
    //                   | 3 |
    //                   +---+   bottom, unreachable
    //
    //   Trace on the tree above (bottom..TOP), pushing RIGHT then LEFT:
    //
    //       [1]        pop 1  ->  [3, 2]      push 3 then 2, so 2 is on top
    //       [3, 2]     pop 2  ->  [3, 5, 4]
    //       [3, 5, 4]  pop 4  ->  [3, 5]      4 is a leaf
    //       [3, 5]     pop 5  ->  [3]
    //       [3]        pop 3  ->  [6]
    //       [6]        pop 6  ->  []          visited: 1 2 4 5 3 6
    //
    //   Note 3 sits at the bottom the whole time, untouched until the entire
    //   left branch is exhausted. THAT is what "depth first" means.

    while (!todo.empty()) {
        const Node* n = todo.top();    // take from the TOP
        todo.pop(); // remove top
        out.push_back(n->value);

        // Push right first so that left is popped first: a stack reverses
        // the order things come out in.
        if (n->right) todo.push(n->right.get());
        if (n->left)  todo.push(n->left.get());
    }
    return out;
}

// ---------------------------------------------------------------------------
// BREADTH FIRST - finish a whole level before descending
// ---------------------------------------------------------------------------
// Identical shape to dfs_iterative. The ONLY difference is queue vs stack:
// FIFO instead of LIFO. That one swap changes depth-first into breadth-first.
std::vector<int> bfs(const Node* root) {
    std::vector<int> out;
    if (root == nullptr) return out;

    std::queue<const Node*> todo;      // FIFO: first in, first out
    todo.push(root);

    //   A QUEUE has TWO ends. push() adds at the back, front()/pop() take from
    //   the front, so the FIRST thing in is the FIRST out.
    //
    //     front(), pop()  ->  +---+---+---+  <- push() adds here
    //                         | 4 | 5 | 6 |
    //                         +---+---+---+
    //                          front     back
    //
    //   Trace on the tree above (FRONT..back), pushing LEFT then RIGHT:
    //
    //       [1]        pop 1  ->  [2, 3]        level 1 now queued
    //       [2, 3]     pop 2  ->  [3, 4, 5]
    //       [3, 4, 5]  pop 3  ->  [4, 5, 6]     level 1 done, level 2 queued
    //       [4, 5, 6]  pop 4  ->  [5, 6]
    //       [5, 6]     pop 5  ->  [6]
    //       [6]        pop 6  ->  []            visited: 1 2 3 4 5 6
    //
    //   The queue only ever holds nodes from at most TWO adjacent levels, and
    //   a level is fully drained before the next begins. THAT is "breadth
    //   first" -- and it is why todo.size() at the top of a round is exactly
    //   one level's worth of nodes (see bfs_by_level below).

    while (!todo.empty()) {
        const Node* n = todo.front();  // take from the FRONT
        todo.pop();
        out.push_back(n->value);

        if (n->left)  todo.push(n->left.get());
        if (n->right) todo.push(n->right.get());
    }
    return out;
}

// BFS that also reports which level each node is on. The trick is to record
// the queue size before the loop: that is exactly one level's worth of nodes.
std::vector<std::vector<int>> bfs_by_level(const Node* root) {
    std::vector<std::vector<int>> levels;
    if (root == nullptr) return levels;

    std::queue<const Node*> todo;
    todo.push(root);

    while (!todo.empty()) {
        const std::size_t count = todo.size();   // nodes on THIS level
        std::vector<int> level;
        for (std::size_t i = 0; i < count; ++i) {
            const Node* n = todo.front();
            todo.pop();
            level.push_back(n->value);
            if (n->left)  todo.push(n->left.get());
            if (n->right) todo.push(n->right.get());
        }
        levels.push_back(std::move(level));
    }
    return levels;
}

void print(const char* label, const std::vector<int>& v) {
    std::cout << "  " << label;
    for (int x : v) std::cout << " " << x;
    std::cout << "\n";
}

} // anonymous namespace

// ---------------------------------------------------------------------------

void tree_traversion_playground() {
    //         1
    //       /   \
    //      2     3
    //     / \     \
    //    4   5     6
    auto root = make(1,
                     make(2, make(4), make(5)),
                     make(3, nullptr, make(6)));

    std::cout << "Tree traversal\n";

    std::vector<int> pre, in, post;
    dfs_preorder (root.get(), pre);
    dfs_inorder  (root.get(), in);
    dfs_postorder(root.get(), post);

    std::cout << " DEPTH FIRST (recursive):\n";
    print("preorder  (self,L,R):", pre);
    print("inorder   (L,self,R):", in);
    print("postorder (L,R,self):", post);

    std::cout << " DEPTH FIRST (explicit std::stack, LIFO):\n";
    print("preorder            :", dfs_iterative(root.get()));

    std::cout << " BREADTH FIRST (std::queue, FIFO):\n";
    print("level order         :", bfs(root.get()));

    std::cout << " BREADTH FIRST grouped by level:\n";
    int depth = 0;
    for (const auto& level : bfs_by_level(root.get())) {
        std::cout << "  level " << depth++ << ":";
        for (int x : level) std::cout << " " << x;
        std::cout << "\n";
    }
    // root is a unique_ptr: the entire tree is destroyed here, automatically.
}
