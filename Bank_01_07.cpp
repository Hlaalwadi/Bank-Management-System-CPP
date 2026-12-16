#include <string>
#include <iostream>
#include <cctype>
#include <vector>
#include <fstream>
#include <iomanip>



using namespace std;

const string Clients_FileName = "Client.text";

void Login();


struct stClient_Data
{
	string account_number = "";
	string pinCode = "";
	string Name = "";
	string phone = "";
	double account_Balance = 0;
	bool deleted = false;

};

bool isMY_Client(string, stClient_Data&);
void Show_Menu();
void Transaction_Menu_Screen();

void ShowManageUsersMenue();


struct stUser
{
	string UserName;
	string Password;
	short PremPIN = 0;
	bool deleted = 0;

};

enum enPerm
{

	All = -1, ShowClientList = 1, ENPermAddNewCLient = 2,
	ENPermDeleteCLient = 4, ENPermUpdateClient = 8, ENPermFindCLient = 16,
	enPermTransactions = 32, ManageUsers = 64,

};

void AccesDeniedMessage();
bool isMY_User(string, struct stUser&);
bool CheckPremissionAcces(enPerm Perm);
stUser CurrentUser;



vector <string> Split(string str, string delim = "\\\\")
{
	vector <string> Sentence;

	string token;
	short pos = 0;

	while ((pos = str.find(delim)) != std::string::npos)
	{

		token = str.substr(0, pos);
		Sentence.push_back(token);
		str.erase(0, pos + delim.length());

	}

	if (str != "")
	{
		Sentence.push_back(str);
	}


	return Sentence;

}

stClient_Data stRead_ClientData()
{
	stClient_Data stClient;

	cout << "Please enter client data .\n";

	cout << "\nAccount number : ";
	//Usage of std::ws will extract all the whitesapce character?
	getline(cin >> ws, stClient.account_number);


	while (isMY_Client(stClient.account_number, stClient))
	{

		cout << "the Account number [" << stClient.account_number << "] already used please enter a new one :";

		//Usage of std::ws will extract all the whitesapce character?
		getline(cin >> ws, stClient.account_number);


	}

	cout << "\nPin code : ";
	getline(cin, stClient.pinCode);

	cout << "\nName : ";
	getline(cin, stClient.Name);

	cout << "\nPhone : ";
	getline(cin, stClient.phone);

	cout << "\nAccount Balance : ";
	cin >> stClient.account_Balance;

	return stClient;

}


string ClientData_TO_line(stClient_Data stData, string delim = "\\\\")
{

	string str = "";

	str += stData.account_number + delim;
	str += stData.pinCode + delim;
	str += stData.Name + delim;
	str += stData.phone + delim;
	str += to_string(stData.account_Balance);


	return str;
}

stClient_Data ClientLine_TO_data(string str)
{

	vector <string> Vstr = Split(str);

	stClient_Data stClient;
	string data = "";

	stClient.account_number = Vstr[0];
	stClient.pinCode = Vstr[1];
	stClient.Name = Vstr[2];
	stClient.phone = Vstr[3];
	stClient.account_Balance = stod(Vstr[4]);

	return stClient;

}


void printClientData(stClient_Data Client)
{
	cout <<
		"\nClient data : \n" << "\n------------------------------"
		;

	cout << "\nAccount number : " << Client.account_number << endl;

	cout << "\nPin code : " << Client.pinCode << endl;

	cout << "\nName : " << Client.Name << endl;

	cout << "\nPhone : " << Client.phone << endl;

	cout << "\nAccount Balance : " << Client.account_Balance
		<< "\n------------------------------\n" << endl;


}


void Add_Data_TO_File(string line)
{
	fstream File;

	File.open(Clients_FileName, ios::out | ios::app);
	if (File.is_open())
	{
		File << line << endl;
	}

	File.close();

}


void loadData_TO_File2(vector <string> vline)
{
	fstream File;

	File.open(Clients_FileName, ios::out);

	if (File.is_open())
	{
		for (string line : vline)
		{
			File << line << endl;
		}

	}

	File.close();

}


