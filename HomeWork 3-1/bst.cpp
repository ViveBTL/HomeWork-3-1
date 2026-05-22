#include "bst.h"

namespace bst_lab {

    

    BSTree::BSTree() : root(nullptr) {}

    BSTree::BSTree(const BSTree& other) : root(nullptr) {
        if (other.root) {
            root = copy_subtree(other.root);
        }
    }

    BSTree::BSTree(BSTree&& other) noexcept : root(other.root) {
        other.root = nullptr;
    }

    BSTree::~BSTree() {
        destroy_subtree(root);
    }

    void BSTree::insert(int value) {
        root = insert_node(root, value);
    }

    void BSTree::remove(int value) {
        root = remove_node(root, value);
    }

    void BSTree::clear() {
        destroy_subtree(root);
        root = nullptr;
    }

    bool BSTree::search(int value) const {
        return contains(root, value);
    }

    void BSTree::print_preorder(std::ostream& os) const {
        traverse_pre(root, os);
        os << std::endl;
    }

    void BSTree::print_inorder(std::ostream& os) const {
        traverse_in(root, os);
        os << std::endl;
    }

    void BSTree::print_postorder(std::ostream& os) const {
        traverse_post(root, os);
        os << std::endl;
    }

    void BSTree::save_to_file(const std::string& filename) const {
        std::ofstream fout(filename);
        if (fout.is_open()) {
            serialize_pre(root, fout);
            fout.close();
        }
        else {
            std::cerr << "Cannot open file " << filename << " for writing\n";
        }
    }

    void BSTree::load_from_file(const std::string& filename) {
        std::ifstream fin(filename);
        if (!fin.is_open()) {
            std::cerr << "Cannot open file " << filename << " for reading\n";
            return;
        }
        clear();
        int val;
        while (fin >> val) {
            insert(val);
        }
        fin.close();
    }

    std::ostream& operator<<(std::ostream& os, const BSTree& tree) {
        BSTree::traverse_in(tree.root, os);  
        return os;
    }

    

    BSTree::Node* BSTree::copy_subtree(const Node* src) {
        if (!src) return nullptr;
        Node* newNode = new Node(src->key);
        newNode->left = copy_subtree(src->left);
        newNode->right = copy_subtree(src->right);
        return newNode;
    }

    void BSTree::destroy_subtree(Node* node) {
        if (!node) return;
        destroy_subtree(node->left);
        destroy_subtree(node->right);
        delete node;
    }

    BSTree::Node* BSTree::insert_node(Node* node, int value) {
        if (!node) {
            return new Node(value);
        }
        if (value < node->key) {
            node->left = insert_node(node->left, value);
        }
        else if (value > node->key) {
            node->right = insert_node(node->right, value);
        }
        // duplicates are silently ignored
        return node;
    }

    BSTree::Node* BSTree::find_smallest(Node* node) {
        while (node && node->left) {
            node = node->left;
        }
        return node;
    }

    BSTree::Node* BSTree::remove_node(Node* node, int value) {
        if (!node) return nullptr;

        if (value < node->key) {
            node->left = remove_node(node->left, value);
        }
        else if (value > node->key) {
            node->right = remove_node(node->right, value);
        }
        else {
            // Found node to delete
            if (!node->left || !node->right) {
                Node* child = (node->left) ? node->left : node->right;
                delete node;
                return child;
            }
            
            Node* successor = find_smallest(node->right);
            node->key = successor->key;
            node->right = remove_node(node->right, successor->key);
        }
        return node;
    }

    bool BSTree::contains(const Node* node, int value) {
        if (!node) return false;
        if (value == node->key) return true;
        if (value < node->key) return contains(node->left, value);
        return contains(node->right, value);
    }

    void BSTree::traverse_pre(const Node* node, std::ostream& out) {
        if (!node) return;
        out << node->key << " ";
        traverse_pre(node->left, out);
        traverse_pre(node->right, out);
    }

    void BSTree::traverse_in(const Node* node, std::ostream& out) {
        if (!node) return;
        traverse_in(node->left, out);
        out << node->key << " ";
        traverse_in(node->right, out);
    }

    void BSTree::traverse_post(const Node* node, std::ostream& out) {
        if (!node) return;
        traverse_post(node->left, out);
        traverse_post(node->right, out);
        out << node->key << " ";
    }

    void BSTree::serialize_pre(const Node* node, std::ostream& out) {
        if (!node) return;
        out << node->key << "\n";
        serialize_pre(node->left, out);
        serialize_pre(node->right, out);
    }

} 