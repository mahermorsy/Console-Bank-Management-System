#pragma once
#include <iostream>
#include "ClsScreen.h";
#include "clsInputValidation.h";
#include "clsBankClient.h"
#include "ClsFindClient.h"
using namespace std;
class ClsFindClient : protected ClsScreen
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

public:
    static void FindClientScreen( ){

        if (!_CheckPermissionRight(clsUser::enPermission::pFindClient)) {

            return;
        }

        _DrawScreenHeader("\t\t\Find Client Screen.");
        string AccountNumber = "";

        cout << "\nPlease Enter client Account Number: ";
        AccountNumber = clsInputValidate::ReadString();

        while (!clsBankClient::IsClientExist(AccountNumber))
        {
            cout << "\nAccount number is not found, choose another one: ";
            AccountNumber = clsInputValidate::ReadString();
        }

        clsBankClient Client1 = clsBankClient::Find(AccountNumber);
        if (Client1.IsEmpty()) {

            cout << "Client Not Found.\n";
        }
        else {
            cout << "Client Found :-) \n";

            _PrintClientInfo(Client1);
        }

       
    }
};