vector <stClient_Data> GetFile_Content(string file)
{
	fstream File;
	File.open(file, ios::in);

	stClient_Data Client;
	vector <stClient_Data> vClients;

	if (File.is_open())
	{
		string line;
		while (getline(File, line))
		{

			Client = ClientLine_TO_data(line);
			vClients.push_back(Client);
		}

	}

	File.close();
	return vClients;

}


void Add_newClients()
{
	char Y = 'Y';
	if (!CheckPremissionAcces(enPerm::ENPermAddNewCLient))
	{
		AccesDeniedMessage();
		return;

	}

	do
	{
		system("cls");

		cout << "Enter the new Client : ";
		Add_Data_TO_File(ClientData_TO_line(stRead_ClientData()));


		cout << "Do you want to add a new Client ? " << endl;
		cin >> Y;

	} while (Y == 'y' || Y == 'Y');


}


void Print_Client_Data(stClient_Data Client)
{

	cout << "| " << setw(20) << left << Client.account_number;
	cout << "| " << setw(15) << left << Client.pinCode;
	cout << "| " << setw(30) << left << Client.Name;
	cout << "| " << setw(12) << left << Client.phone;
	cout << "| " << setw(12) << left << Client.account_Balance;


}


void Print_Client_File_Content()
{

	if (!CheckPremissionAcces(enPerm::ShowClientList))
	{	
		AccesDeniedMessage();
		return;

	}

	vector <stClient_Data> Clients = GetFile_Content(Clients_FileName);


	cout << "\t\t\tClients Data (" << Clients.size() << ")" << endl;
	cout << "\n\n---------------------------------------------------------------------------------------------------------------------\n";
	cout << "-----------------------------------------------------------------------------------------------------------------------\n\n";

	cout << "| " << setw(20) << left << "account_number";
	cout << "| " << setw(15) << left << "pinCode";
	cout << "| " << setw(30) << left << "Name";
	cout << "| " << setw(12) << left << "phone";
	cout << "| " << setw(12) << left << "account_Balance";

	cout << "\n---------------------------------------------------------------------------------------------------------------------\n";
	cout << "-----------------------------------------------------------------------------------------------------------------------\n\n";



	for (stClient_Data Client : Clients)
	{
		Print_Client_Data(Client);

		cout << endl;

	}


	cout << "\n\n ---------------------------------------------------------------------------------------------------------------------\n";
	cout << "-----------------------------------------------------------------------------------------------------------------------\n\n";




}


string Read_Acc_Number()
{
	string str;

	cout << "Please enter the account number : ";
	cin >> str;


	return str;

}


bool isMY_Client(string AccNum, stClient_Data& Client)
{

	vector <stClient_Data> Clients = GetFile_Content(Clients_FileName);

	for (stClient_Data Cl : Clients)
	{
		if (Cl.account_number == AccNum)
		{
			Client = Cl;
			return true;

		}


	}

	return false;

}


bool MarkClientFor_Delete_ByAccNumber(string Acc, vector <stClient_Data>& vClients)
{

	for (stClient_Data& C : vClients)
	{
		if (C.account_number == Acc)
		{
			C.deleted = true;
			return true;
		}

	}


	return false;

}


vector <stClient_Data> SaveClientsDataToFile(string fileName, vector <stClient_Data> vClients)
{

	fstream file;
	file.open(fileName, ios::out);//OverWrite


	string dataline;

	if (file.is_open())
	{
		for (stClient_Data C : vClients)
		{
			if (C.deleted == false)
			{
				dataline = ClientData_TO_line(C);
				file << dataline << endl;


			}

		}


		file.close();

	}


	return vClients;

}


bool Delete_Client2(vector <stClient_Data>& stClients, string Acc)
{

	char A = 'n';
	stClient_Data Client;


	if (isMY_Client(Acc, Client))
	{
		printClientData(Client);

		cout << "Are you sure you want to delete this client ?\n";
		cin >> A;

		if (A == 'Y' || A == 'y')
		{

			MarkClientFor_Delete_ByAccNumber(Acc, stClients);
			SaveClientsDataToFile(Clients_FileName, stClients);//Account deleted in save process



			stClients = GetFile_Content(Clients_FileName);//updated StClients Vector 


			cout << "\n\nClient deleted succefully ";
			return true;


		}

	}
	else
	{

		cout << "\n\nClient is not found ";
		return false;

	}
	return false;

}



