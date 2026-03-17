#include <iostream>
#include <cstddef>
#include <utility>

template <typename K, typename V>
class Map {
    public:
        Map() : root_(nullptr), size_(0) {}
        ~Map(){}

        void Insert(const K& key, const V& value){
            if (root_ == nullptr) {
                RBTreeNode* node = new RBTreeNode(key, value);
                root_ = node;
                size_++;
                return;
            }

            // Find the insert position
            RBTreeNode* current = root_;
            RBTreeNode* parent = nullptr;
            while (current != nullptr) {
                parent = current;
                if (key < current->key_) {
                    current = current->left_;
                } else if (key > current->key_) {
                    current = current->right_;
                } else {
                    current->value_ = value;
                    return;
                }
            }
            
            // Insert
            RBTreeNode* new_node = new RBTreeNode(key, value);
            if (key < parent->key_)
                parent->left_ = new_node;
            else 
                parent->right_ = new_node;

            // Adjust
             while (parent && parent->color_ == RED) {
                RBTreeNode* grandfather = parent->parent_;
                RBTreeNode* uncle = nullptr;
                if (parent == grandfather->left_) {
                    uncle = grandfather->right_;
                } else {
                    uncle = grandfather->left_;
                }
                InsertAdjust(current, parent, grandfather, uncle);
            }

            size_++;
        }

        void Erase(const K& key) {
            // Find the node 
            RBTreeNode* node = FindNode(key);

            // Delet and adjust
            DeleteNode(node);
        }

        V& operator[](const K& key) {
            RBTreeNode* node = FindNode(key);
            if (node) {
                return node->value_;
            } else {
                Insert(key, V()); 
                RBTreeNode* new_node = FindNode(key);
                return new_node->value_;
            }
        }

        size_t Size() {return size_;}
        bool Empty() {return size_ == 0;}

    private:
        enum Color {RED, BLACK};
        struct RBTreeNode {
            public:
                K key_;
                V value_;
                Color color_;
                RBTreeNode* left_;
                RBTreeNode* right_;
                RBTreeNode* parent_;

                RBTreeNode(const K& key, const V& value, Color color = RED) 
                    : key_(key), value_(value), color_(color), 
                      left_(nullptr), right_(nullptr), parent_(nullptr){}
        };

        RBTreeNode* root_;
        size_t size_;
        
        // RB tree operations
        void InsertAdjust(RBTreeNode* current, RBTreeNode* parent, RBTreeNode* grandfather, RBTreeNode* uncle) {
            // Uncle node is red
            if (uncle && uncle->color_ == RED) {
                parent->color_ = uncle->color_ = BLACK;
                grandfather->color_ = RED;
                current = grandfather;
                parent = current->parent_;
            } else {
                // Uncle node is black
                if (current == parent->left_) {
                    RotateR(grandfather);
                    parent->color_ = BLACK;
                    grandfather->color_ = RED;
                } else {
                    RotateL(parent);
                    RotateR(grandfather);
                    current->color_ = BLACK;
                    grandfather->color_ = RED;
                }
            }
        }

        void RotateL(RBTreeNode* node) {
            
        }

        void RotateR(RBTreeNode* node) {

        }

        RBTreeNode* FindNode(const K& key) {
            RBTreeNode* current = root_;
            while (current) {
                if (key < current->key_) {
                    current = current->left_;
                } else if (key > current->key_) {
                    current = current->right_;
                } else {
                    return current;
                }
            }
            return nullptr;
        }

        void DeleteNode(RBTreeNode* node) {
            if (node == nullptr) {
                return;
            }

            RBTreeNode* parent = node->parent_;
            if (parent == nullptr) {
                delete node;
                root_ = nullptr;
            }

            RBTreeNode* child = nullptr;

            // BST Delete
            if (node->left_ && node->right_) {
                RBTreeNode* current_next = node->right_; 
                while (current_next->left_) current_next = current_next->left_;

                std::swap(node->key_, current_next->key_);
                std::swap(node->value_, current_next->value_);

                node = current_next;
                current_next = nullptr;
            } else {
                child = (node->left_ == nullptr) ? node->right_ : node->left_;  

                if (node == node->parent_->left_)
                    node->parent_->left_ = child;
                else 
                    node->parent_->right_ = child;

                if (child) {
                    child->parent_ = node->parent_;
                }
            }

            if (node->color_ == BLACK) {
                DeleteAdjust(child, node->parent_);
            }

            delete node;
        }
        
        void DeleteAdjust(RBTreeNode* node, RBTreeNode* parent) {
            RBTreeNode* uncle = nullptr;

            while (node != root_ && (node == nullptr || node->color_ == BLACK)) {
                if (node == parent->left_) {
                    // Delete left child
                    uncle = parent->right_;

                    // Case 1: the uncle is red after delete
                    if (uncle != nullptr && uncle->color_ == RED) {
                        uncle->color_ = BLACK; 
                        parent->color_ = RED;
                        RotateL(parent);
                        
                    }

                    // Case 2: the uncle is black after delete, and two needs is black
                    if ((uncle->left_ == nullptr || uncle->left_->color_ == BLACK) 
                    && (uncle->right_ == nullptr || uncle->right_->color_ == BLACK)) {
                        uncle->color_ = RED; 
                        node = parent;
                        parent = node->parent_;
                    } else {
                        // Case 3 : 
                        if (uncle->right_ == nullptr || uncle->right_->color_ == BLACK) {

                        }     

                        // Case 4 :
                        if (uncle->left_ == nullptr || uncle->left_->color_ == BLACK) {
                            
                    }

                } else {
                    // Delete right child
                    uncle = parent->left_;
                }
            }  
        } 
};

int main() {
    Map<int, int> map;
    map.Insert(1, 2);
    std::cout << map[1] << std::endl;
    return 0;
}
