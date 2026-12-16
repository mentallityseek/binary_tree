#pragma once

#include <iostream>
#include <vector>
#include <string>
#include <queue>

/*
    ┬ BinaryTree -> Main class who init all tree func's and var's
    └ Node -> collect current node(root) var -> value and pointers to left next root, and right next root, and constructor who init -> (val, left, right)
*/

namespace container
{
    template <typename T>
    class BinaryTree
    {
    private:
        struct Node
        {
            T val;
            Node *right;
            Node *left;
            Node(const T &val = T(), Node *left = nullptr, Node *right = nullptr);
        };

        Node *h_node = nullptr;
        size_t treeSize = 0;

    public:
        // Размер дерева | Size of tree
        size_t size() { return treeSize; }

        // Методы поиска, вставки, удаления, распечатки и возврата всех элементов контейнера | insert, del,print, find func's
        void inline insert_elem(const T &val);
        T inline &find_elem(const T &val);
        void printTree();
        int remove_elem(const T &val);

        // Метод очистки дерева | tree clear func
        void clearTree();

        // Конструктор / Деструктор | constructor / destructor
        BinaryTree() { h_node = nullptr; }
        ~BinaryTree() { clearTree(); }

        // Первый элемент дерева | First elem of tree
        Node *first_elem() { (this->h_node) ? h_node : nullptr; }

        // Убрана реализация оператора присваивания
        BinaryTree &operator=(BinaryTree &tree) = delete;
    };
}

#include "BinaryTree.tpp"