stClient_Data Change_Data(string Acc)
{

	stClient_Data stClient;

	cout << "Please enter client data .\n";

	cout << "\nAccount number : " << Acc << endl;
	stClient.account_number = Acc;


	//Usage of std::ws will extract all the whitesapce character?
	cout << "\nPin code : ";
	getline(cin >> ws, stClient.pinCode);

	cout << "\nName : ";
	getline(cin, stClient.Name);

	cout << "\nPhone : ";
	getline(cin, stClient.phone);

	cout << "\nAccount Balance : ";
	cin >> stClient.account_Balance;

	return stClient;

}


bool Update_Client(vector <stClient_Data>& stClients, string Acc)
{

	char A = 'n';
	stClient_Data Client;


	if (isMY_Client(Acc, Client))
	{
		printClientData(Client);

		cout << "Are you sure you want to Update this client ?\n";
		cin >> A;

		if (A == 'Y' || A == 'y')
		{


			for (stClient_Data& C : stClients)
			{
				if (C.account_number == Acc)
				{
					C = Change_Data(Acc);//Use change data for update
					break;

				}

			}


			SaveClientsDataToFile(Clients_FileName, stClients);

			stClients = GetFile_Content(Clients_FileName);


			cout << "\n\nClient updated succefully ";
			return true;


		}

	}
	else
	{

		cout << "\n\nClient is not found ";
		return false;

	}

	return false;

}



void Delete_Clients()
{
	if (!CheckPremissionAcces(enPerm::ENPermDeleteCLient))
	{
		AccesDeniedMessage();
		return;

	}

	cout << "----------------------------------------------\n" << "\t\tDelete Screen\n"
		<< "----------------------------------------------\n";


	vector <stClient_Data> vClients = GetFile_Content(Clients_FileName);
	string Acc = Read_Acc_Number();

	Delete_Client2(vClients, Acc);

}


void Update_Client_()
{
	if (!CheckPremissionAcces(enPerm::ENPermUpdateClient))
	{
		AccesDeniedMessage();
		return;

	}

	cout << "----------------------------------------------\n" << "\t\tUpdate Screen\n"
		<< "----------------------------------------------\n";


	vector <stClient_Data> vClients = GetFile_Content(Clients_FileName);
	string Acc = Read_Acc_Number();


	Update_Client(vClients, Acc);


}

void Find_Client()
{
	if (!CheckPremissionAcces(enPerm::ENPermFindCLient))
	{
		AccesDeniedMessage();
		return;

	}

	cout << "----------------------------------------------\n" << "\t\tFind CLient Screen\n"
		<< "----------------------------------------------\n";


	string Acc = Read_Acc_Number();
	stClient_Data Cl;


	if (isMY_Client(Acc, Cl))
	{
		printClientData(Cl);
	}
	else
	{
		cout << "\n\tCLient is not found :( ";
	}



}

///<summary>
///End of Main Menu options from 1 - 5 


enum class enMenu
{
	showclientList = 1,
	AddNewClient = 2,
	DeleteClient = 3,
	ENPermUpdateClient = 4,
	FindClient = 5,
	enPermTransactions = 6,
	ManageUsers = 7,
	Logout = 8
};


enum enTransactions
{
	Deposit = 1,
	Withdraw = 2,
	TotalBalance = 3,
	MainMenu = 4
};


short ReadOrder()
{

	short i = 0;

	cout << "Please select one of the above : [1 to 8]";
	cin >> i;

	return i;

}

/// <summary>
/// Transaction Screen functions

double Get_Credit_Amount()
{
	float num;
	cout << "\nPlease enter deposit amount :";
	cin >> num;

	return num;

}


bool Preform_Deposit_By_Acc_num(double Deposit, string Acc, vector <stClient_Data>& stClients)
{
	char Answer = 'n';
	cout << "Are you sure u want to preform this transaction Y/y ";
	cin >> Answer;

	if (Answer == 'Y' || Answer == 'y')
	{

		for (stClient_Data& C : stClients)
		{
			if (C.account_number == Acc)
			{
				C.account_Balance = C.account_Balance + Deposit;
				cout << "\n\nDone successfully. New Account Blance : " << C.account_Balance << endl;
				break;

			}

		}


		SaveClientsDataToFile(Clients_FileName, stClients);
		stClients = GetFile_Content(Clients_FileName);

		return true;


	}


	return false;

}


