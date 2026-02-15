#include<iostream>
#include<string>
using namespace std;
class flight{
	public: 
		string *name;
		int seatNumber;
		
		flight(string n, int sn){
			this->name = new string(n);
			seatNumber = sn;
		}
		
		flight(const flight& other){
			this->name = new string(*other.name);
			seatNumber = other.seatNumber;
		}
		
		flight& operator = (const flight& other){
			if(this !=& other){
				delete name;
				this->name = new string(*other.name);
				this->seatNumber = other.seatNumber;
				return *this;
			}
		}
		~flight(){
			delete name;
		}
		
		void display(){
			cout<<"Name: "<< *name <<endl;
			cout << "Seat Number: " << seatNumber << endl;
		}
};
int main(){
	flight f1("Ameerah", 23);
	f1.display();
	flight f2 = f1;
	f2.display();
	*f1.name = "Ateeba";
	f1.seatNumber = 5;
	
	f1.display();
	f2.display();
	
	return 0;
}