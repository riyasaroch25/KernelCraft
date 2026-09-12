#include "FileNode.h"

FileNode::FileNode(string nodeName, bool directory)
{
    name = nodeName;
    isDirectory = directory;

    firstChild = nullptr;
    nextSibling = nullptr;
    parent = nullptr;
}

FileNode::~FileNode()
{
}