double Withdraw_Aprove(stClient_Data& Cl)
{
	double Withdraw = 0;
	Withdraw = Get_Credit_Amount();

	if (Cl.account_Balance >= Withdraw) {

		Cl.account_Balance = Cl.account_Balance - Withdraw;
		return Cl.account_Balance;

	}
	else
	{
		cout << "Amount exceeds the balance, you can withdraw up to : \n"
			<< Cl.account_Balance;
		return Withdraw_Aprove(Cl);
	}


}


bool Preform_Withdraw_(string Acc, vector <stClient_Data>& stClients)
{
	char A = 'n';
	cout << "Are you sure u want to preform this transaction Y/y ";
	cin >> A;

	if (A == 'Y' || A == 'y')
	{

		for (stClient_Data& C : stClients)
		{
			if (C.account_number == Acc)
			{
				Withdraw_Aprove(C);
				break;

			}

		}


		SaveClientsDataToFile(Clients_FileName, stClients);
		stClients = GetFile_Content(Clients_FileName);


		return true;


	}



	return false;

}






void Deposit_Screen()
{
	cout << "----------------------------------------------\n" << "\t\tDeposit Screen\n"
		<< "----------------------------------------------\n";

	vector <stClient_Data> vClients = GetFile_Content(Clients_FileName);

	stClient_Data Client;
	string Acc = Read_Acc_Number();

	while (!isMY_Client(Acc, Client))
	{
		cout << "\nClient with [" << Acc << "] doesn't exists :( \n";
		Acc = Read_Acc_Number();

	}

	printClientData(Client);

	double Deposit = 0;
	Deposit = Get_Credit_Amount();

	Preform_Deposit_By_Acc_num(Deposit, Acc, vClients);


}

void Withdraw_Balance_Screen()
{

	cout << "----------------------------------------------\n" << "\t\tWithdraw Screen\n"
		<< "----------------------------------------------\n";

	vector <stClient_Data> vClients = GetFile_Content(Clients_FileName);
	stClient_Data Client;

	string Acc = Read_Acc_Number();

	while (!isMY_Client(Acc, Client))
	{
		cout << "\nClient with [" << Acc << "] doesn't exists :( \n";
		Acc = Read_Acc_Number();

	}

	printClientData(Client);


	Preform_Withdraw_(Acc, vClients);

}


void GetBackToMainMenu()
{

	cout << "\n\nPress any key to go back to main menu :) ";

	system("pause>0");
	Show_Menu();


}



short ReadTransactionOrder()
{

	short i = 0;

	cout << "Please select one of the above : [1 to 4]";
	cin >> i;

	return i;

}

void GetBack_to_TransactionScreen()
{

	cout << "\n\nPress any key to go back to Transaction menu screen :) ";

	system("pause>0");
	Transaction_Menu_Screen();
}

void print_Client_balance(stClient_Data Cl)
{
	cout << "| " << setw(20) << left << Cl.account_number;
	cout << "| " << setw(30) << left << Cl.Name;
	cout << "| " << setw(12) << left << Cl.account_Balance;

	cout << endl;
}


void Print_total_balance()
{

	vector <stClient_Data> Clients = GetFile_Content(Clients_FileName);

	cout << "---------------------------------------------------------------------------------------------------------------------\n";
	cout << setw(50) << "Total Balance" << endl;
	cout << "\n---------------------------------------------------------------------------------------------------------------------\n";
	cout << "---------------------------------------------------------------------------------------------------------------------\n\n";

	cout << "| " << setw(20) << left << "account_number";
	cout << "| " << setw(30) << left << "Name";
	cout << "| " << setw(12) << left << "account_Balance";

	cout << "\n---------------------------------------------------------------------------------------------------------------------\n";
	cout << "---------------------------------------------------------------------------------------------------------------------\n\n";

	double total = 0;

	for (stClient_Data C : Clients)
	{
		print_Client_balance(C);
		total += C.account_Balance;

	}

	cout << "\n\n---------------------------------------------------------------------------------------------------------------------\n";

	cout << "\n\n" << setw(30) << left << "Total balances " << setw(20) << left << total;

	cout << "\n\n---------------------------------------------------------------------------------------------------------------------\n";
	cout << "---------------------------------------------------------------------------------------------------------------------\n\n";



}



