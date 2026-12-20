
#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <iomanip>
using namespace std;

const string ClientsFile = "ClientRecords.txt";

enum enMenuOptions {
    QuickWithdraw = 1, NormalWithdraw = 2, Deposit = 3, SendMoney = 4,
    CheckBalance = 5, ChangePinCode = 6, Logout = 7
};


struct stClient
{
    string AccountNumber;
    short PinCode = 0;
    string ClientName;
    string PhoneNumber;
    double AccountBalance = 0.0;
};



int CurrentIndex;

double ValidateCin(string Message);

void ClearScreen();

short ReadMenuOptions(short From, short To)
{
    short Number = 0;
    do
    {
        Number = (short)ValidateCin("Choose what do you want to do? [" + to_string(From) + " - " + to_string(To) + "] ? ");

    } while (Number < From || Number > To);



    return Number;
}

double ReadAmount(string Message)
{
    double AmountBalance = 0.0;
    do
    {
        AmountBalance = ValidateCin(Message);

    } while (AmountBalance <= 0);

    return AmountBalance;
}

double ValidateCin(string Message)
{
    double Number = 0;
    cout << Message;
    cin >> Number;
    while (cin.fail())
    {
        cin.clear();
        cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        cout << "\nInvalid input! " + Message;
        cin >> Number;
    }
    return Number;
}



vector<string> SplitString(string& String, string delimt)
{
    vector<string> vString;
    string Word = "";
    short pos = 0;

    while ((pos = String.find(delimt)) != string::npos)
    {
        Word = String.substr(0, pos);

        if (Word != "")
            vString.push_back(Word);

        String.erase(0, pos + delimt.length());
    }

    if (String != "")
        vString.push_back(String);

    return vString;

}



string ConvertRecordToLine(stClient& Record, string Delimt)
{
    string ClientRecord = "";
    ClientRecord = Record.AccountNumber + Delimt;
    ClientRecord += to_string(Record.PinCode) + Delimt;
    ClientRecord += Record.ClientName + Delimt;
    ClientRecord += Record.PhoneNumber + Delimt;
    ClientRecord += to_string(Record.AccountBalance);
    return ClientRecord;
}

string ReadAccountNumber()
{
    string AccountNumber;
    cout << "Please enter account number: ";
    cin >> AccountNumber;
    return AccountNumber;
}

short ReadPinCode()
{
    return (short)ReadAmount("Please enter PinCode: ");
    
}


int FindClientByAccountNumber(string AccountNumber, vector<stClient>& vClients)
{
    for (int i = 0; i < vClients.size(); i++)
    {
        if (vClients[i].AccountNumber == AccountNumber)
            return i;
    }
    return -1;
}


bool FindClientByAccountNumberAndPinCode(string AccountNumber, short Pincode,
    vector<stClient>& vClients)
{
    int Index = FindClientByAccountNumber(AccountNumber, vClients);

    if (Index == -1)
        return false;

    else
    {
        if ((vClients[Index].AccountNumber == AccountNumber) && (vClients[Index].PinCode == Pincode))
        {
            CurrentIndex = Index;
            return true;
        }
        return false;
    }

   
}


void SaveClientsDataToFile(string FileName, vector<stClient>& ClientRecords)
{
    fstream File;
    File.open(FileName, ios::out);
    string DataLine;
    if (File.is_open())
    {
        for (stClient& Client : ClientRecords)
        {
            DataLine = ConvertRecordToLine(Client, "#//#");
            File << DataLine << endl;
        }
        File.close();
    }
}

void ClearScreen()
{
    system("cls");
}

stClient ConvertLineToRecord(string& Record, string Delimt)
{
    vector<string>vRecords = SplitString(Record, Delimt);
    stClient ClientRecord;
    ClientRecord.AccountNumber = vRecords[0];
    ClientRecord.PinCode = stoi(vRecords[1]);
    ClientRecord.ClientName = vRecords[2];
    ClientRecord.PhoneNumber = vRecords[3];
    ClientRecord.AccountBalance = stod(vRecords[4]);

    return ClientRecord;

}



vector<stClient> LoadClientsDataFromFile(string FileName)
{
    vector<stClient> vClients;
    fstream File;
    File.open(FileName, ios::in);
    if (File.is_open())
    {
        string Line;
        stClient ClientRecord;
        while (getline(File, Line))
        {
            ClientRecord = ConvertLineToRecord(Line, "#//#");
            vClients.push_back(ClientRecord);
        }
        File.close();
    }

    return vClients;

}


void DrawLine()
{
    cout << "\n_______________________________________________________";
    cout << "___________________________________________________________\n" << endl;
}

void AmountExceedsMessage()
{
    cout << "The amount exceeds your balance, make another choice.\n";
}


void DepositScreen()
{
    cout << "\n----------------------------------------\n";
    cout << "\tDeposit Screen\n";
    cout << "\n----------------------------------------\n";
}


void WithDrawScreen()
{
    cout << "\n----------------------------------------\n";
    cout << "\tNormal WithDraw Screen\n";
    cout << "\n----------------------------------------\n";
}



