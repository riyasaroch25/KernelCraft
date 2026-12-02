#ifndef FILE_SYSTEM_H
#define FILE_SYSTEM_H

<<<<<<< HEAD
#include <string>
=======
>>>>>>> 6a8c15fa5b11345c3474bcac94898bb48b159482
#include "FileNode.h"

class FileSystem
{
private:
    FileNode* root;
<<<<<<< HEAD
    FileNode* findNode(FileNode* current, std::string name);
    void displayRecursive(FileNode* node, int level);
    void deleteRecursive(FileNode* node);
    bool deleteNode(FileNode* current, std::string name);
=======

    FileNode* findNode(FileNode* current, string name);
    void displayRecursive(FileNode* node, int level);
    void deleteRecursive(FileNode* node);
    bool deleteNode(FileNode* current, string name);
>>>>>>> 6a8c15fa5b11345c3474bcac94898bb48b159482

public:
    FileSystem();
    ~FileSystem();
<<<<<<< HEAD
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
=======

    bool createDirectory(string name, string parentName);
    bool createFile(string name, string parentName);

    bool search(string name);
    bool remove(string name);

    void display();
};

#endif
>>>>>>> 6a8c15fa5b11345c3474bcac94898bb48b159482