void Preform_Transaction_Option(enTransactions Option)
{
	switch (Option)
	{
	case enTransactions::Deposit:

		system("cls");
		Deposit_Screen();

		GetBack_to_TransactionScreen();
		break;
	case enTransactions::Withdraw:

		system("cls");
		Withdraw_Balance_Screen();

		GetBack_to_TransactionScreen();
		break;
	case enTransactions::TotalBalance:

		system("cls");
		Print_total_balance();

		GetBack_to_TransactionScreen();
		break;
	case enTransactions::MainMenu:

		Show_Menu();
		break;

	}
}


void Transaction_Menu_Screen()
{

	if (!CheckPremissionAcces(enPerm::enPermTransactions))
	{
		AccesDeniedMessage();
		return;

	}

	system("cls");

	cout << "====================================================================\n";
	cout << "\t\t\tTransactions Menu\n";
	cout << "====================================================================\n";

	cout << "\t[1] Deposit.\n"
		<< "\t[2] Withdraw.\n"
		<< "\t[3] Total Balance.\n"
		<< "\t[4] Main menu screen.\n";
	cout << "====================================================================\n";

	Preform_Transaction_Option((enTransactions)ReadTransactionOrder());

}




/// <summary>
/// MAIN menu options 

void Show_end_Screen()
{
	system("cls");
	cout << "======================================\n" <<
		"\tProgram ends :-) \n" << "======================================\n";

}

void AccesDeniedMessage() 
{
	cout << "\n------------------------------------\n";
	cout << "Access Denied, \nYou dont Have Permission To Do this, \nPlease Conact Your Admin.";
		cout << "\n------------------------------------\n";
}

bool CheckPremissionAcces(enPerm Perm) 
{
	if (CurrentUser.PremPIN == enPerm::All) 
	{
		return true;
	}
	if ((Perm & CurrentUser.PremPIN) == Perm) 
	{
		return true;
	}
	else
		return false;
}


void Preform_Option(enMenu Order)
{

	switch (Order) {

	case  enMenu::showclientList:

		system("cls");

		Print_Client_File_Content();
		GetBackToMainMenu();
		break;

	case  enMenu::AddNewClient:

		system("cls");

		Add_newClients();
		GetBackToMainMenu();
		break;;

	case enMenu::DeleteClient:

		system("cls");

		Delete_Clients();
		GetBackToMainMenu();
		break;

	case enMenu::ENPermUpdateClient:

		system("cls");

		Update_Client_();
		GetBackToMainMenu();
		break;

	case enMenu::FindClient:

		system("cls");

		Find_Client();
		GetBackToMainMenu();
		break;

	case enMenu::enPermTransactions:

		system("cls");

		Transaction_Menu_Screen();
		GetBackToMainMenu();
		break;


	case enMenu::ManageUsers:
		system("cls");
		ShowManageUsersMenue();
		GetBackToMainMenu();
		break;

	case enMenu::Logout:

		system("cls");
		//Show_end_Screen();
		Login();

		break;

	}

}





void Show_Menu()
{
	system("cls");

	cout << "====================================================================\n";
	cout << "\t\t\tMain Menu\n";
	cout << "====================================================================\n";

	cout << "\t[1] Show Client List.\n"
		<< "\t[2] Add New Client.\n"
		<< "\t[3] Delete Client.\n"
		<< "\t[4] Update Client Info.\n"
		<< "\t[5] Find Client.\n"
		<< "\t[6] Transaction Screen. \n"
		<< "\t[7] Manage Users. \n"
		<< "\t[8] Logout.\n";
	cout << "====================================================================\n";

	Preform_Option((enMenu)ReadOrder());



}



const string Users_FileName = "Users.txt";

