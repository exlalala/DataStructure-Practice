#pragma once
#include <iostream>
using namespace std;
typedef int ElemType;

typedef struct AVL_Node {
	ElemType data;
	struct AVL_Node* lchild;
	struct AVL_Node* rchild;
	int height;
};

typedef AVL_Node* AVL_Tree;

void Update_Height(AVL_Node* node) {
	if (!node) return;
	int lh = node->lchild ? node->lchild->height : 0;
	int rh = node->rchild ? node->rchild->height : 0;
	node->height = (lh > rh ? lh : rh) + 1;
}

AVL_Tree L_Rotation(AVL_Tree& T) {
	AVL_Node* temp = T->rchild;
	T->rchild = T->rchild->lchild;
	temp->lchild = T;

	Update_Height(T);
	Update_Height(temp);
	return temp;
}

AVL_Tree R_Rotation(AVL_Tree& T) {
	AVL_Node* temp = T->lchild;
	T->lchild = T->lchild->rchild;
	temp->rchild = T;

	Update_Height(T);
	Update_Height(temp);
	return temp;
}

AVL_Tree L_R_Rotation(AVL_Tree& T) {
	T->lchild = L_Rotation(T->lchild);
	T = R_Rotation(T);

	Update_Height(T);
	return T;
}

AVL_Tree R_L_Rotation(AVL_Tree& T) {
	T->rchild = R_Rotation(T->rchild);
	T = L_Rotation(T);

	Update_Height(T);
	return T;
}

AVL_Tree Insert(AVL_Tree& T, ElemType x) {
	if (!T) {
		T = new AVL_Node;
		T->data = x;
		T->height = 1;
		T->lchild = nullptr;
		T->rchild = nullptr;
	}
	else if (x < T->data) {
		T->lchild = Insert(T->lchild, x);
		int lh = T->lchild ? T->lchild->height : 0;
		int rh = T->rchild ? T->rchild->height : 0;
		if (lh - rh == 2) {
			if (x < T->lchild->data)
				T = R_Rotation(T);
			else
				T = L_R_Rotation(T);
		}
	}
	else if (x > T->data) {
		T->rchild = Insert(T->rchild, x);
		int lh = T->lchild ? T->lchild->height : 0;
		int rh = T->rchild ? T->rchild->height : 0;
		if (lh - rh == -2) {
			if (x > T->rchild->data)
				T = L_Rotation(T);
			else
				T = R_L_Rotation(T);
		}
	}
	else {
		cout << "该节点已存在！插入失败！" << endl;
	}

	Update_Height(T);
	return T;
}


void Inorder_Traverse(AVL_Tree T) {
	if (!T)	return;
	Inorder_Traverse(T->lchild);
	cout << T->data << " ";
	Inorder_Traverse(T->rchild);
}

AVL_Tree Get_Balance(AVL_Tree& T) {
	if (!T)	return T;
	T->lchild = Get_Balance(T->lchild);
	T->rchild = Get_Balance(T->rchild);
	Update_Height(T);

	int lh = T->lchild ? T->lchild->height : 0;
	int rh = T->rchild ? T->rchild->height : 0;
	int balance = lh - rh;
	if (balance == 2) {
		int llh = T->lchild->lchild ? T->lchild->lchild->height : 0;
		int lrh = T->lchild->rchild ? T->lchild->rchild->height : 0;
		int balance_next = llh - lrh;
		if (balance_next >=0 )	T = R_Rotation(T);
		else  T = L_R_Rotation(T);
	}
	else if (balance == -2) {
		int rlh = T->rchild->lchild ? T->rchild->lchild->height : 0;
		int rrh = T->rchild->rchild ? T->rchild->rchild->height : 0;
		int balance_next = rlh - rrh;
		if (balance_next <=0 )	T = L_Rotation(T);
		else  T = R_L_Rotation(T);
	}
	return T;
}

AVL_Tree Delete(AVL_Tree& T,ElemType x) {
	if (!T) {
		cout << "未找到！" << endl;
		return T;
	}
	if (x < T->data) {
		T->lchild = Delete(T->lchild, x);
	}
	else if (x > T->data) {
		T->rchild = Delete(T->rchild, x);
	}
	else {
		if (T->lchild && T->rchild) {
			AVL_Node* temp = T->lchild;
			while (temp->rchild) {
				temp = temp->rchild;
			}
			T->data = temp->data;
			T->lchild = Delete(T->lchild, temp->data);
		}
		else {
			AVL_Node* temp = T;
			if (T->lchild) T = T->lchild;
			else T = T->rchild;
			delete temp;
		}
	}
	if (T) {
		T = Get_Balance(T);
	}
	return T;
}