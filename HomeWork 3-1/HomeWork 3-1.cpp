#include "bst.h"
#include <iostream>

int main() {
    using namespace bst_lab;

    BSTree tree;
    // Insert some values
    int init_values[] = { 42, 23, 61, 15, 37, 55, 80 };
    for (int v : init_values) {
        tree.insert(v);
    }

    std::cout << "Initial tree (in-order): " << tree << std::endl;

    std::cout << "Pre-order: ";
    tree.print_preorder();

    std::cout << "In-order: ";
    tree.print_inorder();

    std::cout << "Post-order: ";
    tree.print_postorder();

    std::cout << "Search 37: " << (tree.search(37) ? "found" : "not found") << std::endl;
    std::cout << "Search 100: " << (tree.search(100) ? "found" : "not found") << std::endl;

    tree.remove(23);
    std::cout << "After removing 23: " << tree << std::endl;

    tree.remove(42);
    std::cout << "After removing root 42: " << tree << std::endl;

    // Copy constructor test
    BSTree copyTree(tree);
    std::cout << "Copied tree: " << copyTree << std::endl;

    // Move constructor test
    BSTree movedTree(std::move(copyTree));
    std::cout << "Moved tree (from copyTree): " << movedTree << std::endl;
    std::cout << "copyTree after move (should be empty): [" << copyTree << "]" << std::endl;

    // File save/load
    movedTree.save_to_file("test_bst.txt");
    std::cout << "Saved movedTree to test_bst.txt\n";

    BSTree loadedTree;
    loadedTree.load_from_file("test_bst.txt");
    std::cout << "Loaded from file: " << loadedTree << std::endl;

    // Clear test
    loadedTree.clear();
    std::cout << "loadedTree after clear: [" << loadedTree << "]" << std::endl;

    // Duplicate insert attempt (ignored)
    tree.insert(37);
    std::cout << "After attempting duplicate insert 37: " << tree << std::endl;

    return 0;
}
