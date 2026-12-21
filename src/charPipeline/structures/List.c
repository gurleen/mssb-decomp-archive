#include "charPipeline/structures/List.h"

// .text:0x80091460 size:0x18
void DSInitList(DSListPtr list, Ptr obj, DSLinkPtr link) {
    list->Head = NULL;
    list->Tail = NULL;
    list->Offset = (u32)link - (u32)obj;
}

// .text:0x80091478 size:0x94
void DSInsertListObject(DSListPtr list, Ptr cursor, Ptr obj) {
    DSLinkPtr link = (DSLinkPtr)(obj + list->Offset);
    DSLinkPtr next;
    DSLinkPtr prev;

    if (list->Head != NULL) {
        if (cursor == NULL) {
            ((DSLinkPtr)(list->Tail + list->Offset))->Next = obj;
            link->Prev = list->Tail;
            link->Next = NULL;
            list->Tail = obj;
        } else {
            next = (DSLinkPtr)(cursor + list->Offset);
            if (cursor == list->Head) {
                // Inserting before the head leaves the new link's Prev unchanged.
                list->Head = obj;
                link->Next = cursor;
                next->Prev = obj;
            } else {
                prev = (DSLinkPtr)(next->Prev + list->Offset);
                link->Next = cursor;
                link->Prev = next->Prev;
                next->Prev = obj;
                prev->Next = obj;
            }
        }
    } else {
        list->Tail = obj;
        list->Head = obj;
        link->Prev = NULL;
        link->Next = NULL;
    }
}
