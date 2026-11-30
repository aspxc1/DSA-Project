

#include "../header/User.h"
#include "../header/FileManager.h"
#include "../header/Admin.h"
#include "../header/FileManager.h"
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

template <typename T>
static User* findByName(LinkedList<T>& list, const string& name) {
	Node<T>* curr = list.getHead();
	while (curr != nullptr) {
		if (curr->data.getName() == name) return &curr->data;
		curr = curr->next;
	}
	return nullptr;
}

bool User::signIn(string name, string pw) {
	User* found = nullptr;

	if (dynamic_cast<Customer*>(this)) {
		found = findByName(FileManager::getCustomers(), name);
	}
	else if (dynamic_cast<Admin*>(this)) {
		found = findByName(FileManager::getAdmins(), name);
	}

	if (found == nullptr || !found->verifyPass(pw)) {
		return false;
	}

	this->id = found->id;
	this->name = found->name;
	this->password = found->password;
	return true;
}

bool User::registerUser(string name, string pw) {
	if (name.empty() || pw.empty() || pw.length() < 5) {
		return false;
	}

	if (Customer* c = dynamic_cast<Customer*>(this)) {
		if (findByName(FileManager::getCustomers(), name) != nullptr) {
			return false;
		}
		this->name = name;
		this->password = pw;
		c->setId(FileManager::getCustomers().generateId('C'));
		FileManager::getCustomers().append(*c);
		return true;
	}

	if (Admin* a = dynamic_cast<Admin*>(this)) {
		if (findByName(FileManager::getAdmins(), name) != nullptr) {
			return false;
		}
		this->name = name;
		this->password = pw;
		a->setId(FileManager::getAdmins().generateId('A'));
		FileManager::getAdmins().append(*a);
		return true;
	}
	return false;
}

void User::displayProducts() {
	LinkedList<Product>& products = FileManager::getProducts();

	if (products.empty()) {
		cout << "No products available." << endl;
		return;
	}

	bool isAdmin = (dynamic_cast<Admin*>(this) != nullptr);

	Node<Product>* curr = products.getHead();

	while (curr != nullptr) {
		if (isAdmin || curr->data.getStock() > 0) {
			curr->data.display();
		}
		curr = curr->next;
	}
}

template <typename T>
static bool nameTaken(LinkedList<T>& list, const string& name) {
	Node<T>* curr = list.getHead();
	while (curr != nullptr) {
		if (curr->data.getName() == name) return true;
		curr = curr->next;
	}
	return false;
}