enum enManageUsersOptions
{
	List = 1, Add = 2, Delete = 3, Update = 4, Find = 5, mainMenu = 6
};


short ReadPermissionsToSet()
{
	short premissions = 0;
	char Answer = 'n';

	cout << "\nDo you want to givr full access? y/n";
	cin >> Answer;
	/**/
	if (Answer == 'y' || Answer == 'Y') 
	{
		return -1;
	}

	cout << "\nDo you want to give acces to : \n";


	//
	cout << "\nShow CLient List? ";
	cin >> Answer;

	if (Answer == 'y' || Answer == 'Y') 
	{
		premissions += enPerm::ShowClientList;
	}

	//
	cout << "\nAdd New Client? ";
	cin >> Answer;

	if (Answer == 'y' || Answer == 'Y')
	{
		premissions += enPerm::ENPermAddNewCLient;
	}

	//
	cout << "\nDelete CLient?";
	cin >> Answer;

	if (Answer == 'y' || Answer == 'Y')
	{
		premissions += enPerm::ENPermDeleteCLient;
	}

	//
	cout << "\nUpdate Client?";
	cin >> Answer;

	if (Answer == 'y' || Answer == 'Y')
	{
		premissions += enPerm::ENPermUpdateClient;
	}
	
	//
	cout << "\nFind CLient?";
	cin >> Answer;

	if (Answer == 'y' || Answer == 'Y')
	{
		premissions += enPerm::ENPermFindCLient;
	}

	//
	cout << "\nTransactions?";
	cin >> Answer;

	if (Answer == 'y' || Answer == 'Y')
	{
		premissions += enPerm::enPermTransactions;
	}

	//
	cout << "\nManage Users?";
	cin >> Answer;

	if (Answer == 'y' || Answer == 'Y')
	{
		premissions += enPerm::ManageUsers;
	}

	return premissions;

}




stUser stReadUserData()
{
	stUser User;

	cout << "Please enter client data .\n";

	cout << "\nUser Name : ";
	//Usage of std::ws will extract all the whitesapce character?
	getline(cin >> ws, User.UserName);


	while (isMY_User(User.UserName,User))
	{

		cout << "the User name [" << User.UserName << "] already used please enter a new one :";

		//Usage of std::ws will extract all the whitesapce character?
		getline(cin >> ws, User.UserName);


	}

	cout << "\nPassword : ";
	getline(cin, User.Password);

	cout << "\nPremissions";
	User.PremPIN = ReadPermissionsToSet();


	return User;

}


string UserData_TO_line(stUser user, string delim = "\\\\")
{

	string str = "";

	str += user.UserName + delim;
	str += user.Password + delim;
	str += to_string(user.PremPIN);

	return str;
}

stUser UserLine_TO_data(string str)
{

	vector <string> Vstr = Split(str);

	stUser user;
	string data = "";

	user.UserName = Vstr[0];
	user.Password = Vstr[1];
	user.PremPIN = stoi(Vstr[2]);


	return user;

}


void printUserData(stUser user)
{

	cout << "\nUser data : \n" << "\n------------------------------";

	cout << "\nUser Name : " << user.UserName << endl;

	cout << "\nPassword : " << user.Password << endl;

	cout << "\nPremissions : " << user.PremPIN 
		<< "\n------------------------------\n" << endl;


}


void Add_Users_Data_TO_File(string line)
{
	fstream File;

	File.open(Users_FileName, ios::out | ios::app);
	if (File.is_open())
	{
		File << line << endl;
	}

	File.close();

}


void loadUsersData_TO_File(vector <string> vline)
{
	fstream File;

	File.open(Users_FileName, ios::out);

	if (File.is_open())
	{
		for (string line : vline)
		{
			File << line << endl;
		}

	}

	File.close();

}


vector <stUser> GetUserFile_Content(string file)
{
	vector <stUser> vUsers;
	fstream File;
	
	File.open(file, ios::in);

	
	

	if (File.is_open())
	{	
		
		stUser User;
		string line;


		while (getline(File, line))
		{

			User = UserLine_TO_data(line);
			vUsers.push_back(User);
		
		}
		
		
		File.close();
	}

	
	return vUsers;

}


