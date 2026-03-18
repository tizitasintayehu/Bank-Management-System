#include<iostream>
#include<fstream>
#include<string>
#include <cstdio> // For std::rename
using namespace std;

int NoOfUser=1; //counts no of users or account created
struct account {
    int accno;
    char username[20];
    double balance;
    string typ;
  };
account BankUsers[500];
fstream outFile;
void saveArrayToFile(account arr[]) {
      outFile.open("temp.bin",ios::out);
    if (!outFile) {
        cerr << "Error opening file for writing." << std::endl;
        return;
    }
    outFile.write(reinterpret_cast<const char*>(arr), NoOfUser*sizeof(account));
    outFile.close();
    remove("filename.bin");
    rename("temp.bin", "filename.bin");
}
bool isEmpty(account BankUsers[],int k) {
	string username=BankUsers[k].username;
    return username.empty() && BankUsers[k].accno == 0;
}
void loadArrayFromFile(account arr[]) {
  fstream inFile("filename.bin",ios::in);
    if (!inFile) {
        cerr << "Error opening file for reading." <<endl;
        return;
      }
     inFile.read(reinterpret_cast<char*>(arr), sizeof(account)*500);
      inFile.close();
}
fstream file;
void write(){
	file.open("usersdata.txt", ios::out);//this file is the file which display list of users account in human readable way
	if(file.is_open()){
		file << "\t There are "<<NoOfUser-1<<" number of users"<< endl;
	    file <<"No"<<"\t"<<"Account No"<<"\t" <<"Username"<<"\t" <<"Available Balance"<<"\t"<<" Account type"<<endl;
	    file << "-------------------------------------------------------------------------" << endl;
		  for(int k=1;k<NoOfUser;k++){
		    file <<k<<".\t"<<BankUsers[k].accno<<"\t\t" <<BankUsers[k]. username<<"\t\t" <<BankUsers[k]. balance<<"\t\t\t"<<BankUsers[k].typ<<endl;
		   file << "------------------------------------------------------------------------" << endl;
	       }
	  }else{
	  	cerr<<"error while opening file"<<endl;
	  }
	  file.close();
    }
void create(int k,account users[]){
      cout << "\t ** New Account **" << endl;
      cin. ignore();
      cout << "Enter user's name: " << endl;
      cin. getline(users[k]. username, sizeof(account));
      cout << "Enter initial balance: " << endl;
      cin >> users[k].balance;
 //create acc no //here the program will automatically create acc no making it easier to bank workers
    int type;
      cout << "     choose account type" << endl;
      cout << "   1. Normal account " <<endl;
      cout << "   2. Female's account " << endl;
      cout << "   3. Children account" << endl;
      cout << "   4. Sheria account " << endl;
     cout << "Enter choice: " << endl;
      cin>>type;
     switch(type){
       case 1:users[k]. typ="Normal";
               break;
       case 2:users[k]. typ="Female's";
               break;
       case 3:users[k]. typ="children's ";
               break;
       case 4: users[k]. typ="Sheria";
                break;
       default : cout << "Error!! enter the correct choice" << endl;
      }
      users[k].accno=1000580+NoOfUser;
      NoOfUser++;
      cout << "\t Account Created Successfully" << endl;
      cout << "Your Account No is : " <<users[k]. accno<<" \t Don't forget acc no"<< endl;
      cout << "-----------------------------------" << endl;
}
void deposit(){
    cout << "\t **deposit money **" << endl;
   cout << "Enter your acc no: ";
   int InAccNo;
    cin>>InAccNo;
    bool found=false;
             double amount;
       for(int i=0;i<=NoOfUser;i++){
         if(InAccNo==BankUsers[i].accno){
             cout << "Enter amount" << endl;
             cin>>amount;
             BankUsers[i].balance+=amount;
             found=true;
         }
       }
       if(!found){
        cout << "Account Don't found..." << endl;
       }else{
       cout<<"*** "  << amount<<" birr has been deposited successfuly" << endl;
       }
       cout << "--------------------------" << endl;
}
void withdrew(){
    cout << "\t **withdrew money **" << endl;
   cout << "Enter your acc no: ";
   int InAccNo;
    cin>>InAccNo;
    bool found=false;
             double amount;
     for(int i=0;i<=NoOfUser;i++){
         if(InAccNo==BankUsers[i].accno){
                int checkAmount=0;
           do{  cout << "Enter amount: " << endl;
             cin>>amount;
              if(amount<=BankUsers[i]. balance){
                BankUsers[i]. balance-=amount;
                found=true;
                 checkAmount=1;
               }
             else{ cout << "Insufficient balance  !" << endl;
                }
           }while(checkAmount!=1);
         }
       }
       if(!found){
        cout << "Account Don't found..." << endl;
       }else{
        cout<<"*** " << amount<<" birr has been withdrawn successfuly" << endl;
       }
       cout << "--------------------------" << endl;
}
void treansfer(){
    cout << "\t **Transfer  Money **" << endl;
    int SenAccNo, ReAccNo; bool foundSen=false , foundRe=false;
  cout << "Enter your acc no: ";cin>>SenAccNo;
                         double amount;
     for(int i=0;i<=NoOfUser;i++){
        if(SenAccNo==BankUsers[i].accno){
            foundSen=true;//senders accoun found
            cout << "Enter recivers acc no: ";cin>>ReAccNo;
             for(int j=0;j<=NoOfUser;j++){
                if(ReAccNo==BankUsers[j].accno){
                  foundRe=true;//recivers account foun
                    int checkAmount=0;
                       do{  cout << "Enter amount: " << endl;
                         cin>>amount;
                          if(amount<=BankUsers[i]. balance){
                            BankUsers[i]. balance-=amount;
                            BankUsers[j]. balance+=amount;
                             checkAmount=1;
                           }
                         else{ cout << "Insufficient balance  !" << endl;
                            }
                       }while(checkAmount!=1);
                }
           }
        }
      }
   if(!foundSen){
        cout << "Sender's Don't found..." << endl;
       }else{
         if(!foundRe){
                 cout << "Receivers Don't found..." << endl;
           }else
          cout<<"*** " << amount<<" birr has been transfered successfuly" << endl;
       }
  cout << "--------------------------" << endl;
}