void SendMoneyScreen()
{
    cout << "\n----------------------------------------\n";
    cout << "\tSend Money Screen\n";
    cout << "\n----------------------------------------\n";
}



void CheckBalanceScreen()
{
    cout << "\n----------------------------------------\n";
    cout << "\tCheck Balance Screen\n";
    cout << "\n----------------------------------------\n";
}


void ChangePinCodeScreen()
{
    cout << "\n----------------------------------------\n";
    cout << "\tChange PinCode Screen\n";
    cout << "\n----------------------------------------\n";
}

bool CheckPinCode(short PinCodeNumber, vector<stClient>& vClients)
{
    return PinCodeNumber == vClients[CurrentIndex].PinCode;
}

void AccountLocked()
{
    ClearScreen();
    system("color 4F");
    cout << "\n\n\t\tYour Acccount is Blocked.\n";
    cout << "\t\tYou've reached the maximum number of tries.\n";
    cout << "\t\tPlease Contact Support.\n";
    cout << "\a" << endl;
}


void ChangePinCodeNumber(vector<stClient>& vCleints)
{
    ClearScreen();
    ChangePinCodeScreen();
    short PinCode = ReadPinCode();
    short PinCodeTryCounter = 0;

    char Answer = 'N';

    while (!CheckPinCode(PinCode, vCleints))
    {
        PinCodeTryCounter++;
        if (PinCodeTryCounter == 5)
        {
            AccountLocked();
            return;
        }
        
        cout << "You Entered Invalid PinCode, please try again.\n";
        PinCode = ReadPinCode();
       

    }
    cout << "New PinCode: \n";
    PinCode = ReadPinCode();

    cout << "\n\nAre you sure you want to change PinCode? Y/N? ";
    cin >> Answer;

    if (toupper(Answer) == 'Y')
    {
        vCleints[CurrentIndex].PinCode = PinCode;
        cout << "\nPincode Changed Successfully.\n";
        SaveClientsDataToFile(ClientsFile, vCleints);
    }

    else
        cout << "\nPincode wasn't change!\n";
}


void ShowBalance(vector<stClient>& vClients)
{
    ClearScreen();
    CheckBalanceScreen();
    
    cout << "Your Balance is: " << vClients[CurrentIndex].AccountBalance << endl;
}

bool CheckBalanceExceeds(double Balance, vector<stClient>& vClients)
{
    return Balance > vClients[CurrentIndex].AccountBalance;
}


void SendMoneyToClient(vector<stClient>& vClients)
{
    ClearScreen();
    SendMoneyScreen();
    string AccountNumber = ReadAccountNumber();
    int ClientIndex = FindClientByAccountNumber(AccountNumber, vClients);

    if ((ClientIndex == -1) || (ClientIndex == CurrentIndex))
    {
        cout << "Invalid AccountNumber!\n";
        return;
    }

    char Answer = 'N';
    double Amount = ReadAmount("Please enter an amount to send: ");

    if (CheckBalanceExceeds(Amount,vClients))
    {
        AmountExceedsMessage();
        return;
    }

    cout << "\n\nAre you sure you want to perform this transaction? Y/N? ";
    cin >> Answer;
    if (toupper(Answer) == 'Y')
    {
        vClients[ClientIndex].AccountBalance += Amount;
        vClients[CurrentIndex].AccountBalance -= Amount;
        cout << "\nMoney Sent Successfully.\n";
        SaveClientsDataToFile(ClientsFile, vClients);
       
    }

    else
        cout << "\nTransaction Canceled.\n";
}


void DepositAccount(vector<stClient>&vClients)
{
    ClearScreen();
    DepositScreen();

    double Amount = ReadAmount("Please enter an amount to deposit: ");
    char Answer = 'N';
    cout << "\n\nAre you sure you want to perform this transaction? Y/N? ";
    cin >> Answer;

    if (toupper(Answer) == 'Y')
    {
        vClients[CurrentIndex].AccountBalance += Amount;
        cout << "\nDone Successfully.\n";
        SaveClientsDataToFile(ClientsFile, vClients);
    }

    else
        cout << "\nTransaction Canceled.\n";

}


void WithDrawAccount(vector<stClient>&vClients)
{
    ClearScreen();
    WithDrawScreen();
    double Amount = ReadAmount("Please enter amount multiple of 5's: ");

    int AmountWithNoFraction = (int)Amount;

    while (AmountWithNoFraction % 5 != 0)
    {
        Amount = ReadAmount("Please enter an aamount multiple of 5's: ");
        AmountWithNoFraction = (int)Amount;
    }


    if (CheckBalanceExceeds(Amount, vClients))
    {
        AmountExceedsMessage();
        return;
    }

    char Answer = 'N';

    cout << "\n\nAre you sure you want to perform this transaction? Y/N? ";
    cin >> Answer;
    if (toupper(Answer) == 'Y')
    {
        vClients[CurrentIndex].AccountBalance -= Amount;
        cout << "\nDone Successfully.\n";
        SaveClientsDataToFile(ClientsFile, vClients);
    }

    else
        cout << "\nTransaction Canceled.\n";
}


