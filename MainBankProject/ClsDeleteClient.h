#pragma once
#include <iostream>
#include "ClsScreen.h";
#include "clsInputValidation.h"
#include "clsBankClient.h";
using namespace std;

class ClsDeleteClient : protected ClsScreen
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
    static void FindClientToDelete() {

        if (!_CheckPermissionRight(clsUser::enPermission::pDeleteClient)) {

            return;
        }

        _DrawScreenHeader("\t\t\t\tDelete Client.");

        string AccountNumber = "";

        cout << "\nPlease Enter client Account Number: ";

        AccountNumber = clsInputValidate::ReadString();

        while (!clsBankClient::IsClientExist(AccountNumber))
        {
            cout << "\nAccount number is not found, choose another one: ";
            AccountNumber = clsInputValidate::ReadString();
        }

        clsBankClient Client = clsBankClient::Find(AccountNumber);
        _PrintClientInfo(Client);

        char AskingForDelete = clsInputValidate::Readchar("Are Sure To Delete [y] : [N]?");


        if (tolower(AskingForDelete) == 'y') {

            if (Client.DeleteClient()) {

                cout << "Client Deleted.\n";
                _PrintClientInfo(Client);
            }
            else {
                cout << "Error To Delete Client.\n";
            }
        }
        else {
            cout << "Error No Data Deleted .";
            return;
        }
    }
};