void retrivedata(){
    cout << "\t **Account data **" << endl;
   cout << "Enter your acc no: ";
   int ReAccNo;
    cin>>ReAccNo;
    bool found=false;
       for(int i=0;i<NoOfUser;i++){
         if(ReAccNo==BankUsers[i].accno){
	         found=true;
	         cout << "   | User Name: " <<BankUsers[i]. username<<endl;
	         cout << "   | Account balance : " <<BankUsers[i]. balance<<endl;
	         cout << "   | Account type: " <<BankUsers[i]. typ<<endl;
	         }
       }
   if(!found){
        cout << "Account Don't found..." << endl;
       }else{
       cout << "*Information Provided*" << endl;
       }
  cout << "--------------------------" << endl;
}
void modify(){
    cout << "\t **Modify account**" << endl;
   cout << "Enter your acc no: ";
   int InAccNo;
    cin>>InAccNo;
    bool found=false;
       for(int i=0;i<=NoOfUser;i++){
             if(InAccNo==BankUsers[i].accno){
             found=true;
             cout << "--What modification required--" << endl;
              cout << "   1. Change username " <<endl;
              cout << "   2. Change account type" << endl;
              int choice;
              cout << "Enter your choice: ";cin>>choice;
             switch(choice){
              case 1: cout << "Enter the new username: ";
                         cin.ignore();
                         cin.getline(BankUsers[i].username , sizeof(account));
                         break;
              case 2: int type;
                cout << "     Choose the new account type" << endl;
                 cout << "   1. Normal account " <<endl;
                 cout << "   2. Female's account " << endl;
                 cout << "   3. Children account" << endl;
                 cout << "   4. Sheria account " << endl;
               cout << "Enter choice: " << endl;
                cin>>type;
                 switch(type){
                  case 1: BankUsers[i]. typ="Normal";break;
                  case 2: BankUsers[i]. typ="Female's";break;
                  case 3:  BankUsers[i]. typ="children's ";break;
                  case 4:  BankUsers[i]. typ="Sheria";break;
                  default : cout << "Error!! enter the correct choice" << endl;
                    }  }} }
   if(!found){
        cout << "Account Don't found..." << endl;
       }else cout << "*Account modified successfuly*" << endl;
  cout << "----------------------------------" << endl;}

void allusers(){
 cout << "\t There are "<<NoOfUser-1<<" number of users"<< endl;
  cout <<"No"<<"\t"<<"Account No"<<"\t" <<"Username"<<"\t" <<"Available Balance"<<"\t"<<" Account type"<<endl;
  cout << "-------------------------------------------------------------------------" << endl;
  for(int k=1;k<NoOfUser;k++){
    cout <<k<<".\t"<<BankUsers[k].accno<<"\t\t" <<BankUsers[k]. username<<"\t\t" <<BankUsers[k]. balance<<"\t\t\t"<<BankUsers[k].typ<<endl;
   cout << "-------------------------------------------------------------------" << endl;
  }
}
int main()
{
 loadArrayFromFile(BankUsers);//this function read past records from bin file which is our permanent store
     for(int i=0;i<500;i++){
     	if(!isEmpty(BankUsers,i)){
     		NoOfUser++;
		 }
	 }
   cout<<"\t *WELCOME TO OUR BANK*"<<endl;
    cout << "----------------------------------------" << endl;
    cout<<"The number of users of the bank right now is: "<<NoOfUser-1<<endl;
    int option;
  do{
    cout << "\t1. Create account " << endl;
    cout << "\t2. Deposit amount " << endl;
    cout << "\t3. Withdraw amount" << endl;
    cout << "\t4. Transfer money" << endl;
    cout << "\t5. Retrieve account data" << endl;
    cout << "\t6. Modify account " << endl;
    cout << "\t7. All account data's" << endl;
    cout << "\t8. Transfer to other banks" << endl;
    cout << "\t9. Exit" << endl;
    cout << "Enter your choice (1-8)" << endl;
    cin >> option;
    switch(option){
    case 1: create(NoOfUser,BankUsers);
            saveArrayToFile(BankUsers);//to save changes on the array in every instance of account update
            write();
	   break;
    case 2: deposit();
             saveArrayToFile(BankUsers);
             write();
            break;
    case 3: withdrew();
            saveArrayToFile(BankUsers);
            write();
            break;
    case 4: treansfer();
            saveArrayToFile(BankUsers);
            write();
        break;
    case 5: retrivedata();
       break;
    case 6: modify();
            saveArrayToFile(BankUsers);
            write();
       break;
    case 7:  allusers();
            write();
        break;
    case 8: cout << "*This feature will come soon*" << endl;
      cout << "---------------------------------------------" << endl;
        break;
    case 9: cout << "Exiting...." << endl;
        break;
    default : cout << "Error!! enter the correct choice" << endl;
    cout << "-----------------------------------" << endl;
    }
 }while(option !=9);
     return 0;
}
