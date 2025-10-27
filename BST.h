#ifndef BST_H
#define BST_H

#include <iostream>
#include <string>

template<typename T>
class BSTNode {
public:
    std::string key;
    T data;
    BSTNode* left;
    BSTNode* right;
    
    BSTNode(std::string k, T d) : key(k), data(d), left(nullptr), right(nullptr) {}
};

template<typename T>
class BST {
private:
    BSTNode<T>* root;
    
    BSTNode<T>* insert(BSTNode<T>* node, std::string key, T data) {
        if (node == nullptr) {
            return new BSTNode<T>(key, data);
        }
        
        if (key < node->key) {
            node->left = insert(node->left, key, data);
        } else if (key > node->key) {
            node->right = insert(node->right, key, data);
        }
        
        return node;
    }
    
    BSTNode<T>* search(BSTNode<T>* node, std::string key) {
        if (node == nullptr || node->key == key) {
            return node;
        }
        
        if (key < node->key) {
            return search(node->left, key);
        }
        return search(node->right, key);
    }
    
    void inOrder(BSTNode<T>* node) {
        if (node != nullptr) {
            inOrder(node->left);
            std::cout << "Key: " << node->key << std::endl;
            inOrder(node->right);
        }
    }
    
    BSTNode<T>* findMin(BSTNode<T>* node) {
        while (node->left != nullptr) {
            node = node->left;
        }
        return node;
    }
    
    BSTNode<T>* remove(BSTNode<T>* node, std::string key) {
        if (node == nullptr) return nullptr;
        
        if (key < node->key) {
            node->left = remove(node->left, key);
        } else if (key > node->key) {
            node->right = remove(node->right, key);
        } else {
            if (node->left == nullptr) {
                BSTNode<T>* temp = node->right;
                delete node;
                return temp;
            } else if (node->right == nullptr) {
                BSTNode<T>* temp = node->left;
                delete node;
                return temp;
            }
            
            BSTNode<T>* temp = findMin(node->right);
            node->key = temp->key;
            node->data = temp->data;
            node->right = remove(node->right, temp->key);
        }
        return node;
    }

public:
    BST() : root(nullptr) {}
    
    void insert(std::string key, T data) {
        root = insert(root, key, data);
    }
    
    T* search(std::string key) {
        BSTNode<T>* result = search(root, key);
        if (result != nullptr) {
            return &(result->data);
        }
        return nullptr; // Return nullptr if not found
    }
    
    void remove(std::string key) {
        root = remove(root, key);
    }
    
    void displayInOrder() {
        inOrder(root);
        std::cout << std::endl;
    }
    
    bool exists(std::string key) {
        return search(root, key) != nullptr;
    }
};

#endif