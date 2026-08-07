#include <string>
#include <iostream>
#include <cctype>
#include <vector>
#include <fstream>
#include <iomanip>

using namespace std;



const string Clients_FileName = "Clients.text";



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

stClient_Data stRead_ClientData()
{
	stClient_Data stClient;

	cout << "Please enter client data .\n";

	cout << "\nAccount number : ";
	//Usage of std::ws will extract all the whitesapce character 
	getline(cin >> ws, stClient.account_number);


	while (isMY_Client(stClient.account_number,stClient))
	{

		cout << "the Account number [" << stClient.account_number << "] already used please enter a new one :";
	
		//Usage of std::ws will extract all the whitesapce character 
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


void Print_File_Content( )
{

	vector <stClient_Data> Clients = GetFile_Content(Clients_FileName);


	cout << setw(50) << "Clients Data (" << Clients.size() << ")" << endl;
	cout << "\n\n ---------------------------------------------------------------------------------------------------------------------\n";
	cout << "-----------------------------------------------------------------------------------------------------------------------\n\n";

	cout << "| " << setw(20) << left << "account_number";
	cout << "| " << setw(15) << left << "pinCode";
	cout << "| " << setw(30) << left << "Name";
	cout << "| " << setw(12) << left << "phone";
	cout << "| " << setw(12) << left << "account_Balance";

	cout << "\n ---------------------------------------------------------------------------------------------------------------------\n";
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


	//Usage of std::ws will extract all the whitesapce character 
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

	cout << "----------------------------------------------\n" << "\t\tDelete Screen\n"
		<< "----------------------------------------------\n";


	vector <stClient_Data> vClients = GetFile_Content(Clients_FileName);
	string Acc = Read_Acc_Number();

	Delete_Client2(vClients, Acc);

}


void Update_Client_()
{

	cout << "----------------------------------------------\n" << "\t\tUpdate Screen\n"
		<< "----------------------------------------------\n";


	vector <stClient_Data> vClients = GetFile_Content(Clients_FileName);
	string Acc = Read_Acc_Number();


	Update_Client(vClients, Acc);


}

void Find_Client()
{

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




enum enMenu
{
	showclientList = 1,
	AddNewClient = 2,
	DeleteClient = 3,
	UpdateClient = 4,
	FindClient = 5,
	Transactions = 6,
	Exit = 7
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

	cout << "Please select one of the above : [1 to 7]";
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


bool Preform_Deposit_By_Acc_num(double Deposit, string Acc,vector <stClient_Data>& stClients)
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
				cout << "\n\nDone successfully. New Account Blance : " << C.account_Balance  << endl;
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


bool Preform_Withdraw_(string Acc ,vector <stClient_Data>& stClients)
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


	Preform_Withdraw_(Acc,vClients);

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
	cout << "| " << setw(20) << left << Cl.account_number ;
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

	double total =0;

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

void Preform_Option(enMenu Order)
{

	switch (Order) {

	case  enMenu::showclientList:

		system("cls");

		Print_File_Content();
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

	case enMenu::UpdateClient:

		system("cls");

		Update_Client_();
		GetBackToMainMenu();
		break;

	case enMenu::FindClient:

		system("cls");

		Find_Client();
		GetBackToMainMenu();
		break; 
		
	case enMenu::Transactions:

		system("cls");

		Transaction_Menu_Screen();
		break;



	case enMenu::Exit:

		Show_end_Screen();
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
		<< "\t[7] Exit.\n";
	cout << "====================================================================\n";

	Preform_Option((enMenu)ReadOrder());

	

}





int main()
{
	Show_Menu();

	return 0;


}







