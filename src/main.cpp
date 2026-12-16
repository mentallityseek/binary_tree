#include "../binaryTree/BinaryTree.hpp"

int main()
{
    setlocale(LC_ALL, "ru");

    container::BinaryTree<int> test;

    test.insert_elem(20);
    test.insert_elem(19);
    test.insert_elem(33);
    test.insert_elem(18);
    test.insert_elem(22);
    test.printTree();
    test.remove_elem(22);
    test.printTree();

    return 0;
}