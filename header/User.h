

#ifndef DSA_PROJECT_USER_H
#define DSA_PROJECT_USER_H

using namespace std;
#include <string>


class User {
	private:
		string id;
		string name;
		string password;

	protected:
		User();
		User(string name, string password, string id);

	public:
		virtual ~User() = default;
		string getId();
		string getName();
		string getPassword();
		void setName(string name);
		void setPassword(string password);
		void setId(string Id);
		bool verifyPass(string pw);
		bool signIn(string name, string pw);
		bool registerUser(string name, string pw);
		void displayProducts();
};


#endif //DSA_PROJECT_USER_H
