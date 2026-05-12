/**
 * @file minheap.cpp
 * @brief Implementation of MinHeap class
 */
#include "minheap.h"

/// @brief Helper class for binary representation of heap indices
class spcBinary
{
public:
    string num = "";
    void increase()
    {
        bool chck = 1;
        for (int i = 0; i < num.length(); i++)
        {
            if (num[i] == '0')
            {
                chck = 0;
                break;
            }
        }
        if (chck == 1)
        {
            int x = num.length() + 1;
            num = "";
            for (int i = 0; i < x; i++)
            {
                num += "0";
            }
        }
        else
        {
            string arr[num.length()];
            for (int i = 0; i < num.length(); i++)
            {
                arr[i] = num[i];
            }
            string carry = "1";
            for (int i = num.length() - 1; i >= 0; i--)
            {
                if (carry == "1" && arr[i] == "1")
                {
                    arr[i] = "0";
                    carry = "1";
                }
                else
                {
                    arr[i] = "1";
                    carry = "0";
                    break;
                }
            }
            int x = num.length();
            num = "";
            for (int i = 0; i < x; i++)
            {
                num += arr[i];
            }
        }
    }
};

/// @brief Restore min-heap property by moving node up the tree
/// @param node The node to move up (percolate up)
/// @details Swaps with parent if value is smaller, recursively
void heapifyUp(HeapNode *node)
{
    if (node->par && node->val < node->par->val)
    {
        int temp = node->val;
        node->val = node->par->val;
        node->par->val = temp;
        heapifyUp(node->par);
    }
}

/// @brief Restore min-heap property by moving node down the tree
/// @param node The node to move down (percolate down)
/// @details Swaps with smaller child if needed, recursively
void heapifyDown(HeapNode *node)
{
    HeapNode *minnode = node;
    if (node->left && node->left->val < minnode->val)
    {
        minnode = node->left;
    }
    if (node->right && node->right->val < minnode->val)
    {
        minnode = node->right;
    }
    if (minnode != node)
    {
        int temp = node->val;
        node->val = minnode->val;
        minnode->val = temp;
        heapifyDown(minnode);
    }
}

/// @brief Default constructor
MinHeap::MinHeap()
{
}

/// @brief Insert a value into the min-heap
/// @param num The integer value to insert
/// @details Finds the next available leaf position and percolates up
void MinHeap::push_heap(int num)
{
    if (size == 0)
    {
        root = new HeapNode(num);
        size++;
        return;
    }
    HeapNode *newheapnode = new HeapNode(num);
    HeapNode *current;
    HeapNode *currentpar;
    spcBinary binSize;
    int n = size;

    while (n > 0)
    {
        binSize.increase();
        n--;
    }
    current = root;
    currentpar = NULL;
    for (int i = 0; i < binSize.num.length(); i++)
    {
        currentpar = current;
        if (binSize.num[i] == '0')
        {
            current = current->left;
        }
        else
        {
            current = current->right;
        }
    }
    if (!currentpar->left)
    {
        currentpar->left = newheapnode;
        newheapnode->par = currentpar;
    }
    else
    {
        currentpar->right = newheapnode;
        newheapnode->par = currentpar;
    }
    size++;
    heapifyUp(newheapnode);
}

/// @brief Get the minimum value (root) of the heap
/// @return The smallest integer in the heap
int MinHeap::get_min()
{
    return root->val;
}

/// @brief Remove the minimum element (root) from the heap
/// @details Replaces root with last element and heapifies down
void MinHeap::pop()
{
    HeapNode *current;
    HeapNode *currentpar;
    spcBinary binSize;
    int n = size - 1;

    while (n > 0)
    {
        binSize.increase();
        n--;
    }
    current = root;
    for (int i = 0; i < binSize.num.length(); i++)
    {
        currentpar = current;
        if (binSize.num[i] == '0')
        {
            current = current->left;
        }
        else
        {
            current = current->right;
        }
    }
    root->val = current->val;
    if (current->par->left == current)
    {
        current->par->left = NULL;
    }
    else
    {
        current->par->right = NULL;
    }
    delete current;
    size--;
    heapifyDown(root);
}

void recdestructor(HeapNode *root)
{
    if (!root)
    {
        return;
    }
    recdestructor(root->left);
    recdestructor(root->right);
    delete root;
}
MinHeap::~MinHeap()
{
    recdestructor(root);
}