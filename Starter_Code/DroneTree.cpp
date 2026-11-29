// DroneTree.cpp
// ESE 224 Fall 2026 Final Project (Part II) starter code
// Team members: Katie Ni, Yangzoom Lama
//
// Write every operation recursively using the private helpers (Section 6).
// The tree does NOT own the units: delete tree nodes only, never node->unit.

#include "DroneTree.h"
#include <iostream>
using namespace std;

DroneTree::DroneTree() : root(nullptr), count(0) {}

DroneTree::~DroneTree() { destroy(root); }

void DroneTree::destroy(TreeNode* node)
{
    if (node) {
        destroy(node->left);
        destroy(node->right);
        delete node;
    }
}

bool DroneTree::insert(DeliveryUnit* u)
{
    if (insertHelper(root, u)) { count++; return true; }
    return false;
}

bool DroneTree::insertHelper(TreeNode*& node, DeliveryUnit* u)
{
    if (node == nullptr) {
        node = new TreeNode{u, nullptr, nullptr};
        return true;
    }
    if (u->getID() == node->unit->getID()) {
        return false;
    }
    if (u->getID() < node->unit->getID()) {
        return insertHelper(node->left, u);
    } 
    else {
        return insertHelper(node->right, u);
    }
}

DeliveryUnit* DroneTree::search(int id, int& comparisons) const
{
    comparisons = 0;
    return searchHelper(root, id, comparisons);
}

DeliveryUnit* DroneTree::searchHelper(TreeNode* node, int id, int& comparisons) const
{
    if (node == nullptr) {
        return nullptr;
    }
    comparisons++;
    if (id == node->unit->getID()) {
        return node->unit;
    }
    if (id < node->unit->getID()) {
        return searchHelper(node->left, id, comparisons);
    } 
    else {
        return searchHelper(node->right, id, comparisons);
    }
}

bool DroneTree::remove(int id)
{
    if (removeHelper(root, id)) { count--; return true; }
    return false;
}

bool DroneTree::removeHelper(TreeNode*& node, int id)
{
    if (node == nullptr) {
        return false;
    }
    if (id < node->unit->getID()) {
        return removeHelper(node->left, id);
    }
    else if (id > node->unit->getID()) {
        return removeHelper(node->right, id);
    }
    //target node reached
    else {
        if (node->left == nullptr) {        //no left child
            TreeNode* temp = node;
            node = node->right;
            delete temp;
            return true;
        }
        else if (node->right == nullptr) {  //no right child
            TreeNode* temp = node;
            node = node->left;
            delete temp;
            return true;
        }
        else {    //two children, replace with in-order successor
            TreeNode* temp = node->right;
            while (temp->left != nullptr) {
                temp = temp->left;
            }
            node->unit = temp->unit; 
            return removeHelper(node->right, temp->unit->getID());
        }
    }
}

void DroneTree::inOrder() const { inOrderHelper(root); cout << endl; }
void DroneTree::preOrder() const { preOrderHelper(root); cout << endl; }
void DroneTree::postOrder() const { postOrderHelper(root); cout << endl; }

void DroneTree::inOrderHelper(TreeNode* node) const { 
    if (node) {
        inOrderHelper(node->left);
        cout << node->unit->getID() << " ";
        inOrderHelper(node->right);
    }
}
void DroneTree::preOrderHelper(TreeNode* node) const { 
    if (node) {
        cout << node->unit->getID() << " ";
        preOrderHelper(node->left);
        preOrderHelper(node->right);
    }
}
void DroneTree::postOrderHelper(TreeNode* node) const { 
    if (node) {
        postOrderHelper(node->left);
        postOrderHelper(node->right);
        cout << node->unit->getID() << " ";
    }
}

int DroneTree::height() const { return heightHelper(root); }

int DroneTree::heightHelper(TreeNode* node) const
{
    if (node == nullptr) {
        return 0;
    }
    int leftHeight = heightHelper(node->left);
    int rightHeight = heightHelper(node->right);
    return 1 +(leftHeight>rightHeight? leftHeight:rightHeight);
}

int DroneTree::size() const { return count; }

// Bonus

int DroneTree::countNodes(TreeNode* cur) const
{
    if (cur == nullptr) return 0;
    return 1 + countNodes(cur->left)+ countNodes(cur->right);
}

void DroneTree::collectInOrder(TreeNode* cur, DeliveryUnit** arr, int& idx) const
{
    if (cur == nullptr) return;
    collectInOrder(cur->left, arr, idx);
    arr[idx++] = cur-> unit;
    collectInOrder(cur->right, arr, idx);
}

DroneTree::TreeNode* DroneTree::buildBalancedHelper(DeliveryUnit** arr, int left, int right)
{
    if (left > right) return nullptr;

    int mid = left + (right - left) /2;
    TreeNode* node = new TreeNode{arr[mid], nullptr, nullptr};
    node->left = buildBalancedHelper(arr, left, mid - 1);
    node->right = buildBalancedHelper(arr, mid + 1, right);
    return node;
}

void DroneTree::rebuildBalanced()
{
    int n = countNodes(root);
    if (n <= 1) {
        return;
    }

    DeliveryUnit** sortedUnits = new DeliveryUnit*[n];
    int idx = 0;
    collectInOrder(root, sortedUnits, idx);

    destroy(root);
    root = buildBalancedHelper(sortedUnits, 0, n - 1);
    count = n;

    delete[] sortedUnits;
}