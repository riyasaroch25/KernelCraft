#ifndef FILE_SYSTEM_H
#define FILE_SYSTEM_H

#include "FileNode.h"

class FileSystem
{
private:
    FileNode* root;

    FileNode* findNode(FileNode* current, string name);
    void displayRecursive(FileNode* node, int level);
    void deleteRecursive(FileNode* node);
    bool deleteNode(FileNode* current, string name);

public:
    FileSystem();
    ~FileSystem();

    bool createDirectory(string name, string parentName);
    bool createFile(string name, string parentName);

    bool search(string name);
    bool remove(string name);

    void display();
};

#endif