#include "FileSystem.h"
<<<<<<< HEAD

#include <iostream>
#include <cctype>

using namespace std;

namespace {
bool validName(const string& name)
{
    if (name.empty() || name == "." || name == "..") return false;
    for (unsigned char ch : name)
        if (isspace(ch) || ch == '/' || ch == '\\') return false;
    return true;
}
}

FileSystem::FileSystem() : root(new FileNode("Root", true)) {}

FileNode* FileSystem::findNode(FileNode* current, string name)
{
    if (current == nullptr) return nullptr;
    if (current->name == name) return current;
    FileNode* result = findNode(current->firstChild, name);
    return result != nullptr ? result : findNode(current->nextSibling, name);
=======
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
>>>>>>> 6a8c15fa5b11345c3474bcac94898bb48b159482
}

bool FileSystem::createDirectory(string name, string parentName)
{
<<<<<<< HEAD
    if (!validName(name) || name == "Root" || findNode(root, name) != nullptr) return false;
    FileNode* parent = findNode(root, parentName);
    if (parent == nullptr || !parent->isDirectory) return false;
    FileNode* node = new FileNode(name, true);
    node->parent = parent;
    if (parent->firstChild == nullptr) parent->firstChild = node;
    else {
        FileNode* last = parent->firstChild;
        while (last->nextSibling != nullptr) last = last->nextSibling;
        last->nextSibling = node;
    }
=======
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

>>>>>>> 6a8c15fa5b11345c3474bcac94898bb48b159482
    return true;
}

bool FileSystem::createFile(string name, string parentName)
{
<<<<<<< HEAD
    if (!validName(name) || name == "Root" || findNode(root, name) != nullptr) return false;
    FileNode* parent = findNode(root, parentName);
    if (parent == nullptr || !parent->isDirectory) return false;
    FileNode* node = new FileNode(name, false);
    node->parent = parent;
    if (parent->firstChild == nullptr) parent->firstChild = node;
    else {
        FileNode* last = parent->firstChild;
        while (last->nextSibling != nullptr) last = last->nextSibling;
        last->nextSibling = node;
    }
    return true;
}

bool FileSystem::search(string name) { return findNode(root, name) != nullptr; }

void FileSystem::displayRecursive(FileNode* node, int level)
{
    if (!node) return;
    for (int i = 0; i < level; ++i) cout << "    ";
    cout << (node->isDirectory ? "[DIR] " : "[FILE] ") << node->name;
    if (node->isDirectory) cout << '/';
    cout << '\n';
=======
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

>>>>>>> 6a8c15fa5b11345c3474bcac94898bb48b159482
    displayRecursive(node->firstChild, level + 1);
    displayRecursive(node->nextSibling, level);
}

void FileSystem::display()
{
    cout << "\n===== FILE SYSTEM =====\n";
<<<<<<< HEAD
=======

>>>>>>> 6a8c15fa5b11345c3474bcac94898bb48b159482
    displayRecursive(root, 0);
}

void FileSystem::deleteRecursive(FileNode* node)
{
<<<<<<< HEAD
    if (!node) return;
    deleteRecursive(node->firstChild);
    deleteRecursive(node->nextSibling);
=======
    if (node == nullptr)
        return;

    deleteRecursive(node->firstChild);
    deleteRecursive(node->nextSibling);

>>>>>>> 6a8c15fa5b11345c3474bcac94898bb48b159482
    delete node;
}

bool FileSystem::deleteNode(FileNode* current, string name)
{
<<<<<<< HEAD
    if (!current) return false;
    FileNode* child = current->firstChild;
    FileNode* previous = nullptr;
    while (child) {
        if (child->name == name) {
            if (previous) previous->nextSibling = child->nextSibling;
            else current->firstChild = child->nextSibling;
            child->nextSibling = nullptr;
            deleteRecursive(child);
            return true;
        }
        previous = child;
        child = child->nextSibling;
    }
    for (child = current->firstChild; child; child = child->nextSibling)
        if (deleteNode(child, name)) return true;
=======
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

>>>>>>> 6a8c15fa5b11345c3474bcac94898bb48b159482
    return false;
}

bool FileSystem::remove(string name)
{
<<<<<<< HEAD
    if (name == "Root" || !validName(name)) return false;
    return deleteNode(root, name);
}

const FileNode* FileSystem::getRoot() const { return root; }

bool FileSystem::isEmpty() const { return root->firstChild == nullptr; }

// Remove everything below Root; Root itself always exists.
void FileSystem::clear()
{
    deleteRecursive(root->firstChild);
    root->firstChild = nullptr;
}

FileSystem::~FileSystem()
{
    deleteRecursive(root);
    root = nullptr;
}
=======
    if (name == "Root")
        return false;

    return deleteNode(root, name);
}

FileSystem::~FileSystem()
{
}
>>>>>>> 6a8c15fa5b11345c3474bcac94898bb48b159482
