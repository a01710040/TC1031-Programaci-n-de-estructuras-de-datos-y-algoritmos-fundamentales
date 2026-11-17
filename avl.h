#ifndef AVL_H_
#define AVL_H_

#include <string>
#include <sstream>
#include <iostream>

template <class T> class AVL;

template <class T>
class Node {
private:
	T value;
	Node *left, *right;
	int level, balance;

public:
	Node(T);
	Node<T>* add(T);
	bool find(T);
	bool find(T, T&);
	Node<T>* remove(T);
	void removeChilds();
	void inorder(std::stringstream&) const;
	void preorder(std::stringstream&) const;
	void update();
	Node<T>* balance_tree();
	Node<T>* rot_left(Node<T>*);
	Node<T>* rot_right(Node<T>*);
	Node<T>* rot_left_right(Node<T>*);
	Node<T>* rot_right_left(Node<T>*);
	friend class AVL<T>;
};

template <class T>
Node<T>::Node(T val) : value(val), left(0), right(0), level(0), balance(0) {}

template <class T>
void Node<T>::update() {
	int le = 0, ri = 0;

	if (left != 0) {
		le = left->level + 1;
	}
	if (right != 0) {
		ri = right->level + 1;
	}
	if (le > ri) {
		level = le;
	} else {
		level = ri;
	}
	balance = le - ri;
}

template <class T>
Node<T>* Node<T>::add(T val) {
	if (val < value) {
		if (left != 0) {
			left = left->add(val);
		} else {
			left = new Node<T>(val);
		}
	} else {
		if (right != 0) {
			right = right->add(val);
		} else {
			right = new Node<T>(val);
		}
	}
	return balance_tree();
}

template <class T>
bool Node<T>::find(T val) {
	if (val == value) {
		return true;
	} else if (val < value) {
		return (left != 0 && left->find(val));
	} else {
		return (right != 0 && right->find(val));
	}
}

template <class T>
bool Node<T>::find(T val, T &result) {
	if (val == value) {
		result = value;
		return true;
	} else if (val < value) {
		return (left != 0 && left->find(val, result));
	} else {
		return (right != 0 && right->find(val, result));
	}
}

template <class T>
Node<T>* Node<T>::remove(T val) {
	if (val < value) {
		if (left != 0) {
			left = left->remove(val);
		}
	} else if (val > value) {
		if (right != 0) {
			right = right->remove(val);
		}
	} else {
		if (left == 0 || right == 0) {
			Node<T> *child;

			if (left != 0) {
				child = left;
			} else {
				child = right;
			}
			left = 0;
			right = 0;
			delete this;
			return child;
		}
		Node<T> *pred = left;
		while (pred->right != 0) {
			pred = pred->right;
		}
		value = pred->value;
		left = left->remove(value);
	}
	return balance_tree();
}

template <class T>
void Node<T>::removeChilds() {
	if (left != 0) {
		left->removeChilds();
		delete left;
		left = 0;
	}
	if (right != 0) {
		right->removeChilds();
		delete right;
		right = 0;
	}
}

template <class T>
void Node<T>::inorder(std::stringstream &aux) const {
	if (left != 0) {
		left->inorder(aux);
	}
	if (aux.tellp() != 1) {
		aux << " ";
	}
	aux << "(" << value << " " << level << " " << balance << ")";
	if (right != 0) {
		right->inorder(aux);
	}
}

template <class T>
void Node<T>::preorder(std::stringstream &aux) const {
	aux << "(" << value << " " << level << " " << balance << ")";
	if (left != 0) {
		aux << " ";
		left->preorder(aux);
	}
	if (right != 0) {
		aux << " ";
		right->preorder(aux);
	}
}

template <class T>
Node<T>* Node<T>::balance_tree() {
	Node<T> *a = this;

	update();
	if (balance > 1) {
		if (left->balance >= 0) {
			a = rot_right(a);
		} else {
			a = rot_left_right(a);
		}
	} else if (balance < -1) {
		if (right->balance <= 0) {
			a = rot_left(a);
		} else {
			a = rot_right_left(a);
		}
	}
	return a;
}

template <class T>
Node<T>* Node<T>::rot_left(Node<T>* a) {
	Node<T> *b = a->right;

	a->right = b->left;
	b->left = a;
	a->update();
	b->update();
	return b;
}

template <class T>
Node<T>* Node<T>::rot_right(Node<T>* a) {
	Node<T> *b = a->left;

	a->left = b->right;
	b->right = a;
	a->update();
	b->update();
	return b;
}

template <class T>
Node<T>* Node<T>::rot_left_right(Node<T>* a) {
	a->left = rot_left(a->left);
	a = rot_right(a);
	return a;
}

template <class T>
Node<T>* Node<T>::rot_right_left(Node<T>* a) {
	a->right = rot_right(a->right);
	a = rot_left(a);
	return a;
}

template <class T>
class AVL {
private:
	Node<T> *root;

public:
	AVL();
	~AVL();
	bool empty() const;
	void add(T);
	bool find(T) const;
	bool find(T, T&) const;
	void remove(T);
	void removeAll();
	std::string inorder() const;
	std::string preorder() const;
};

template <class T>
AVL<T>::AVL() : root(0) {}

template <class T>
AVL<T>::~AVL() {
	removeAll();
}

template <class T>
bool AVL<T>::empty() const {
	return (root == 0);
}

template <class T>
void AVL<T>::add(T val) {
	if (root != 0) {
		if (!root->find(val)) {
			root = root->add(val);
		}
	} else {
		root = new Node<T>(val);
	}
}

template <class T>
void AVL<T>::remove(T val) {
	if (root != 0) {
		root = root->remove(val);
	}
}

template <class T>
void AVL<T>::removeAll() {
	if (root != 0) {
		root->removeChilds();
	}
	delete root;
	root = 0;
}

template <class T>
bool AVL<T>::find(T val) const {
	if (root != 0) {
		return root->find(val);
	} else {
		return false;
	}
}

template <class T>
bool AVL<T>::find(T val, T &result) const {
	if (root != 0) {
		return root->find(val, result);
	} else {
		return false;
	}
}

template <class T>
std::string AVL<T>::inorder() const {
	std::stringstream aux;

	aux << "[";
	if (!empty()) {
		root->inorder(aux);
	}
	aux << "]";
	return aux.str();
}

template <class T>
std::string AVL<T>::preorder() const {
	std::stringstream aux;

	aux << "[";
	if (!empty()) {
		root->preorder(aux);
	}
	aux << "]";
	return aux.str();
}

#endif
