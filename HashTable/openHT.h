#pragma once
#include "ChainHT.h"

enum ProbeType{Linear,Quadratic};
typedef struct {
	ElemType* es;
	int size;
	int count;
	ProbeType type;
}*OpenHT;

OpenHT Init_OpenHT(int size,ProbeType type) {
	OpenHT HT = (OpenHT)malloc(sizeof(*HT));
	if (!HT)	return NULL;
	HT->size = size;
	HT->es = (ElemType*)malloc(HT->size * sizeof(ElemType));
	if (!HT->es)	return NULL;
	for (int i = 0;i < HT->size;i++) {
		HT->es[i] = -1;
	}
	HT->count = 0;
	HT->type = type;
	return HT;
}

void Probe_Linear(OpenHT HT,int &hi,int &count) {
	hi = (hi + 1) % HT->size;
	count++;
}

void Probe_Quadratic(OpenHT HT,int& hi,int h0, int& count) {
	int k = (count + 1) / 2;
	int d = (count % 2 == 1) ? k * k : -k * k;
	hi = (h0 + d%HT->size + HT->size) % HT->size;
	count++;
}

void Insert(OpenHT HT, ElemType e) {
	if (!HT)	return;
	if (HT->count >= HT->size) {
		cout << "散列表已满，无法插入 " << e << endl;
		return;
	}
	int hi = e * 3 % MOD;
	int h0 = hi;
	if (HT->es[hi] == -1)	HT->es[hi] = e;
	else if (HT->type == Linear) {
		int cnt = 1;
		while (HT->es[hi] != -1) {
			Probe_Linear(HT, hi, cnt);
		}
		HT->es[hi] = e;
	}
	else if (HT->type == Quadratic) {
		int cnt = 1;
		while (HT->es[hi] != -1) {
			Probe_Quadratic(HT, hi, h0, cnt);
		}
		HT->es[hi] = e;
	}
	HT->count++;
}

void Output(OpenHT HT) {
	if (!HT)	return;
	cout << "哈希表构造如下：" << endl;
	for (int i = 0;i < HT->size;i++) {
		cout << "'" << HT->es[i] << "' ";
	}
	cout << endl;
}

void Success_Search(OpenHT HT) {
	if (!HT || HT->count == 0)	return;
	int total = 0;
	for (int i = 0; i < HT->size; i++) {
		if (HT->es[i] == -1) continue;
		ElemType temp = HT->es[i];
		int h0 = temp * 3 % MOD;
		int h = h0;
		int cnt = 1;
		while (HT->es[h] != temp) {
			if (HT->type == Linear) Probe_Linear(HT,h, cnt);
			else Probe_Quadratic(HT,h, h0, cnt);
			if (cnt > HT->size) break;
		}
		total += cnt;
	}
	cout << "查找成功时，平均查找次数为：" << 1.0 * total / HT->count << endl;
}

void Unsuccess_Search(OpenHT HT) {
	if (!HT)	return;
	int total = 0;
	for (int i = 0;i < HT->count;i++) {
		int cnt = 1;
		int temp = i;
		int h0 = temp;
		if (HT->es[temp] == -1) {
			total++;
			continue;
		}
		else {
			while (HT->es[temp] != -1){
				if (HT->type == Linear)	Probe_Linear(HT, temp, cnt);
				else  Probe_Quadratic(HT, temp, h0, cnt);
			}
			total += cnt;
		}
	}
	cout << "查找失败时，平均查找次数为：" ;
	if (HT->type == Linear)	cout << 1.0 * total / MOD << endl;
	else  cout << 1.0 * total / HT->count << endl;
}
	