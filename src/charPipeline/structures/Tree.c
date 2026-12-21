#include "charPipeline/structures/Tree.h"

// .text:0x8009155C size:0x14
void DSInitTree(DSTreePtr tree, Ptr obj, DSBranchPtr branch) {
    tree->Root = NULL;
    tree->Offset = (u32)branch - (u32)obj;
}

// .text:0x80091570 size:0x98
void DSInsertBranchBelow(DSTreePtr tree, Ptr cursor, Ptr obj) {
    DSBranchPtr branch = (DSBranchPtr)(obj + tree->Offset);
    DSBranchPtr parent;
    Ptr sibling = NULL;

    if (cursor != NULL) {
        parent = (DSBranchPtr)(cursor + tree->Offset);
        if (parent->Children != NULL) {
            sibling = parent->Children;
        } else {
            parent->Children = obj;
        }
    } else if (tree->Root != NULL) {
        sibling = tree->Root;
    } else {
        tree->Root = obj;
    }
    if (sibling != NULL) {
        while (((DSBranchPtr)(sibling + tree->Offset))->Next != NULL) {
            sibling = ((DSBranchPtr)(sibling + tree->Offset))->Next;
        }
        ((DSBranchPtr)(sibling + tree->Offset))->Next = obj;
        branch->Prev = sibling;
    } else {
        branch->Prev = NULL;
    }
    branch->Next = NULL;
    branch->Parent = cursor;
}
