#ifndef FILENODE_H
#define FILENODE_H

#include <string>

using namespace std;

class FileNode
{
public:
    string name;
    bool isDirectory;

    FileNode* firstChild;
    FileNode* nextSibling;
    FileNode* parent;

    FileNode(string nodeName, bool directory);

    ~FileNode();
};

#endif