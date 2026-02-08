#pragma once
#include <iostream>
#include <string>
#include "clsBankClient.h"
#include "clsInputValidation.h"
#include "ClsScreen.h"

class ClsDepositScreen : protected ClsScreen
{
private:
    static void _PrintClientInfo(clsBankClient& Client) {

        cout << "\nClient Card:";
        cout << "\n___________________";
        cout << "\nFirstName   : " << Client.FirstName;
        cout << "\nLastName    : " << Client.LastName;
        cout << "\nFull Name   : " << Client.FullName();
        cout << "\nEmail       : " << Client.Email;
        cout << "\nPhone       : " << Client.Phone;
        cout << "\nAcc. Number : " << Client.AccountNumber();
        cout << "\nPassword    : " << Client.PinCode;
        cout << "\nBalance     : " << Client.AccountBalance;
        cout << "\n___________________\n";
    }
    static string _ReadAccountNumber() {
        string AccountNumber =
        clsInputValidate::ReadString();
        return AccountNumber;
    }
    

public:
    static void ShowDepositScreen() {
        _DrawScreenHeader("\t\t\tDeposit Screen .");
        cout << "Enter Client Account Number ? ";
        string AccountNumber = _ReadAccountNumber();
        while (!clsBankClient::IsClientExist(AccountNumber)) {
            cout << "No Client Found For Account Number [" << AccountNumber << "] .\n";
            AccountNumber = _ReadAccountNumber();
        }
        clsBankClient Client = clsBankClient::Find(AccountNumber);
        _PrintClientInfo(Client);

        cout << "Enter Deposit Amount : ";
        double Amount = clsInputValidate::ReadDblNumber();

        char Answer;
        cout << "sure To Perform Transaction [Y , N] ?";
        cin >> Answer;

        if (tolower(Answer) == 'y') {

            Client.Deposit(Amount);
            cout << "Operation Saved .\n";
            cout << "New Balance : " << Client.AccountBalance << endl;
        }
        else {
            cout << "Operation Cancelled .\n";
        }

    }
};

