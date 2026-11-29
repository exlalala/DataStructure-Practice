#pragma once
#include <iostream>
using namespace std;

#define KeyType int
#define total_len 20
#define block_len 4

typedef struct {
	KeyType key;
	int start;
}IndexItem;

typedef struct {
	IndexItem* iterms;
	int length;
}IndexTable;

void CreateIndexTable(IndexTable& T, KeyType *a) {
	int block_num = total_len / block_len;
	T.iterms = new IndexItem[block_num];
	T.length = block_len;
	for (int i = 0;i < total_len;i=i+T.length) {
		int block_index = i / T.length;
		T.iterms[block_index].start = i;
		KeyType max = a[i];
		for (int j = 1;j < T.length;j++) {
			if (a[i + j] > max&&(i+j)<total_len) {
				max = a[i + j];
			}
		}
		T.iterms[block_index].key = max;
	}
}

void Search(IndexTable T, KeyType *a,KeyType goal) {
	int block_num = total_len / block_len;
	int low = 0, high = block_num - 1;
	if (goal > T.iterms[high].key) {
		cout << goal << "未找到！" << endl;
		return;
	}
	int goal_index=-1;
	while (low<=high) {
		int mid = (high + low) / 2;
		if (T.iterms[mid].key >= goal) {
			high = mid - 1;
			goal_index = mid;
		}
		if (T.iterms[mid].key < goal) {
			low = mid + 1;
		}
	}

	if (goal_index == -1) {
		cout << goal << "未找到！" << endl;
		return;
	}

	int start_index = T.iterms[goal_index].start;
	int end_index = start_index + T.length;
	if (end_index > total_len) end_index = total_len;
	for (int i = start_index;i < end_index;i++) {
		if (a[i] == goal) {
			cout << goal << "找到了！是序列的第" << i + 1 << "个！" << endl;
			return;
		}
	}

	cout << goal << "未找到！" << endl;
	return;
}