void Add_newUsers()
{
	char Y = 'Y';

	do
	{
		system("cls");

		cout << "Enter the new Users : ";
		Add_Users_Data_TO_File(UserData_TO_line(stReadUserData()));


		cout << "Do you want to add a new User ? " << endl;
		cin >> Y;

	} while (Y == 'y' || Y == 'Y');


}


void Print_Users_Data(stUser user)
{

	cout << "| " << setw(20) << left << user.UserName;
	cout << "| " << setw(15) << left << user.Password;
	cout << "| " << setw(30) << left << user.PremPIN;


}


void Print_User_File_Content()
{

	vector <stUser> vUsers = GetUserFile_Content(Users_FileName);


	cout << "\t\t\tUsers Data (" << vUsers.size() << ")" << endl;
	cout << "\n\n---------------------------------------------------------------------------------------------------------------------\n";
	cout << "-----------------------------------------------------------------------------------------------------------------------\n\n";

	cout << "| " << setw(20) << left << "User name";
	cout << "| " << setw(15) << left << "Password";
	cout << "| " << setw(30) << left << "Premissions";

	cout << "\n---------------------------------------------------------------------------------------------------------------------\n";
	cout << "-----------------------------------------------------------------------------------------------------------------------\n\n";



	for (stUser u : vUsers)
	{
		Print_Users_Data(u);

		cout << endl;

	}


	cout << "\n\n ---------------------------------------------------------------------------------------------------------------------\n";
	cout << "-----------------------------------------------------------------------------------------------------------------------\n\n";


}


bool isMY_User(string AccNum, stUser& User)
{

	vector <stUser> vUsers = GetUserFile_Content(Users_FileName);

	for (stUser U : vUsers)
	{
		if (U.UserName == AccNum)
		{
			User = U;
			return true;

		}


	}

	return false;

}


bool MarkUserFor_Delete_ByAccNumber(string Acc, vector <stUser>& vUser)
{

	for (stUser& U : vUser)
	{
		if (U.UserName == Acc)
		{
			U.deleted = true;
			return true;
		}

	}


	return false;

}


vector <stUser> SaveUsersDataToFile(string fileName, vector <stUser> vUsers)
{

	fstream file;
	file.open(fileName, ios::out);//OverWrite


	string dataline;

	if (file.is_open())
	{
		for (stUser U  : vUsers)
		{
			if (U.deleted == false)
			{
				dataline = UserData_TO_line(U);
				file << dataline << endl;


			}

		}


		file.close();

	}


	return vUsers;

}


bool Delete_User2(vector <stUser>& vUser, string Acc)
{

	char A = 'n';
	stUser User;


	if (isMY_User(Acc, User))
	{
		printUserData(User);

		cout << "Are you sure you want to delete this User ?\n";
		cin >> A;

		if (A == 'Y' || A == 'y')
		{

			MarkUserFor_Delete_ByAccNumber(Acc,vUser);
			SaveUsersDataToFile(Users_FileName,vUser);//Account deleted in save process



			vUser = GetUserFile_Content(Users_FileName);//updated StUsers Vector 


			cout << "\n\nUser deleted succefully ";
			return true;


		}

	}
	else
	{

		cout << "\n\nUser is not found ";
		return false;

	}
	return false;

}


stUser Change_User_Data(string Acc)
{

	stUser user;

	cout << "Please enter user data .\n";

	cout << "\nUser Name : " << Acc << endl;
	user.UserName = Acc;


	//Usage of std::ws will extract all the whitesapce character?
	cout << "\nPassword : ";
	getline(cin >> ws, user.Password);

	cout << "\nPremisions ";
	user.PremPIN = ReadPermissionsToSet();

	return user;

}


bool Update_User(vector <stUser>& vUsers, string Acc)
{

	char A = 'n';
	stUser user;


	if (isMY_User(Acc, user))
	{
		printUserData(user);

		cout << "Are you sure you want to Update this User ?\n";
		cin >> A;

		if (A == 'Y' || A == 'y')
		{


			for (stUser& U : vUsers)
			{
				if (U.UserName == Acc)
				{
					U = Change_User_Data(Acc);//Use change data for update
					break;

				}

			}


			SaveUsersDataToFile(Users_FileName, vUsers);

			vUsers = GetUserFile_Content(Users_FileName);


			cout << "\n\nUser updated succefully ";
			return true;


		}

	}
	else
	{

		cout << "\n\nUser is not found ";
		return false;

	}

	return false;

}


