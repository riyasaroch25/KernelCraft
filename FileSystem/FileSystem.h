#ifndef FILE_SYSTEM_H
#define FILE_SYSTEM_H

#include <string>
#include "FileNode.h"

class FileSystem
{
private:
    FileNode* root;
    FileNode* findNode(FileNode* current, std::string name);
    void displayRecursive(FileNode* node, int level);
    void deleteRecursive(FileNode* node);
    bool deleteNode(FileNode* current, std::string name);

public:
    FileSystem();
    ~FileSystem();
    FileSystem(const FileSystem&) = delete;
    FileSystem& operator=(const FileSystem&) = delete;

    bool createDirectory(std::string name, std::string parentName);
    bool createFile(std::string name, std::string parentName);
    bool search(std::string name);
    bool remove(std::string name);
    void display();

    // Read-only traversal and reset, used by the persistence layer.
    const FileNode* getRoot() const;
    bool isEmpty() const;
    void clear();
};

#endif
