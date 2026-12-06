#include "head.h"

int main()
{
	AVL_Tree T{};
	const int a[7] = { 13 ,24, 37 ,90, 52, 99 ,61 };
	for (int i = 0; i < 7; i++)
		Insert(T,a[i]);
	cout << "当前的二叉树中序遍历：" << endl;
	Inorder_Traverse(T);
	ElemType temp;
	cout << endl << endl << "输入要删除的关键字，,0结束" << endl;
	cin >> temp;
	while (temp) {

		Delete(T,temp);
		cout << "当前的二叉树中序遍历：" << endl;
		Inorder_Traverse(T);
		cout << endl << endl << "输入要删除的关键字,0结束" << endl;
		cin >> temp;
	}

	return 0;
}