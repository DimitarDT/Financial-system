#include <iostream>
#include <fstream>
#include <cstring>
#include <stdlib.h>
#include <iomanip>
using namespace std;

const unsigned int MAX_DEPOSITORS = 50;
const unsigned int MAX_MENU_OPTIONS = 14;

struct deposits {
	char currency[5] = "";
	unsigned int amount = 0;
	unsigned int depositYear = 0;
};
struct depositor {
	char balNum[13] = "";
	char name[51] = "";
	deposits dep[3];
	unsigned int numDep = 1;
	unsigned int accountYear = 0;
};

void menu();
void submenu(depositor[], int);
void newDepositor(depositor[], int&);
void addListOfDepositors(depositor[], int&);
void printAll(depositor[], int);
void outBGN(depositor[], int);
void getMaxEuro(depositor[], int);
void sort(depositor[], int);
void binaryOutput(depositor[], int);
void binaryInput(depositor[], int&);
void sortYear(depositor[], int);
void sortDepsByDepositCount(depositor[], int);
void addNewDeposit(depositor[], int);
void withdrawal(depositor[], int);
void removeDepositor(depositor[], int&);
void readFromFile(depositor[], int&);
void saveToFile(depositor[], int);

int main()
{
	menu();
	return 0;
}
//prints the menu, gets the choice input and redirects to functions
void menu() {
	depositor deps[MAX_DEPOSITORS];
	int arrCount = 0;
	unsigned int choice = 0;

	do {
		cout << setw(26) << setfill('=') << "MENU" << setw(22) << '=' << setfill(' ') << endl << right
			<< "1" << setw(48) << "Add new depositor with one deposit.\n"
			<< "2" << setw(48) << "Add a list of depositors with one deposit.\n"
			<< "3" << setw(48) << "Output all depositors.\n"
			<< "4" << setw(48) << "Output all depositors with a BGN deposit.\n"
			<< "5" << setw(47) << "Get the depositor with the greatest amount\n"
			<< setw(49) << "of euro.\n"
			<< "6" << setw(47) << "Sort depositors by balance number without\n"
			<< setw(49) << "displaying them on the screen.\n"
			<< "7" << setw(48) << "Export depositors to binary file.\n"
			<< "8" << setw(48) << "Import depositors from binary file.\n"
			<< "9" << setw(48) << "Deposit inquiries - sorting.\n"
			<< "10" << setw(47) << "Add new deposit to depositor.\n"
			<< "11" << setw(47) << "Withdraw money.\n"
			<< "12" << setw(47) << "Withdraw all money and close down account.\n"
			<< "13" << setw(47) << "Read depositors from file.\n"
			<< "14" << setw(47) << "Save data to text file and exit.\n";
		cout << setw(48) << setfill('=') << '=' << endl << endl;

		cout << "Choose action: ";
		cin >> choice;
		cout << endl;
		while (choice < 1 || choice > MAX_MENU_OPTIONS)
		{
			cout << "Invalid value, please try again: ";
			cin >> choice;
		}
		cin.ignore();

		switch (choice)
		{
		case 1:
			if (arrCount < MAX_DEPOSITORS)
				newDepositor(deps, arrCount);
			else
				cout << "Sorry, you have reached the maximum amount of depositors! There can't be more than " << MAX_DEPOSITORS << " depositors.\n\n";
			break;
		case 2:
			addListOfDepositors(deps, arrCount);
			break;
		case 3:
			if (arrCount > 0)
				printAll(deps, arrCount);
			else
				cout << "There are no depositors available.\n\n";
			break;
		case 4:
			if (arrCount > 0)
				outBGN(deps, arrCount);
			else
				cout << "There are no depositors available.\n\n";
			break;
		case 5:
			if (arrCount > 0)
				getMaxEuro(deps, arrCount);
			else
				cout << "There are no depositors available.\n\n";
			break;
		case 6:
			if (arrCount > 0)
				sort(deps, arrCount);
			else
				cout << "There are no depositors at the moment.\n\n";
			break;
		case 7:
			binaryOutput(deps, arrCount);
			break;
		case 8:
			binaryInput(deps, arrCount);
			break;
		case 9:
			if (arrCount > 0)
				submenu(deps, arrCount);
			else
				cout << "There are no depositors at the moment.\n\n";
			break;
		case 10:
			if (arrCount > 0)
				addNewDeposit(deps, arrCount);
			else
				cout << "There aren't any depositors available.\n\n";
			break;
		case 11:
			if (arrCount > 0)
				withdrawal(deps, arrCount);
			else
				cout << "There aren't any depositors available.\n\n";
			break;
		case 12:
			if (arrCount > 0)
				removeDepositor(deps, arrCount);
			else
				cout << "There aren't any depositors available.\n\n";
			break;
		case 13:
			readFromFile(deps, arrCount);
			break;
		case 14:
			saveToFile(deps, arrCount);
			cout << "Goodbye!";
			break;
		}
	} while (choice != MAX_MENU_OPTIONS);
}
//prints a small submenu that has two options, takes choice input and redirects to functions
void submenu(depositor depos[], int usedArr)
{
	unsigned int action = 0;
	cout << "9 - Deposit inquiries - sorting.\n"
		<< "	9.1 - Sort depositors from specific year.\n"
		<< "	9.2 - Sort depositors, who have only one deposit, by amount of that deposit.\n\n"
		<< "Choose action: ";
	cin >> action;
	cout << endl;
	while (action < 1 || action > 2)
	{
		cout << "Invalid value, please choose between 1 and 2: ";
		cin >> action;
	}
	cin.ignore();
	if (action == 1)
		sortYear(depos, usedArr);
	else
		sortDepsByDepositCount(depos, usedArr);
}
//adds new depositor to array and increments the counter(usedArr), also the function validates the data
void newDepositor(depositor depos[], int& usedArr)
{
	cout << "Balance number: ";
	cin.getline(depos[usedArr].balNum, 13);
	while (cin.fail())
	{
		cin.clear();
		cin.ignore(1000, '\n');
		cout << "Number is too long, please try again: ";
		cin.getline(depos[usedArr].balNum, 13);
	}
	cout << "Name: ";
	cin.getline(depos[usedArr].name, 51);
	while (cin.fail())
	{
		cin.clear();
		cin.ignore(1000, '\n');
		cout << "Name is too long, please try again: ";
		cin.getline(depos[usedArr].name, 51);
	}
	cout << "Year of account opening: ";
	cin >> depos[usedArr].accountYear;
	while (depos[usedArr].accountYear < 1970 || depos[usedArr].accountYear > 2023)
	{
		cout << "Only years between 1970 and 2023 are valid, please try again!\n";
		cin >> depos[usedArr].accountYear;
	}
	cout << "Amount: ";
	cin >> depos[usedArr].dep[0].amount;
	while (depos[usedArr].dep[0].amount < 500)
	{
		cout << "Deposits can only be created with values that are greater than 500, please try again!\n";
		cin >> depos[usedArr].dep[0].amount;
	}
	cin.ignore();
	cout << "Choose deposit currency: ";
	cin.getline(depos[usedArr].dep[0].currency, 5);
	while (cin.fail())
	{
		cin.clear();
		cin.ignore(1000, '\n');
		cout << "Entered currency is not available, please try again: ";
		cin.getline(depos[usedArr].dep[0].currency, 13);
	}
	for (int i = 0; i < strlen(depos[usedArr].dep[0].currency); i++)
		depos[usedArr].dep[0].currency[i] = toupper(depos[usedArr].dep[0].currency[i]);
	while (strcmp(depos[usedArr].dep[0].currency, "BGN") && strcmp(depos[usedArr].dep[0].currency, "USD") && strcmp(depos[usedArr].dep[0].currency, "EURO"))
	{
		cout << "Entered currency is not available, please try again.\n";
		cin.getline(depos[usedArr].dep[0].currency, 5);
		for (int i = 0; i < strlen(depos[usedArr].dep[0].currency); i++)
			depos[usedArr].dep[0].currency[i] = toupper(depos[usedArr].dep[0].currency[i]);
	}
	cout << "Year of deposit creation: ";
	cin >> depos[usedArr].dep[0].depositYear;
	while (depos[usedArr].dep[0].depositYear < 1970 || depos[usedArr].dep[0].depositYear > 2023)
	{
		cout << "Only years between 1970 and 2023 are valid, please try again!\n";
		cin >> depos[usedArr].dep[0].depositYear;
	}
	cin.ignore();
	cout << endl;
	usedArr++;
	cout << "Depositor has been added.\n\n";
}
//calls the newDepositor() function as many times as the user inputs
void addListOfDepositors(depositor depos[], int& usedArr)
{
	unsigned int n = 0;
	cout << "How many depositors do you want to add: ";
	cin >> n;
	while (n < 1)
	{
		cout << "Please enter a valid value: ";
		cin >> n;
	}
	cout << endl;
	cin.ignore();
	if (usedArr + n <= MAX_DEPOSITORS)
	{
		for (unsigned int i = 0; i < n; i++)
		{
			newDepositor(depos, usedArr);
		}
	}
	else
		cout << "You are trying to add more than the maximum amount of depositors allowed! There can't be more than " << MAX_DEPOSITORS << " depositors.\n\n\n";
}
//prints the whole array
void printAll(depositor depos[], int usedArr)
{
	for (int i = 0; i < usedArr; i++)
	{
		cout << "Balance number: " << depos[i].balNum << endl;
		cout << "Name: " << depos[i].name << endl;
		cout << "Year of account opening: " << depos[i].accountYear << endl;
		for (unsigned int k = 0; k < depos[i].numDep; k++)
		{
			cout << "Amount: " << depos[i].dep[k].amount << endl;
			cout << "Currency: " << depos[i].dep[k].currency << endl;
			cout << "Year of deposit creation: " << depos[i].dep[k].depositYear << endl;
		}
		cout << endl << endl;
	}
}
//prints only depositors with a BGN deposit
void outBGN(depositor depos[], int usedArr)
{
	unsigned int bgnNum = 0;
	depositor bgn[MAX_DEPOSITORS];
	for (int i = 0; i < usedArr; i++)
	{
		for (unsigned int k = 0; k < depos[i].numDep; k++)
		{
			if (!strcmp(depos[i].dep[k].currency, "BGN"))
			{
				bgn[bgnNum++] = depos[i];
				break;
			}
		}
	}
	printAll(bgn, bgnNum);
}
//looks through the whole array to find the largest amount of EURO and then prints the depositor 
// with that deposit(also checks if there are any depositors with EURO deposits at all)
void getMaxEuro(depositor depos[], int usedArr)
{
	unsigned int maxNumber = 0;
	unsigned int maxDep = 0;
	for (int i = 0; i < usedArr; i++)
	{
		for (unsigned int k = 0; k < depos[i].numDep; k++)
		{
			if (!strcmp(depos[i].dep[k].currency, "EURO"))
			{
				if (maxNumber < depos[i].dep[k].amount)
				{
					maxNumber = depos[i].dep[k].amount;
					maxDep = i;
				}
				break;
			}
		}
	}
	if (maxNumber > 0)
	{
		cout << "Depositor with greatest euro deposit:\n";
		cout << "Balance number: " << depos[maxDep].balNum << endl;
		cout << "Name: " << depos[maxDep].name << endl;
		cout << "Year of account opening: " << depos[maxDep].accountYear << endl;
		for (unsigned int i = 0; i < depos[maxDep].numDep; i++)
		{
			cout << "Amount:" << depos[maxDep].dep[i].amount << endl;
			cout << "Year of deposit creation:" << depos[maxDep].dep[i].depositYear << endl;
			cout << "Currency:" << depos[maxDep].dep[i].currency << endl;
		}
		cout << endl << endl;
	}
	else cout << "There are no depositors with euro deposits.\n\n";
}
//this is a typical bubble sort, sorts by balNum(depositor id)
void sort(depositor depos[], int usedArr)
{
	depositor temp;
	bool flag = true;
	for (int k = usedArr; k > 1; k--)
	{
		if (flag == false) break;
		else flag = false;

		for (int i = 0; i < k - 1; i++)
		{
			if (atoll(depos[i].balNum) > atoll(depos[i + 1].balNum))
			{
				temp = depos[i];
				depos[i] = depos[i + 1];
				depos[i + 1] = temp;
				flag = true;
			}
		}
	}
	cout << "Depositors have been sorted!\n\n";
}
//exports contents to binary file. Checks if the depositors that will be saved to the file 
//will exceed the max depositors allowed
void binaryOutput(depositor depos[], int usedArr)
{
	fstream fp;
	fp.open("binary-file.dat", ios::out | ios::binary | ios::app);
	if (fp.fail()) {
		cout << endl << endl << "Error, couldn't open file.";
		exit(1);
	}
	fp.seekg(0l, ios::end);
	long long pos = fp.tellg();
	if ((pos / sizeof(depositor)) + usedArr <= MAX_DEPOSITORS)
	{
		fp.write((char*)depos, usedArr * sizeof(depositor));
		cout << "Saved!\n\n";
	}
	else cout << "The depositors you are trying to save are exceeding the file limit!\n\n";
	fp.close();
}
//imports depositors from outside binary file. Also checks if the limit is being exceeded
void binaryInput(depositor depos[], int& usedArr)
{
	fstream fp;
	fp.open("binary-file.dat", ios::in | ios::binary);
	if (fp.fail()) {
		cout << endl << endl << "Error, couldn't open file.";
		exit(1);
	}

	fp.seekg(0l, ios::end);
	long long pos = fp.tellg();
	
	if ((pos / sizeof(depositor)) + usedArr <= MAX_DEPOSITORS)
	{
		fp.read((char*)&depos[usedArr], pos);
		usedArr += (pos / sizeof(depositor));
		cout << "Depositors have been added!\n\n";
	}
	else cout << "The depositors you are trying to add are exceeding the limit!\n\n";
	fp.close();
}
//this is just a bubble sort but with different parameters(array of depositors with specific year and counter of that array)
void sortYear(depositor depos[], int usedArr)
{
	cout << "Enter desired year of account creation: ";
	unsigned int year;
	cin >> year;
	while (year < 1970 || year > 2023)
	{
		cout << "Only years between 1970 and 2023 are valid, please try again!\n";
		cin >> year;
	}
	cin.ignore();
	unsigned int countYear = 0;
	depositor deposYear[MAX_DEPOSITORS];
	for (int i = 0; i < usedArr; i++)
	{
		if (depos[i].accountYear == year)
		{
			deposYear[countYear++] = depos[i];
		}
	}
	if (countYear > 0)
	{
		sort(deposYear, countYear);
		printAll(deposYear, countYear);
	}
	else cout << "No depositor matches that year.\n\n";
}
//all depositors with one deposit are copied to a new array and sorted by amount with bubble sort
void sortDepsByDepositCount(depositor depos[], int usedArr)
{
	unsigned int countDeps = 0;
	depositor deposDeps[MAX_DEPOSITORS];
	for (int i = 0; i < usedArr; i++)
	{
		if (depos[i].numDep == 1)
		{
			deposDeps[countDeps++] = depos[i];
		}
	}
	depositor temp;
	bool flag = true;
	for (int k = countDeps; k > 1; k--)
	{
		if (flag == false) break;
		else flag = false;

		for (int i = 0; i < k - 1; i++)
		{
			if (deposDeps[i].dep[0].amount > deposDeps[i + 1].dep[0].amount)
			{
				temp = deposDeps[i];
				deposDeps[i] = deposDeps[i + 1];
				deposDeps[i + 1] = temp;
				flag = true;
			}
		}
	}
	printAll(deposDeps, countDeps);
	cout << "Depositors have been sorted!\n\n";
}
//adds new deposit to depositor. Searches the main array for a depositor that matches the id. If the function 
//finds one, then it gets the wanted currency from the user. The switch checks the previous deposits
//of that depositor for that currency and if it finds a match it doesn't create the new deposit
void addNewDeposit(depositor depos[], int usedArr)
{
	cout << "Enter balance number of depositor: ";
	char balance_number[13];
	cin.getline(balance_number, 13);
	for (int i = 0; i < usedArr; i++)
	{
		if (!strcmp(depos[i].balNum, balance_number))
		{
			cout << "What currency do you want your new deposit to be: ";
			char tempcurrency[5];
			cin.getline(tempcurrency, 5);
			for (int i = 0; i < strlen(tempcurrency); i++)
				tempcurrency[i] = toupper(tempcurrency[i]);
			while (strcmp(tempcurrency, "BGN") && strcmp(tempcurrency, "USD") && strcmp(tempcurrency, "EURO"))
			{
				cout << "Entered currency is not available, please try again.\n";
				strcpy_s(tempcurrency, "");
				cin.getline(tempcurrency, 5);
				for (int i = 0; i < strlen(tempcurrency); i++)
					tempcurrency[i] = toupper(tempcurrency[i]);
			}

			switch (depos[i].numDep)
			{
			case 1:
				if (strcmp(tempcurrency, depos[i].dep[0].currency))
				{
					strcpy_s(depos[i].dep[depos[i].numDep].currency, tempcurrency);
					cout << "Amount: ";
					cin >> depos[i].dep[depos[i].numDep].amount;
					while (depos[i].dep[depos[i].numDep].amount < 500)
					{
						cout << "Deposits can only be created with values that are greater than 500, please try again!\n";
						cin >> depos[i].dep[depos[i].numDep].amount;
					}
					cout << "Year of deposit creation: ";
					cin >> depos[i].dep[depos[i].numDep].depositYear;
					while (depos[i].dep[depos[i].numDep].depositYear < 1970 || depos[i].dep[depos[i].numDep].depositYear > 2023)
					{
						cout << "Only years between 1970 and 2023 are valid, please try again!\n";
						cin >> depos[i].dep[depos[i].numDep].depositYear;
					}
					cin.ignore();
					cout << endl;
					depos[i].numDep++;
				}
				else
					cout << "There already is a deposit with this currency!\n\n";
				break;
			case 2:
				if (strcmp(tempcurrency, depos[i].dep[0].currency) && strcmp(tempcurrency, depos[i].dep[1].currency))
				{
					strcpy_s(depos[i].dep[depos[i].numDep].currency, tempcurrency);
					cout << "Amount: ";
					cin >> depos[i].dep[depos[i].numDep].amount;
					while (depos[i].dep[depos[i].numDep].amount < 500)
					{
						cout << "Deposits can only be created with values that are greater than 500, please try again!\n";
						cin >> depos[i].dep[depos[i].numDep].amount;
					}
					cout << "Year of deposit creation: ";
					cin >> depos[i].dep[depos[i].numDep].depositYear;
					while (depos[i].dep[depos[i].numDep].depositYear < 1970 || depos[i].dep[depos[i].numDep].depositYear > 2023)
					{
						cout << "Only years between 1970 and 2023 are valid, please try again!\n";
						cin >> depos[i].dep[depos[i].numDep].depositYear;
					}
					cin.ignore();
					cout << endl;
					depos[i].numDep++;
				}
				cout << "There already is a deposit with this currency!\n\n";
				break;
			case 3:
				cout << "Sorry, there can be a maximum of three deposits per person!\n\n";
				break;
			}
			break;
		}
		else if (i == usedArr - 1) cout << "\nThere doesn't exist a depositor with this balance number.\n\n";
	}
}
//gets id from user and looks for match in array. If it finds a match the function prints the available
//deposits and lets the user choose from which one to withdraw money.
void withdrawal(depositor depos[], int usedArr)
{
	cout << "Enter balance number of depositor: ";
	char balance_number[13];
	cin.getline(balance_number, 13);
	for (int i = 0; i < usedArr; i++)
	{
		if (!strcmp(depos[i].balNum, balance_number))
		{
			cout << "Available deposits:\n";
			for (unsigned int k = 0; k < depos[i].numDep; k++)
			{
				cout << k + 1 << ".\n";
				cout << "Amount:" << endl;
				cout << depos[i].dep[k].amount << endl;
				cout << "Year of deposit creation:" << endl;
				cout << depos[i].dep[k].depositYear << endl;
				cout << "Currency:" << endl;
				cout << depos[i].dep[k].currency << endl;
			}
			cout << endl << "Which deposit would you like to withdraw from: ";
			unsigned int deN = 0;
			cin >> deN;
			while (deN < 1 || deN > depos[i].numDep)
			{
				cout << "This deposit is not available, please try again.\n\n";
				cin >> deN;
			}
			cout << "What amount do would you like to withdraw?\n";
			unsigned int am = 0;
			cin >> am;
			while (am < 1 || am > depos[i].dep[deN - 1].amount)
			{
				cout << "You have entered an invalid amount, try again.\n";
				cin >> am;
			}
			depos[i].dep[deN - 1].amount -= am;
			cout << "Money withdraw is complete! Amount remaining: " << depos[i].dep[deN - 1].amount << endl << endl;
			break;
		}
		else if (i == usedArr - 1) cout << "\n\nThere doesn't exist a depositor with this balance number.\n\n";
	}
}
//gets id from user and looks for match in array. To remove the depositor the function resets all of his properties
//the removed depositor leaves a gap that could hinder later operations, so the array is rearranged
//also the counter is decremented
void removeDepositor(depositor depos[], int& usedArr)
{
	cout << "Enter balance number of depositor: ";
	char balance_number[13];
	cin.getline(balance_number, 13);
	for (int i = 0; i < usedArr; i++)
	{
		if (!strcmp(depos[i].balNum, balance_number))
		{
			strcpy_s(depos[i].balNum, "");
			strcpy_s(depos[i].name, "");
			depos[i].accountYear = 0;
			cout << "Withdrawing finances: \n";
			for (unsigned int k = 0; k < depos[i].numDep; k++)
			{
				cout << depos[i].dep[k].amount << depos[i].dep[k].currency << endl;
				depos[i].dep[k].amount = 0;
				depos[i].dep[k].depositYear = 0;
				strcpy_s(depos[i].dep[k].currency, "");
			}
			cout << "\nMoney withdraw is complete! Account has been closed down." << endl << endl;
			usedArr--;
			for (int k = i; k < usedArr; k++)
			{
				depos[k] = depos[k + 1];
			}
			break;
		}
		else if (i == usedArr - 1) cout << "\n\nThere doesn't exist a depositor with this balance number.\n\n";
	}
}
//this is a bonus function i used to make testing easier. It reads depositors from an outside text file
void readFromFile(depositor depos[], int& usedArr)
{
	fstream fp;
	fp.open("text-file.dat", ios::in);
	if (fp.fail())
	{
		cout << "Error, couldn't open file.";
		exit(1);
	}
	if (!fp.eof())
	{
		cout << "Depositors from file are added!\n\n";
	}
	while (!fp.eof())
	{
		if (usedArr < MAX_DEPOSITORS)
		{
			fp.getline(depos[usedArr].balNum, 13);
			fp.getline(depos[usedArr].name, 51);
			fp >> depos[usedArr].accountYear;
			fp >> depos[usedArr].numDep;
			for (unsigned int k = 0; k < depos[usedArr].numDep; k++)
			{
				fp >> depos[usedArr].dep[k].depositYear;
				fp.ignore();
				fp.getline(depos[usedArr].dep[k].currency, 5);
				fp >> depos[usedArr].dep[k].amount;
				fp.ignore();
			}
			fp.ignore();
			usedArr++;
		}
		else
		{
			cout << "The maximum amount of depositors has been reached!\n\n";
			break;
		}
	}
	fp.close();
}
//saves depositors to text file. This function usually leaves two empty lines at the end of the file 
//that break the reading function.
//the two ifs check if the last depositor in the array is being saved so that the lines aren't added at the end
void saveToFile(depositor depos[], int usedArr)
{
	fstream fp;
	fp.open("text-file.dat", ios::out);
	if (fp.fail())
	{
		cout << "Error, couldn't open file.";
		exit(1);
	}
	for (int i = 0; i < usedArr; i++)
	{
		fp << depos[i].balNum << endl;
		fp << depos[i].name << endl;
		fp << depos[i].accountYear << endl;
		fp << depos[i].numDep << endl;
		for (unsigned int k = 0; k < depos[i].numDep; k++)
		{
			fp << depos[i].dep[k].depositYear << endl;
			fp << depos[i].dep[k].currency << endl;
			fp << depos[i].dep[k].amount;
			if (!(i == usedArr - 1))
				fp << endl;
		}
		if (!(i == usedArr - 1))
			fp << endl;
	}
	fp.close();
	cout << "Depositors have been saved to file!\n";
}