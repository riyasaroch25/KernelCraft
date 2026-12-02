#include "../FileSystem/FileSystem.h"
#include <cassert>

int main()
{
    FileSystem fs;
    assert(fs.search("Root"));
    assert(fs.createDirectory("docs", "Root"));
    assert(fs.createFile("notes.txt", "docs"));
    assert(fs.search("notes.txt"));
    assert(!fs.createFile("notes.txt", "Root")); // globally unique names
    assert(!fs.createDirectory("bad/name", "Root"));
    assert(!fs.createFile("no-parent.txt", "missing"));
    assert(!fs.remove("Root"));
    assert(fs.remove("docs")); // removing a directory removes descendants
    assert(!fs.search("docs"));
    assert(!fs.search("notes.txt"));
    return 0;
}
