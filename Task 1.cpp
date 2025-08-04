#include<iostream>
#include<fstream>
#include<string>
#include<sstream>
using namespace std;
template<typename t>
t input(string data_type) {
	t val;
	if (data_type == "int") {
		int val;
	}
	else if ("string") {
		string val;
	}
	else {
		double val;
	}
	do {
		cin >> val;
		if (cin.fail()) {
			cin.clear();
			cin.ignore(512, '\n');
		}
		else {
			return val;
		}

	} while (!cin.fail());


}
class user {
	
private:
	string username;
	int password;
public:
	user() {
		username = "";
		password = 0;
	}
	void set_username(string name) {
		this->username = name;
	}
	void set_password(int password) {
		this->password = password;
	}
	int get_password() {
		return password;
	}
	string get_username() {
		return username;
	}
	void update_user_file() {
		fstream myfile;
		myfile.open("users_list.csv", ios::app);
		if (myfile.is_open()) {
			myfile << username << ',' << password << endl;
		}
		else { cout << " error opening file" << endl; }myfile.close();
	}

};
void load_data(user* &u,int&users) {
	fstream myfile;
	myfile.open("users_list.csv", ios::in);
	if (myfile.is_open()) {
		string data;
		while (getline(myfile, data)) {
			if (data.empty()) {
				break;
			}
			string username,pass;
			
			stringstream ss(data);
			getline(ss, username, ',');
			getline(ss, pass, ',');
			u[users].set_username(username);
			u[users].set_password(stoi(pass));
			users++;

		}
	}
	else {
		cout << "error opening file" << endl;

	}myfile.close();
}
int main() {
	user* u;
	int users = 0, op, password, ch;
	u = new user[100];
	u[0].update_user_file();
	load_data(u, users);
	bool dup_username;
	string username;
	do {
		cout << " enter 1 to add users:" << endl;
		cout << " enter 2 to login :" << endl;
		cout << " press 3 to exit ." << endl;
		op = input<int>("int");
		switch (op) {
		case 1:
			
			cout << " enter username:";
		
		    do{
				dup_username = false;
				username = input<string>("string");
				for (int i = 0;i < users;i++) {
					if (u[i].get_username() == username) {
						cout << "username already present (try another)" << endl;
						dup_username = true;
					}
				}
			} while (dup_username != false);
			cout << " enter password :";
		
				password = input<int>("int");
				
			u[users].set_password(password);
			u[users].set_username(username);
			u[users].update_user_file();
			users++;
			break;
		case 2:
			do {
				cout << " enter user_name:";
				username = input<string>("string");
				cout << "enter password:";
				password = input<int>("int");
				bool user_presence=false;
				for (int i = 0;i < users;i++) {
					if (u[i].get_username() == username && u[i].get_password() == password) {
						cout << " login successful;" << endl;
						user_presence = true;
					}
				}
				if (user_presence == false) {
					cout << " incorrect credentials" << endl;
				}
				cout << "enter 2 to exit and anyother num to try again";
				ch = input<int>("int");
			} while (ch != 2);


			break;
		}
	} while (op != 3);
	



}
