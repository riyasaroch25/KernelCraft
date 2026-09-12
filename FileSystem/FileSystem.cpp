#include "FileSystem.h"
#include <iostream>

using namespace std;

FileSystem::FileSystem()
{
    root = new FileNode("Root", true);
}

FileNode* FileSystem::findNode(FileNode* current, string name)
{
    if (current == nullptr)
        return nullptr;

    if (current->name == name)
        return current;

    FileNode* result = findNode(current->firstChild, name);

    if (result != nullptr)
        return result;

    return findNode(current->nextSibling, name);
}

bool FileSystem::createDirectory(string name, string parentName)
{
    FileNode* parent = findNode(root, parentName);

    if (parent == nullptr || !parent->isDirectory)
        return false;

    FileNode* newNode = new FileNode(name, true);

    newNode->parent = parent;

    if (parent->firstChild == nullptr)
    {
        parent->firstChild = newNode;
    }
    else
    {
        FileNode* temp = parent->firstChild;

        while (temp->nextSibling != nullptr)
            temp = temp->nextSibling;

        temp->nextSibling = newNode;
    }

    return true;
}

bool FileSystem::createFile(string name, string parentName)
{
    FileNode* parent = findNode(root, parentName);

    if (parent == nullptr || !parent->isDirectory)
        return false;

    FileNode* newNode = new FileNode(name, false);

    newNode->parent = parent;

    if (parent->firstChild == nullptr)
    {
        parent->firstChild = newNode;
    }
    else
    {
        FileNode* temp = parent->firstChild;

        while (temp->nextSibling != nullptr)
            temp = temp->nextSibling;

        temp->nextSibling = newNode;
    }

    return true;
}

bool FileSystem::search(string name)
{
    return findNode(root, name) != nullptr;
}

void FileSystem::displayRecursive(FileNode* node, int level)
{
    if (node == nullptr)
        return;

    for (int i = 0; i < level; i++)
        cout << "    ";

    if (node->isDirectory)
        cout << "[DIR] " << node->name << "/" << endl;
    else
        cout << "[FILE] " << node->name << endl;

    displayRecursive(node->firstChild, level + 1);
    displayRecursive(node->nextSibling, level);
}

void FileSystem::display()
{
    cout << "\n===== FILE SYSTEM =====\n";

    displayRecursive(root, 0);
}

void FileSystem::deleteRecursive(FileNode* node)
{
    if (node == nullptr)
        return;

    deleteRecursive(node->firstChild);
    deleteRecursive(node->nextSibling);

    delete node;
}

bool FileSystem::deleteNode(FileNode* current, string name)
{
    if (current == nullptr)
        return false;

    FileNode* child = current->firstChild;
    FileNode* previous = nullptr;

    while (child != nullptr)
    {
        if (child->name == name)
        {
            if (previous == nullptr)
                current->firstChild = child->nextSibling;
            else
                previous->nextSibling = child->nextSibling;

            child->nextSibling = nullptr;
            deleteRecursive(child);

            return true;
        }

        previous = child;
        child = child->nextSibling;
    }

    child = current->firstChild;

    while (child != nullptr)
    {
        if (deleteNode(child, name))
            return true;

        child = child->nextSibling;
    }

    return false;
}

bool FileSystem::remove(string name)
{
    if (name == "Root")
        return false;

    return deleteNode(root, name);
}

FileSystem::~FileSystem()
{
}