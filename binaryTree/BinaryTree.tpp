#pragma once
#include "BinaryTree.hpp"

namespace container
{
    template <typename T>
    BinaryTree<T>::Node::Node(const T &val, Node *left, Node *right)
    {

        /*
            Конструктор для узла дерева
            ***************************
            Constructor for new tree node
        */

        this->val = val;
        this->left = left;
        this->right = right;
    }

    template <typename T>
    void inline BinaryTree<T>::insert_elem(const T &val)
    {

        /*
            Метод вставки элемента в дерево
            ************************************************************
            Insert func
        */

        if (!h_node)
        {
            treeSize++;
            h_node = new Node(val);
            return;
        }

        Node *curr = h_node;
        Node *parent = nullptr;

        while (curr != nullptr)
        {
            parent = curr;
            if (val < curr->val)
                curr = curr->left;
            else if (val > curr->val)
                curr = curr->right;
            else
            {
                return;
            }
        }

        if (val < parent->val)
            parent->left = new Node(val);
        else
        {
            parent->right = new Node(val);
        }
        treeSize++;
    }

    template <typename T>
    T inline &BinaryTree<T>::find_elem(const T &val)
    {
        if (!h_node)
            return 0;

        Node *curr = h_node;
        while (curr != nullptr)
        {
            if (val < curr)
                curr = curr->left;
            else if (val > curr)
                curr = curr->right;
            else
            {
                return val;
            }
        }

        return 0;
    }

    template <typename T>
    void BinaryTree<T>::printTree()
    {

        /*
            Метод вывода дерева на консоль
            ************************************************************
            Func for print tree in terminal
        */

        if (!h_node || treeSize == 0)
        {
            std::cerr << "CONTAINER ERROR: tree is empty!" << '\n';
            return;
        }

        std::queue<Node *> n_q;
        n_q.push(h_node);
        size_t curr_level = 1;
        while (!n_q.empty())
        {
            /*
                !BFS
                ------------------------------------------------------------
                Реализация BFS (нерекурсивного) алгоритма обхода бинарного в ширину дерева для печати элементов оного на каждом уровне в консоль
                ************************************************************
                Realise BFS (non-recursive) algorythm to round binary tree for print elem on each lvl in terminal
            */

            size_t q_size = n_q.size();
            std::cout << "Current level is -> " << curr_level << " elems on level:" << '\n';
            for (size_t i = 0; i < q_size; i++)
            {
                Node *curr = n_q.front();
                if (curr->left != nullptr)
                    n_q.push(curr->left);
                if (curr->right != nullptr)
                    n_q.push(curr->right);

                std::cout << curr->val << "\t";
                n_q.pop();
            }
            std::cout << "\n";
            curr_level++;
        }
        std::cout << "\n";
    }

    template <typename T>
    void BinaryTree<T>::clearTree()
    {
        /*
            !BFS
            ------------------------------------------------------------
            Метод освобождения памяти занятой узлами дерева
            ************************************************************
            Func for clear RAM which is occupied by the nodes of the tree
        */

        if (!h_node)
        {
            std::cout << "Tree is already empty!" << '\n';
            return;
        }

        std::queue<Node *> n_q;
        n_q.push(h_node);
        while (!n_q.empty())
        {

            Node *curr = n_q.front();

            if (curr->left != nullptr)
                n_q.push(curr->left);
            if (curr->right != nullptr)
                n_q.push(curr->right);

            delete curr;
            n_q.pop();
        }

        h_node = nullptr;
    }

    template <typename T>
    int BinaryTree<T>::remove_elem(const T &val)
    {
        /*
            Метод вернет 1 если элемент был удален, в ином случае 0
            ************************************************************
            Return's 1 if elem was deleted, else 0
        */

        if (!h_node || treeSize == 0)
            return 0;

        Node *parent = nullptr;
        Node *curr = h_node;

        while (curr && curr->val != val)
        {
            parent = curr;

            if (val < curr->val)
                curr = curr->left;
            else
            {
                curr = curr->right;
            }
        }

        if (!curr)
            return 0;

        if (curr->right && curr->left)
        {
            Node *succParent = curr;
            Node *succ = curr->right;

            while (succ->left)
            {
                succParent = succ;
                succ = succ->left;
            }

            curr->val = succ->val;

            curr = succ;
            parent = succParent;
        }

        Node *child = (curr->left) ? curr->left : curr->right;

        if (parent == nullptr)
            h_node = parent;
        else if (parent->left == curr)
            parent->left = child;
        else
        {
            parent->right = child;
        }

        delete curr;
        treeSize--;
        return 1;
    }
}