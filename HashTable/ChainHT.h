#pragma once
#include <iostream>
using namespace std;
const int n = 7;
const int m = 10;
const int MOD = 7;

typedef int KeyType;
typedef KeyType ElemType;
typedef struct LNode {
	KeyType key;
	struct LNode* next;
}LNode, * LinkList;

typedef struct HashTable {
	LinkList* list;
	int size;
	int count;
}HashTable, * ChainHT;

ChainHT Init_HT(int size) {
	ChainHT HT;
	HT = (ChainHT)malloc(sizeof(HashTable));
	if (!HT)	return NULL;
	HT->size = size;
	HT->list = (LinkList*)malloc(HT->size*sizeof(LinkList));
	for (int i = 0;i < HT->size;i++) {
		HT->list[i] = NULL;
	}
	HT->count = 0;
	return HT;
}

void Insert(ChainHT HT, ElemType e) {
	if (!HT)	return;
	int hi = e * 3 % MOD;
	LNode* temp = HT->list[hi];
	LNode* pre = NULL;
	while (temp != NULL && temp->key != e) {
		pre = temp;
		temp = temp->next;
	}
	if (temp == NULL) {
		LNode* p = (LNode*)malloc(sizeof(LNode));
		if (!p)	return;
		p->key = e;
		p->next = NULL;
		if (pre == NULL) {
			HT->list[hi] = p;
		}
		else{
			pre->next = p;
		}
		HT->count++;
	}
	else {
		cout << "元素已存在!插入失败！" << endl;
	}
}

void Output(ChainHT HT) {
	if (!HT)	return;
	cout << "哈希表构造如下：" << endl;
	for (int i = 0;i < HT->size;i++) {
		LNode* temp = HT->list[i];
		cout <<i<<":";
		while (temp != NULL) {
			cout << temp->key << " -> ";
			temp = temp->next;
		}
		cout << "NULL" << endl;
	}
}

void Success_Search(ChainHT HT) {
	if(!HT||HT->count==0)  return;
	int count[m] = { 0 };
	int j = 1;
	for(int i=0;i<HT->size;i++){
		LNode* temp = HT->list[i];
		while (temp != NULL) {
			count[j]++;
			j++;
			temp = temp->next;
		}
		j = 0;
	}
	int total = 0;
	for (int i = 0; i < n ;i++) {
		total += count[i]*(i+1);
	}
	cout << "查找成功时，平均查找长度为：" << 1.0 * total / HT->count << endl;
}

void Unsuccess_Search(ChainHT HT) {
	if(!HT)  return;
	int count[m] = { 0 };
	for (int i = 0;i < HT->size;i++) {
		LNode* temp = HT->list[i];
		if (temp == NULL) {
			continue;
		}
		else {
			int idx = 0;
			while (temp != NULL) {
				idx++;
				temp = temp->next;
			}
			count[idx]++;
		}
	}
	int total = 0;
	for (int i = 0; i < HT->size;i++) {
		total += count[i] * i;
	}
	cout << "查找失败时，平均查找长度为：" << 1.0 * total / MOD << endl;
}
