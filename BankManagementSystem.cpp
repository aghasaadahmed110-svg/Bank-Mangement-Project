#include <iostream>
#include <fstream>
#include <string>
using namespace std;
float balance;
int AdminMode()
{
	string acctype;
 	int apassword=123;
	int apass,ID;
	string username,userpassword;
    cout<<"Enter Admin Password: ";
    cin>>apass;
    if(apass==apassword)
    {
    cout << "Enter new Card ID for user registration: ";
    cin >> ID;

    cout << "Enter Full name : ";
    cin.ignore();
    getline(cin,username);

    cout << "Set Password: ";
    cin >> userpassword;
    
    cout<<"Select Account type \n 1. Current Account (No profit tax) \n 2. Savings Account (15% profits tax)\n 3. Premium account (30% profits tax): \n";
    cin.ignore();
    getline(cin,acctype);

    ofstream file("bankdetails.txt", ios::app); 
    file << ID <<" "<< username <<" "<< userpassword <<" "<< acctype<< endl;
    file.close();

    cout << "User registered successfully!\n";
   }   
   else
   cout<<"Wrong Password!";
}
Userfunct()
{
	string acctype;
	int select;
	float depo,withd,tax;
	cout<<"Select \n 1. Deposit \n 2. Withdraw \n 3. View Amount\n 4. Exit: \n";
	cin>>select;
	switch (select)
	{
		case 1:
			{
			cout<<"\nEnter the amount of money to deposit: ";
	        cin>>depo;
	        balance+=depo;
	        break;
			}
		case 2:
			{
			cout<<"\nEnter the amount to be withdrawn: ";
	    	cin>>withd;
	    	if(balance<withd)
	    	cout<<"\nYou do not have enough money!\n";
	    	else
	    	{ 
	    	balance-=withd; 
	    	if(acctype=="Savings"||acctype=="savings")
	        {
	        	tax=balance*0.15;
	        	balance=-tax;
			}
			else if(acctype=="Premium"||acctype=="premium")
			{
				tax=balance*0.30;
				balance-=tax;
			}
	    	ifstream file("bankdetails.txt");
	    	string Name;
            file >> Name;
			{
            cout<<"\n"<<Name<<" you currently have "<<balance<<" rupees in your account.\n";
			file.close(); 
			}
		    }
			break;
		case 3:
			cout<<"You have "<<balance<<" rupees in your bank account.";
			break;
		case 4:
			 break;
	}
    }
}
bool UserLogin() 
{
    int cardnum;
    string userpassword;

    cout << "Enter Your Bank ID Number: ";
    cin >> cardnum;

    cout << "Enter password: ";
    cin >> userpassword;

    ifstream file("bankdetails.txt");
    int id;
	string name,upassword,actype;
    while(file >> id >> name >> upassword >> actype)
	{
        if ( id == cardnum && upassword == userpassword)
		{
            cout << "Login successful! Welcome " << name << endl;
            file.close();
            Userfunct();
            return true;
        }
    }
    file.close();
    cout << "Login failed! Invalid ID or password.\n";
    return false;
}
int main() 
{
	int choice;
	do
	{
    cout << "1. Admin Mode\n";
    cout << "2. User Mode\n";
    cout<<"3. Exit\n";
    cout << "Enter choice: ";
    cin >> choice;

    switch (choice)
    {
    	case 1:
    		{
    		 AdminMode();
    		 break;
    	    }
    	case 2:
    		{
    		UserLogin();
    		break;
			}
		default:
			break;
	}
    }while(choice!=3);
 return 0;
}
