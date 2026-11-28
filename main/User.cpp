

#include "../header/User.h"
#include <iostream>
using namespace std;

User::User(string name, string password, string id) {
	this->id = id;
	this->name = name;
	this->password = password;
}

User::User() {
	this->id = "";
	this->name = "";
	this->password = "";
}

string User::getId() {
	return id;
}

string User::getName() {
	return name;
}

string User::getPassword() {
	return password;
}

void User::setName(string name) {
	this->name = name;
}

void User::setPassword(string password) {
	this->password = password;
}

void User::setId(string id) {
	this->id = id;
}

bool User::verifyPass(string pw) {
	return password == pw;
}

bool User::signIn(string name, string pw) {
	return (this->name == name && password == pw);
}

void User::displayProducts(LinkedList<Product>& products) {
	if (products.empty()) {
		cout << "No products available." << endl;
		return;
	}

	Node<Product>* curr = products.getHead();
	while (curr != nullptr) {
		curr->data.display();
		curr = curr->next;
	}
}