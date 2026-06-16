#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <limits>
#include <cstdlib>
using namespace std;

const string RED = "\033[31m";
const string GREEN = "\033[32m";
const string YELLOW = "\033[33m";
const string BLUE = "\033[34m";
const string MAGENTA = "\033[35m";
const string CYAN = "\033[36m";
const string WHITE = "\033[37m";
const string RESET = "\033[0m";


class Account {
protected:
    string bankName="sbi";
    int bankcode=1005;
    string accountHolderName;
    string accountNumber;
    string accountpassword;
    string email;
    string addharNumber;
    string phoneNumber;
    double balance; 
    vector<string>transactionHistory;

public:
    virtual ~Account() = default;
    virtual void savefile() const = 0;
    virtual void loadformfile() = 0;
    virtual void mainmenu() = 0;
    virtual void createAccount() = 0;
    virtual void loginBankAccount() = 0;
    virtual void depositeMoney() = 0;
    virtual void withdrawMoney() = 0;
    virtual void checkBalance() const = 0;
    virtual void accountDetails() const = 0;
    virtual void alltansactionHistory() const = 0;
};

class bankAccount : public Account {
public:
    void savefile() const override;
    void loadformfile() override;
    void mainmenu() override;
    void createAccount() override;
    void loginBankAccount() override;
    void depositeMoney() override;
    void withdrawMoney() override;
    void checkBalance() const override;
    void accountDetails() const override;
    void alltansactionHistory() const override;
};

void bankAccount::savefile() const {
    ofstream file(accountNumber+".txt");
    if(file.is_open()){
        file<<accountHolderName<<endl;
        file<<accountNumber<<endl;
        file<<accountpassword<<endl;
        
        file<<email<<endl;
        file<<addharNumber<<endl;
        file<<phoneNumber<<endl;
        file<<balance<<endl;
        for(auto transaction :transactionHistory){
            file<<transaction<<endl;
        }
        file.close();
    }
    else{
        cout<<"error opening file\n";
    }
}

void bankAccount::loadformfile(){
    ifstream file(accountNumber +".txt");
    if(file.is_open()){
        getline(file,accountHolderName);
        getline(file,accountNumber);
        getline(file,accountpassword);
        getline(file,email);
        getline(file,addharNumber);
        getline(file,phoneNumber);
        file>>balance;
        file.ignore();
        transactionHistory.clear(); // Clear existing history before loading
         string transaction;
        while(getline(file,transaction)){
            transactionHistory.push_back(transaction);
        }file.close();
    }
        else{
            cout<<"error opening file"<<endl;
        }

}

void bankAccount::createAccount(){
cout<<GREEN<<"     Create Account    "<<endl;
cout<<"-----------------------"<<endl;
cout<<"enter your name:";
getline(cin,accountHolderName);
cout<<"enter email:";
getline(cin,email);
cout<<"enter your phone number";
getline(cin,phoneNumber);
cout<<"your addhar no ";
getline(cin, addharNumber);
cout<<"enter account password";
getline(cin,accountpassword);
cout<<"----------------------------\n";
cout<<RESET;


balance=500.0;
int accountNo;
ifstream file("state-bank-of-india.txt");
if(file.is_open()){
    file>>accountNo;
    file.close();
} else accountNo = 105; // Initialize gracefully if file is missing

ofstream output("state-bank-of-india.txt");
if(output.is_open()){
    output<<accountNo+1;
    output.close(); 
} else cout<<"error opening file\n";

accountNumber=bankName+to_string(bankcode)+to_string(accountNo);
transactionHistory.push_back("deposite:"+to_string(balance));

 cout<<YELLOW<<"account created succesfully\n";
 cout<<"account number:"<<accountNumber<<endl;
 cout<<"account password:"<<accountpassword<<endl;
 cout<<"min balance:500.0\n";
cout<<"----------------------------------------\n";
savefile();
}


void bankAccount::loginBankAccount(){
    string enteredAccountNumber;
    string enteredPassword;
    cout<<BLUE<<"   login account    \n";
    cout<<"----------------------\n";
    cout<<"enter account number\n";
    getline(cin,enteredAccountNumber);
    accountNumber=enteredAccountNumber;

    ifstream file(enteredAccountNumber +".txt");
    if(file.is_open()){
        loadformfile();
        cout<<"enter password:";
        getline(cin,enteredPassword);

        if(accountpassword == enteredPassword){
            cout<<"login succesfully\n";
            mainmenu();
        }else cout<<"wrong password\n";
        file.close();

    }else{
        cout<<"account not found\n";

    }

}

