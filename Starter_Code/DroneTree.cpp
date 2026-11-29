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
    // TODO: smaller IDs left, larger right; false on a duplicate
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
    // TODO: one comparison per node examined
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
    // TODO: three cases; two children -> in-order successor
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
    /* TODO */ 
    if (node) {
        inOrderHelper(node->left);
        cout << node->unit->getID() << " ";
        inOrderHelper(node->right);
    }
}
void DroneTree::preOrderHelper(TreeNode* node) const { 
    /* TODO */ 
    if (node) {
        cout << node->unit->getID() << " ";
        preOrderHelper(node->left);
        preOrderHelper(node->right);
    }
}
void DroneTree::postOrderHelper(TreeNode* node) const { 
    /* TODO */ 
    if (node) {
        postOrderHelper(node->left);
        postOrderHelper(node->right);
        cout << node->unit->getID() << " ";
    }
}

int DroneTree::height() const { return heightHelper(root); }

int DroneTree::heightHelper(TreeNode* node) const
{
    // TODO: empty tree 0, one node 1
    if (node == nullptr) {
        return 0;
    }
    int leftHeight = heightHelper(node->left);
    int rightHeight = heightHelper(node->right);
    return 1 +(1>rightHeight? leftHeight:rightHeight);
}

int DroneTree::size() const { return count; }
