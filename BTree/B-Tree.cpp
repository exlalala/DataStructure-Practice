#include "head.h"

int main() {
	int data[] = {13,24,37,90,52,99,61,12,67};
	BTree T = NULL;
	T = Create(T, data, 9);
	cout << "目前B树遍历：" << endl;
	Traverse(T);

	KeyType temp;
	cout << endl << endl << "输入要查找的关键字,0结束" << endl;
	cin >> temp;
	while (temp) {
		Result r = Search(T, temp);
		if (r.tag == 1)	
			cout <<"查找成功！指针值为：" << r.pt << endl;
		else {
			pos = 1; stopped = 0;
			InsertPos(T, 50);
			cout << "插入位置：第 " << pos << " 个" << endl;
			T = Insert(T, 50, r.pt);
		}

		cout << endl << "输入要查找的关键字,0结束" << endl;
		cin >> temp;
	}
	cout << "目前B树遍历：" << endl;
	Traverse(T);
	cout << endl;
	return 0;
}