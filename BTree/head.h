#pragma once
#include <iostream>
using namespace std;

const int m = 3;
typedef int KeyType;

typedef struct BTNode {
    int keynum;
    struct BTNode* parent;
    KeyType key[m + 1];
    struct BTNode* kids[m + 1];
    int pci;
}BTNode, * BTree;
typedef struct {
    BTNode* pt;
    int i;
    int tag; 
}Result;

BTree NewRoot(BTNode* lp, KeyType k, BTNode* rp) {
    BTNode* r = new BTNode{};
    r->keynum = 1;
    r->parent = NULL;
    r->key[1] = k;
    r->kids[0] = lp;
    r->kids[1] = rp;
    if (lp) lp->parent = r;
    if (rp) rp->parent = r;
    return r;
}

void Add(BTree T, KeyType key, BTree p) {
    if (!T)  return;
    int i = 0;
    for (; i < T->keynum && T->key[i + 1] < key; i++);
    for (int j = T->keynum;j > i;j--) {
        T->key[j + 1] = T->key[j];
        T->kids[j + 1] = T->kids[j];
    }
    T->key[i + 1] = key;
    T->kids[i + 1] = p;
    if (p)   p->parent = T;
    T->keynum++;
}

BTree Split(BTNode *q, int s) {
    BTNode* sp = new BTNode{};
    int i, j, n = q->keynum;
    for (i = s + 1,j=1;i <= n;i++,j++) {
        sp->key[j] = q->key[i];
        sp->kids[j] = q->kids[i];
    }
    sp->kids[0] = q->kids[s];
    sp->keynum = n - s;
    sp->parent = q->parent;
    if (sp->kids[0] != NULL) {
        for (int i = 0;i <= n - s;i++) {
            sp->kids[i]->parent = sp;
            sp->kids[i]->pci = i;
        }
    }
    q->keynum = s - 1;
    return sp;
}

BTree Insert(BTree T, KeyType key, BTNode* q) {
    if (!T)  T = NewRoot(NULL, key, NULL);
    if (!q)  return T;
    int finished = 0, needNewRoot = 0;
    KeyType t = key;
    BTNode* sp = NULL;
    while (!finished && !needNewRoot) {
        Add(q, t, sp);
        if (q->keynum < m) finished = 1;
        else {
            int s = (m + 1) / 2;
            sp = Split(q, s);
            t = q->key[s];
            if (q->parent) {
                q = q->parent;
            }
            else   needNewRoot = 1;
        }
    }
    if (needNewRoot) T = NewRoot(q, t, sp);
    return T;
}

int pos, stopped;
void InsertPos(BTree T, KeyType key) {
    if (!T || stopped) return;
    for (int i = 0; i <= T->keynum; i++) {
        InsertPos(T->kids[i], key);
        if (i < T->keynum) {
            if (T->key[i + 1] < key) pos++;
            else { stopped = 1; return; }
        }
    }
}

int Find(BTNode* p, KeyType key) {
    int i;
    for (i = 0;i < p->keynum && p->key[i + 1] <= key;i++);
    return i;

}

Result Search(BTree T, KeyType key) {
    int i = 0, found = 0;
    Result ret;
    BTNode* p = T, * q = NULL;
    while (p && !found) {
        i = Find(p, key);
        if (i > 0 && p->key[i] == key)  found = 1;
        else {
            q = p;
            p = p->kids[i];
            if (p)   p->pci = i;
        }
    }
    if (found) {
        ret.i = i;  ret.pt = p;   ret.tag = 1;
    }
    else {
        ret.i = i;  ret.pt = q;   ret.tag = 0;
    }
    return ret;
}

BTree Create(BTree T, int* data, int n) {
    for (int i = 0;i < n;i++) {
        Result r = Search(T, data[i]);
        if (r.tag == 0) {
            T = Insert(T, data[i], r.pt);
        }
        else continue;
    }
    return T;
}

void Traverse(BTree T) {
    if (!T)  return;
    BTNode* p = T;
    for (int i = 0;i <= p->keynum;i++) {
        if (p->kids[i]) {
            Traverse(p->kids[i]);
        }
        if (i < p->keynum) {
            cout << p->key[i + 1] << " ";
        }
    }
}