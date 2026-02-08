#pragma once
#include <iostream>
#include <string>
#include "clsPerson.h"
#include "clsString.h"
#include "clsDate.h"
#include <vector>
#include <fstream>
#include <iomanip>

using namespace std;
class clsBankClient : public clsPerson
{
private:

    enum enMode { EmptyMode = 0, UpdateMode = 1, AddNewMode = 2 };
    enMode _Mode;
    string _AccountNumber;
    string _PinCode;
    float _AccountBalance;
    bool _MarkedForDelete = false;

    static clsBankClient _ConvertLinetoClientObject(string Line, string Seperator = "#//#")
    {
        vector<string> vClientData;
        vClientData = clsString::Splitstatic(Line, Seperator);

        return clsBankClient(enMode::UpdateMode, vClientData[0], vClientData[1], vClientData[2],
            vClientData[3], vClientData[4], clsString::DecryptionForTex(vClientData[5]), stod(vClientData[6]));

    }

    static string _ConverClientObjectToLine(clsBankClient Client, string Seperator = "#//#")
    {

        string stClientRecord = "";
        stClientRecord += Client.FirstName + Seperator;
        stClientRecord += Client.LastName + Seperator;
        stClientRecord += Client.Email + Seperator;
        stClientRecord += Client.Phone + Seperator;
        stClientRecord += Client.AccountNumber() + Seperator;
        stClientRecord += clsString::EncryptionForTex(Client.PinCode) + Seperator;
        stClientRecord += to_string(Client.AccountBalance);

        return stClientRecord;

    }

    static  vector <clsBankClient> _LoadClientsDataFromFile()
    {

        vector <clsBankClient> vClients;

        fstream MyFile;
        MyFile.open("Clients.txt", ios::in);//read Mode

        if (MyFile.is_open())
        {

            string Line;


            while (getline(MyFile, Line))
            {

                clsBankClient Client = _ConvertLinetoClientObject(Line);

                vClients.push_back(Client);
            }

            MyFile.close();

        }

        return vClients;

    }

    static void _SaveCleintsDataToFile(vector <clsBankClient> vClients)
    {

        fstream MyFile;
        MyFile.open("Clients.txt", ios::out);//overwrite

        string DataLine;

        if (MyFile.is_open())
        {

            for (clsBankClient C : vClients) {

                if (C._MarkedForDelete == false) {

                    MyFile << _ConverClientObjectToLine(C) << endl;
                }

            }

            MyFile.close();

        }
    }

    void _Update()
    {
        vector <clsBankClient> _vClients = _LoadClientsDataFromFile();

        for (clsBankClient& C : _vClients)
        {
            if (C.AccountNumber() == AccountNumber())
            {
                C = *this;
                break;
            }

        }
        _SaveCleintsDataToFile(_vClients);
    }

    void _AddNew()
    {

        _AddDataLineToFile(_ConverClientObjectToLine(*this));
    }

    void _AddDataLineToFile(string  stDataLine)
    {
        fstream MyFile;

        MyFile.open("Clients.txt", ios::out | ios::app);

        if (MyFile.is_open())
        {

            MyFile << stDataLine << endl;

            MyFile.close();
        }

    }

    static clsBankClient _GetEmptyClientObject()
    {
        return clsBankClient(enMode::EmptyMode, "", "", "", "", "", "", 0);
    }

    string _TrasferLogToLine(double Amount, clsBankClient& To) {

        string Delim = "*//*";
        string DateAndTimNow = clsDate::GetSystemDateAndTimeInString();

        string LogLine = DateAndTimNow + Delim
            + AccountNumber() + Delim
            + To.AccountNumber() + Delim
            + std::to_string(Amount) + Delim
            + std::to_string(AccountBalance) + Delim
            + std::to_string(To.AccountBalance) + Delim
            + CurrentUser.UserName;

        return LogLine;

    }

    struct Transferlog;
    static Transferlog _ConvertTraslogLineToStruct(string Text) {

        Transferlog Objectl;

        vector<string>Translog = clsString::Splitstatic(Text, "*//*");

        Objectl.DateAndtime = Translog[0];
        Objectl.AccountNumber1 = Translog[1];
        Objectl.AccountNumber2 = Translog[2];
        Objectl.Amount = stod(Translog[3]);
        Objectl.BalanceFrom = stod(Translog[4]);
        Objectl.BalanceTo = stod(Translog[5]);
        Objectl.UserName = Translog[6];

        return Objectl;

    }

public:

    clsBankClient(enMode Mode, string FirstName, string LastName, string Email, string Phone,
        string AccountNumber, string PinCode, float AccountBalance) :
        clsPerson(FirstName, LastName, Email, Phone)

    {
        _Mode = Mode;
        _AccountNumber = AccountNumber;
        _PinCode = PinCode;
        _AccountBalance = AccountBalance;

    }

    bool IsEmpty()
    {
        return (_Mode == enMode::EmptyMode);
    }

    bool MarkedForDelete()
    {
        return _MarkedForDelete;
    }

    string AccountNumber()
    {
        return _AccountNumber;
    }

    void SetPinCode(string PinCode)
    {
        _PinCode = PinCode;
    }

    string GetPinCode()
    {
        return _PinCode;
    }
    __declspec(property(get = GetPinCode, put = SetPinCode)) string PinCode;

    void SetAccountBalance(float AccountBalance)
    {
        _AccountBalance = AccountBalance;
    }