void Delete_Users()
{

	cout << "----------------------------------------------\n" << "\t\tDelete Screen\n"
		<< "----------------------------------------------\n";


	vector <stUser> vUsers = GetUserFile_Content(Users_FileName);
	string Acc = Read_Acc_Number();

	Delete_User2(vUsers, Acc);

}


void Update_User()
{

	cout << "----------------------------------------------\n" << "\t\tUpdate User Screen\n"
		<< "----------------------------------------------\n";


	vector <stUser> vUsers = GetUserFile_Content(Users_FileName);
	string Acc = Read_Acc_Number();


	Update_User(vUsers, Acc);


}


void Find_User()
{

	cout << "----------------------------------------------\n" << "\t\tFind User Screen\n"
		<< "----------------------------------------------\n";


	string Acc = Read_Acc_Number();
	stUser U;


	if (isMY_User(Acc, U))
	{
		printUserData(U);
	}
	else
	{
		cout << "\n\tUSER is not found :( ";
	}



}


bool FindUserByUsernameAndPassword(string UserName, string password, stUser& user) 
{


	vector <stUser> vUsers = GetUserFile_Content(Users_FileName);


	for (stUser U : vUsers) 
	{

		if (U.UserName == UserName && U.Password == password) 
		{
			user = U;
			return true;

		}



	}
		
	return false;

}


bool LoadUserInfo(string UserName, string Password) 
{
	if (FindUserByUsernameAndPassword(UserName,Password,CurrentUser)) 
		return true;
	else
		return false;
}


void Login() 
{

	bool loginFalied = false;

	string UserName, Password;

	do
	{
		cout << "\n-----------------------------------------\n";
		cout << "\tLogin Screen";
		cout << "\n-----------------------------------------\n";

		if (loginFalied)
		{
			cout << "Invalid USerName/Password!!\n";
		}

		cout << "Enter Username : ";
		cin >> UserName;

		cout << "Enter Password : ";
		cin >> Password;
		loginFalied = !(LoadUserInfo(UserName,Password));


	} while(loginFalied);
	
	Show_Menu();



}



void Preform_User_Option(enManageUsersOptions Order) 
{
	switch (Order) 
	{
	case enManageUsersOptions::List:
		system("cls");
	
		Print_User_File_Content();
		system("pause>0");
		ShowManageUsersMenue();

		break;
	case enManageUsersOptions::Add:
		system("cls");

		Add_newUsers();
		system("pause>0");
		ShowManageUsersMenue();
		break;

	case enManageUsersOptions::Delete:
		system("cls");

		Delete_Users();
		system("pause>0");
		ShowManageUsersMenue();
		break;

	case enManageUsersOptions::Update:
		system("cls");

		Update_User();
		system("pause>0");
		ShowManageUsersMenue();
		break;

	case enManageUsersOptions::Find:
		system("cls");

		Find_User();
		system("pause>0");
		ShowManageUsersMenue();
		break;

	case enManageUsersOptions::mainMenu:
		
		system("cls");
		Show_Menu();

	}
}


short ReadUserOrder()
{

	short i = 0;

	cout << "Please select one of the above : [1 to 6]";
	cin >> i;

	return i;

}


void ShowManageUsersMenue() 
{

	if (!CheckPremissionAcces(enPerm::ManageUsers))
	{
		AccesDeniedMessage();
		return;

	}

	system("cls");

	cout << "====================================================================\n";
	cout << "\t\t\tManage users Menu\n";
	cout << "====================================================================\n";

	cout << "\t[1] List Users. \n"
		<< "\t[2] Add New User. \n"
		<< "\t[3] Delete User. \n"
		<< "\t[4] Update User. \n"
		<< "\t[5] Find User. \n"
		<< "\t[6] Main Menu. \n";
	cout << "====================================================================\n";


	Preform_User_Option((enManageUsersOptions)ReadUserOrder());

}


int main() 
{

	Login();

	return 0;

}