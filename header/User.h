

#ifndef DSA_PROJECT_USER_H
#define DSA_PROJECT_USER_H

using namespace std;
#include <string>
#include "LinkedList.h"
#include "Product.h"
#include <type_traits>


class User {
	private:
		string id;
		string name;
		string password;

	public:
		User();
		User(string name, string password, string id);
		string getId();
		string getName();
		string getPassword();
		void setName(string name);
		void setPassword(string password);
		void setId(string Id);
		bool verifyPass(string pw);
		bool signIn(string name, string pw);
		void displayProducts(LinkedList<Product>& products);

		template <typename T>
		bool registerUser(string name, string pw, LinkedList<T>& list) {
			static_assert(is_base_of<User, T>::value, "T must derive from User");

			if (name.empty() || pw.length() < 5) return false;

			Node<T>* curr = list.getHead();
			while (curr != nullptr) {
				if (curr->data.getName() == name) return false;   // name taken
				curr = curr->next;
			}

			this->name = name;
			this->password = pw;
			return true;
		}
};


#endif //DSA_PROJECT_USER_H