    float GetAccountBalance()
    {
        return _AccountBalance;
    }
    __declspec(property(get = GetAccountBalance, put = SetAccountBalance)) float AccountBalance;
    /*
    void Print()
    {
        cout << "\nClient Card:";
        cout << "\n___________________";
        cout << "\nFirstName   : " << FirstName;
        cout << "\nLastName    : " << LastName;
        cout << "\nFull Name   : " << FullName();
        cout << "\nEmail       : " << Email;
        cout << "\nPhone       : " << Phone;
        cout << "\nAcc. Number : " << _AccountNumber;
        cout << "\nPassword    : " << _PinCode;
        cout << "\nBalance     : " << _AccountBalance;
        cout << "\n___________________\n";

    }
    */

    static clsBankClient Find(string AccountNumber)
    {

        fstream MyFile;
        MyFile.open("Clients.txt", ios::in);//read Mode

        if (MyFile.is_open())
        {
            string Line;
            while (getline(MyFile, Line))
            {
                clsBankClient Client = _ConvertLinetoClientObject(Line);
                if (Client.AccountNumber() == AccountNumber)
                {
                    MyFile.close();
                    return Client;
                }

            }

            MyFile.close();

        }

        return _GetEmptyClientObject();
    }

    static clsBankClient Find(string AccountNumber, string PinCode)
    {
        fstream MyFile;
        MyFile.open("Clients.txt", ios::in);//read Mode

        if (MyFile.is_open())
        {
            string Line;
            while (getline(MyFile, Line))
            {
                clsBankClient Client = _ConvertLinetoClientObject(Line);
                if (Client.AccountNumber() == AccountNumber && Client.PinCode == PinCode)
                {
                    MyFile.close();
                    return Client;
                }

            }

            MyFile.close();

        }
        return _GetEmptyClientObject();
    }

    enum enSaveResults { svFaildEmptyObject = 0, svSucceeded = 1, svFaildAccountNumberExists = 2 };

    enSaveResults Save()
    {

        switch (_Mode)
        {
        case enMode::EmptyMode:
        {
            if (IsEmpty())
            {
                return enSaveResults::svFaildEmptyObject;
            }
        }
        case enMode::UpdateMode:
        {
            _Update();

            return enSaveResults::svSucceeded;
        }
        case enMode::AddNewMode:
        {
            //This will add new record to file or database
            if (clsBankClient::IsClientExist(_AccountNumber))
            {
                return enSaveResults::svFaildAccountNumberExists;
            }
            else
            {
                _AddNew();

                //We need to set the mode to update after add new
                _Mode = enMode::UpdateMode;
                return enSaveResults::svSucceeded;
            }

            break;
        }

        }
    }

    static bool IsClientExist(string AccountNumber)
    {
        clsBankClient Client1 = clsBankClient::Find(AccountNumber);
        return (!Client1.IsEmpty());
    }

    static clsBankClient GetAddNewClientObject(string AccountNumber)
    {
        return clsBankClient(enMode::AddNewMode, "", "", "", "", AccountNumber, "", 0);
    }

    bool DeleteClient() {

        vector <clsBankClient>Clientvect = _LoadClientsDataFromFile();

        for (clsBankClient& items : Clientvect) {

            if (items.AccountNumber() == _AccountNumber) {

                items._MarkedForDelete = true;
                _SaveCleintsDataToFile(Clientvect);
                *this = _GetEmptyClientObject();
                return true;
            }
        }
        return false;
    }

    static vector <clsBankClient> GetClientList() {
        return  _LoadClientsDataFromFile();
    }  

    //Balance Clients 
    static double GetTotalBalances() {
        double TotalBalances = 0.0f;
        vector <clsBankClient>Clientvect = GetClientList();
        for (clsBankClient& Items : Clientvect) {

            TotalBalances += Items.AccountBalance;
        }
        return TotalBalances;
    }
 
    void Deposit(double Amount) {
        _AccountBalance += Amount;
        Save();
    }
    bool Withdraw(double Amount) {

        if (Amount > _AccountBalance) {
            return false;
        }
        else {

            _AccountBalance -= Amount;
            Save();
            return true;
        }
    }

    bool MakeTransfer(double Amount, clsBankClient&DestinationClient) {

        if (Amount > _AccountBalance) {

            return false;
        }
        Withdraw(Amount);
        DestinationClient.Deposit(Amount);
        return true;
    }

    void _SaveLogTransferLineToFile(double Amount, clsBankClient& To) {

        fstream LogFile;

        LogFile.open("TransferLogFile.txt", ios::out | ios::app);
        if (LogFile.is_open()) {

            LogFile << _TrasferLogToLine(Amount, To) << endl;
        }
        LogFile.close();
    }

    struct Transferlog {
        string DateAndtime;
        string AccountNumber1;
        string AccountNumber2;
        double Amount;
        double BalanceFrom;
        double BalanceTo;
        string UserName;

    };
    static vector<Transferlog>_LoadTransferLogFromFileToVector() {

        vector<Transferlog>TraLogVectore;

        fstream LogFile;
        string Getline;

        LogFile.open("TransferLogFile.txt", ios::in);

        if (LogFile.is_open()) {

            while (getline(LogFile, Getline)) {

                TraLogVectore.push_back(_ConvertTraslogLineToStruct(Getline));
            }

        }
        LogFile.close();

        return TraLogVectore;
    }
};