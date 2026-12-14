#include "ChainHT.h"
#include "openHT.h"

int main() {
	ChainHT HT1 = Init_HT(n);
	int a[] = { 7,8,30,11,18,9,14 };
	for (int i = 0;i < n;i++) {
		Insert(HT1, a[i]);
	}
	cout << "链地址法！！" << endl;
	Output(HT1);
	Success_Search(HT1);
	Unsuccess_Search(HT1);

	OpenHT HT2 = Init_OpenHT(m, Linear);
	for (int i = 0;i < n;i++) {
		Insert(HT2, a[i]);
	}
	cout << endl << "线性探测法！！" << endl;
	Output(HT2);
	Success_Search(HT2);
	Unsuccess_Search(HT2);

	OpenHT HT3 = Init_OpenHT(m, Quadratic);
	for (int i = 0;i < n;i++) {
		Insert(HT3, a[i]);
	}
	cout << endl <<"二次探测法！！" << endl;
	Output(HT3);
	Success_Search(HT3);
	Unsuccess_Search(HT3);

	return 0;
}