void GoBackToMainMenu()
{
    cout << "\nPress any key to go back to Main Menu...";
    system("pause > 0");
}

short GetQuickWithdrawAmount(short AmountOption, vector<stClient>& vClients)
{
    switch (AmountOption)
    {
    case 1:
        return 20;

    case 2:
        return 50;

    case 3:
        return 100;

    case 4:
        return 200;

    case 5:
        return 400;

    case 6:
        return 600;

    case 7:
        return 800;

    case 8:
        return 1000;

    case 9:
        return 0;
    }
}


void PerformQuickWithdrawMenuOptions(short Option, vector<stClient>&vClients)
{
    if (Option == 9)
        return;

    short WithdrawAmount = GetQuickWithdrawAmount(Option, vClients);

    if (CheckBalanceExceeds(WithdrawAmount, vClients))
    {
        AmountExceedsMessage();
        return;
    }
    char Answer = 'N';
    cout << "\n\nAre you sure you want to perform this transaction? Y/N? ";
    cin >> Answer;
    if (toupper(Answer) == 'Y')
    {
        vClients[CurrentIndex].AccountBalance -= WithdrawAmount;
        cout << "\nDone Successfully.\n";
        SaveClientsDataToFile(ClientsFile, vClients);
    }

    else
        cout << "\nTransaction Canceled.\n";
    
}



void MainMenuScreen()
{
    cout << "==============================================\n";
    cout << "\t\tATM Main Menu Screen\n";
    cout << "==============================================\n";
    cout << "\t[1] Quick Withdraw.\n";
    cout << "\t[2] Normal Withdraw.\n";
    cout << "\t[3] Deposit.\n";
    cout << "\t[4] Send Money.\n";
    cout << "\t[5] Check Balance.\n";
    cout << "\t[6] Change PinCode.\n";
    cout << "\t[7] Logout.\n";
    cout << "==============================================\n";
}



void QuickWithDrawMenu(vector<stClient>& vClients)
{
    ClearScreen();

    cout << "==============================================\n";
    cout << "\t\tQuick Withdraw\n";
    cout << "==============================================\n";
    cout << setw(20) << left << "\t\t[1] 20" << setw(20) << left << "[2] 50" << endl;
    cout << setw(20) << left << "\t\t[3] 100" << setw(20) << left << "[4] 200" << endl;
    cout << setw(20) << left << "\t\t[5] 400" << setw(20) << left << "[6] 600" << endl;
    cout << setw(20) << left << "\t\t[7] 800" << setw(20) << left << "[8] 1000" << endl;
    cout << setw(20) << left << "\t\t[9] Exit" << endl;
    cout << "==============================================\n";
    PerformQuickWithdrawMenuOptions(ReadMenuOptions(1, 9), vClients);
}








void Login();


void StartProgram(vector<stClient>& vClients)
{
    enMenuOptions Option;
    do
    {
        ClearScreen();
        MainMenuScreen();

        Option = (enMenuOptions)ReadMenuOptions(1, 7);
        string AccountNumber = "";
        switch (Option)
        {
        case QuickWithdraw:
        {
            QuickWithDrawMenu(vClients);
            GoBackToMainMenu();
            break;
        }



        case NormalWithdraw:
        {
            WithDrawAccount(vClients);
            GoBackToMainMenu();
            break;
        }



        case Deposit:
        {
            DepositAccount(vClients);
            GoBackToMainMenu();
            break;
        }




        case SendMoney:
        {
            SendMoneyToClient(vClients);
            GoBackToMainMenu();
            break;
        }





        case CheckBalance:
        {
            ShowBalance(vClients);
            GoBackToMainMenu();
            break;
        }


        case ChangePinCode:
        {
            ChangePinCodeNumber(vClients);
            GoBackToMainMenu();
            ClearScreen();
            system("color 07"); 
            break;
        }


        }



    } while (Option != Logout);

    ClearScreen();
    Login();
}


void LoginScreen()
{
    cout << "\n----------------------------------------\n";
    cout << "\tLogin Screen\n";
    cout << "\n----------------------------------------\n";
}





void Login()
{


    vector<stClient>vClients = LoadClientsDataFromFile(ClientsFile);

    string AccountNumber;
    short PinCode;
    short LoginFailedCounter = 0;
    bool LoginFalied = false;

    do
    {
        ClearScreen();
        LoginScreen();

        if (LoginFalied)
        {
            LoginFailedCounter++;
            cout << "\nInvalid AccountNumber/PinCode!\n";
        }

        if (LoginFailedCounter == 5)
        {
            AccountLocked();
            return;
        }
           

        AccountNumber = ReadAccountNumber();
        PinCode = ReadPinCode();

        LoginFalied = !FindClientByAccountNumberAndPinCode(AccountNumber, PinCode, vClients);

    } while (LoginFalied);

    StartProgram(vClients);

 

}



int main()
{
    Login();

}