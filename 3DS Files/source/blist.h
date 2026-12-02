// blist -- bWare's intrusive list, the methods the port has reached.
//
// A bList is its own sentinel: a bNode, eight bytes, two links, pointing at
// itself when the list is empty. A bTList<T> is a bList whose nodes are T's
// first eight bytes, so any record that begins with its links can be sorted
// through a cast. Most of the port's lists spell out their own node type
// (ContactNode, CarNode, WorldList); this is the shape they all share.
//
// bList::Sort (0x00238328) is ported here because five bTList<T>::Sort
// instantiations reach it: World's cars, the flailer's object chunks, the
// visible cars, the queued files and the tourney points. AddSorted, which
// TestForContact uses, is still contact.c's own.

#ifndef BLIST_H
#define BLIST_H

#include <stdint.h>
#include "p32.h"

typedef struct bNode {
    struct bNode *next;   // 0
    struct bNode *prev;   // 4
} bNode;

// 32-bit intrusive list node for disc-overlaid records that must stay 8 bytes
// on 64-bit targets (aarch64). All globals and lowheap allocations sit < 4 GB.
typedef struct bNode32 {
    uint32_t next;        // 0
    uint32_t prev;        // 4
} bNode32;

typedef char bnode32_size_check[sizeof(bNode32) == 8 ? 1 : -1];

static inline void bnode32_init_head(bNode32 *head)
{
    uint32_t self = p32_of(head);
    head->next = self;
    head->prev = self;
}

static inline void bnode32_ensure(bNode32 *head)
{
    if (head->next == 0)
        bnode32_init_head(head);
}

static inline bNode32 *bnode32_next(const bNode32 *n)
{
    return (bNode32 *)p32_ptr(n->next);
}

static inline bNode32 *bnode32_prev(const bNode32 *n)
{
    return (bNode32 *)p32_ptr(n->prev);
}

static inline void bnode32_set_next(bNode32 *n, bNode32 *v)
{
    n->next = p32_of(v);
}

static inline void bnode32_set_prev(bNode32 *n, bNode32 *v)
{
    n->prev = p32_of(v);
}

static inline int bnode32_empty(bNode32 *head)
{
    bnode32_ensure(head);
    return head->next == p32_of(head);
}

static inline void bnode32_add_head(bNode32 *head, bNode32 *node)
{
    bNode32 *first;
    bnode32_ensure(head);
    first = bnode32_next(head);
    bnode32_set_next(node, first);
    bnode32_set_prev(node, head);
    bnode32_set_prev(first, node);
    bnode32_set_next(head, node);
}

static inline void bnode32_add_tail(bNode32 *head, bNode32 *node)
{
    bNode32 *last;
    bnode32_ensure(head);
    last = bnode32_prev(head);
    bnode32_set_next(last, node);
    bnode32_set_prev(node, last);
    bnode32_set_prev(head, node);
    bnode32_set_next(node, head);
}

static inline void bnode32_remove(bNode32 *node)
{
    bNode32 *p = bnode32_prev(node);
    bNode32 *n = bnode32_next(node);
    bnode32_set_next(p, n);
    bnode32_set_prev(n, p);
}

// Nonzero when a may stay in front of b.
typedef int32_t (*bListInOrderFn)(bNode *a, bNode *b);

// 0x00238328. A bubble sort. Each pass walks the list with a node a and
// the node b after it. When in_order(a, b) is nonzero, a moves on to b.
// When it is zero, b is unlinked and put back in front of a, and a stays
// where it is. The passes repeat until one moves nothing. A list of fewer
// than two nodes takes one pass and is left alone.
//
// While b is off the list, the listing poisons both its links with 11
// (bNode's debug fill) and then overwrites them straight away. The port
// leaves the fill out.
void blist_sort(bNode *list, bListInOrderFn in_order);

#endif