void bankAccount::depositeMoney(){
    double amount;
    cout<<"enter amount to deposite\n";
    if (!(cin >> amount)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << RED << "Invalid input. Please enter numbers only.\n" << RESET;
        return;
    }
    if (amount>0){
        balance+=amount;
        transactionHistory.push_back("deposite:"+to_string(amount));
        savefile();
        cout<<"succesfuly deposite\n";
        cout<<"new balance:"<<balance<<endl;
    }else cout<<"invalid amount\n";
    

}

void bankAccount::withdrawMoney(){
    double amount;
    cout<<"enter amount to withdraw:";
    if (!(cin >> amount)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << RED << "Invalid input. Please enter numbers only.\n" << RESET;
        return;
    }
    if (amount>0 && amount <=balance){
        balance-=amount;
        transactionHistory.push_back("withdraw :"+to_string(amount));
        savefile();
        cout<<"widthdraw succesfull\n";
        cout<<"new balance"<<balance<<endl;
    }else cout<<"invalid amount\n";
}


void bankAccount::checkBalance() const {
    cout <<"------------------------------\n";
    cout<<"current balance: "<<balance<<endl;
    cout <<"------------------------------\n";
}

void bankAccount::accountDetails() const {
    cout<<MAGENTA<<"|--------------------------------------------|\n";
    cout<<"             state bank of india              \n";
    cout<<"|--------------------------------------------|\n";

    cout<<BLUE<<"holder name: "<<accountHolderName<<endl;
    cout<<"account no: "<<accountNumber<<endl;
    cout<<"addharcard no: "<<addharNumber<<endl;
    cout<<"email id: "<<email<<endl;
    cout<<"phone no: "<<phoneNumber<<endl;
    cout<<"current balance: "<<balance<<endl;
    cout<<"--------------------------------------------------\n";
    cout<<RESET;
}

void bankAccount::alltansactionHistory() const {
    cout<<"transaction history\n ";
    cout<<YELLOW<<"----------------------------\n";
    cout<<"account holder name : "<<accountHolderName<<endl;
    cout<<"account no: "<<accountNumber<<endl;
    for(const auto &transaction: transactionHistory){
        cout<<transaction<<endl;

    }
    cout<<"--------------------------------\n";
    cout<<RESET;
}

void bankAccount::mainmenu(){
     int choice;
     do{
     cout<<"------------------------------"<<endl;
     cout<<"enter 1 for deposite money "<<endl;
     cout<<"enter 2 for withdraw money"<<endl;
     cout<<"enter 3 for check balance"<<endl;
     cout<<"enter 4 for account details"<<endl;
     cout<<"enter 5 for all transaction history"<<endl;
     cout<<"enter 6 for logout"<<endl;
     cout<<"------------------------------"<<endl;
    cout<<"enter choice";
    if (!(cin >> choice)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        choice = 0; 
    } else {
        cin.ignore();
    }
    system("cls"); // Consider replacing with console clearing loops or native calls for a cross-platform approach
    switch(choice){
        case 1:
        depositeMoney();
        break;

        case 2:
        withdrawMoney();
        break;
        
        case 3: 
        checkBalance();
        break;

        case 4:
        accountDetails();
        break;

        case 5:
        alltansactionHistory();
        break;

        case 6:
        cout<<"loging out\n";
        break;

        default:
        cout<<"invalid choice\n";

    }
}while (choice !=6);
}
 int main(){

    // Demonstrating runtime polymorphism using base class pointer
    Account* account = new bankAccount();
    int choice ;
    do{
         cout<<" Welcome to Tasin Coder Bank Of India" << endl;
        cout<<"--------------------------------------"<<endl;
        cout << "1. Create Account" << endl;
        cout << "2. Login" << endl;
        cout << "3. Exit" << endl;
        cout << "Enter your choice: ";
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            choice = 0; 
        } else {
            cin.ignore();
        }
    system("cls");
    switch(choice){
        case 1:
        account->createAccount();
        break;
            case 2:
                account->loginBankAccount();
                break;
            case 3:
                cout << "Exiting..." << endl;
                break;
            default:
                cout << "Invalid choice. Please try again." << endl;
        }
    } while (choice != 3);

    delete account; // Clean up dynamically allocated memory
    return 0;
 }
