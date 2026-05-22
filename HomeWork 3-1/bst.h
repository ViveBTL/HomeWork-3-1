#pragma once

#include <iostream>
#include <fstream>
#include <string>

namespace bst_lab {

    class BSTree {
    private:
        struct Node {
            int key;
            Node* left;
            Node* right;
            explicit Node(int val) : key(val), left(nullptr), right(nullptr) {}
        };

        Node* root;

        // Private static helpers
        static Node* copy_subtree(const Node* src);
        static void destroy_subtree(Node* node);
        static Node* insert_node(Node* node, int value);
        static Node* find_smallest(Node* node);
        static Node* remove_node(Node* node, int value);
        static bool contains(const Node* node, int value);

        static void traverse_pre(const Node* node, std::ostream& out);
        static void traverse_in(const Node* node, std::ostream& out);
        static void traverse_post(const Node* node, std::ostream& out);
        static void serialize_pre(const Node* node, std::ostream& out);

    public:
        BSTree();
        BSTree(const BSTree& other);
        BSTree(BSTree&& other) noexcept;
        ~BSTree();

        void insert(int value);
        void remove(int value);
        void clear();                      // Delete all nodes
        bool search(int value) const;

        void print_preorder(std::ostream& os = std::cout) const;
        void print_inorder(std::ostream& os = std::cout) const;
        void print_postorder(std::ostream& os = std::cout) const;

        void save_to_file(const std::string& filename) const;
        void load_from_file(const std::string& filename);

        friend std::ostream& operator<<(std::ostream& os, const BSTree& tree);
    };

} // namespace bst_lab
