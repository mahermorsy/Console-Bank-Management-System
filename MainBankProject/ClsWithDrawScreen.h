#pragma once
#include <iostream>
#include <iomanip>
#include <string>
#include "clsBankClient.h"
#include "clsInputValidation.h"
#include "ClsScreen.h"
//using name

class ClsWithDrawScreen : protected ClsScreen
{
private:
    static void _PrintClientInfohere(clsBankClient& Client) {

        cout << left << setw(8) <<"\t\t\t\t" << "\n\t\t\t\tClient Card:";
        cout << left << setw(8) <<"\t\t\t\t" << "\n\t\t\t\t__________________________________";
        cout << left << setw(8) <<"\t\t\t\t" << "\n\t\t\t\tFirstName   : " << Client.FirstName;
        cout << left << setw(8) <<"\t\t\t\t" << "\n\t\t\t\tLastName    : " << Client.LastName;
        cout << left << setw(8) <<"\t\t\t\t" << "\n\t\t\t\tFull Name   : " << Client.FullName();
        cout << left << setw(8) <<"\t\t\t\t" << "\n\t\t\t\tEmail       : " << Client.Email;
        cout << left << setw(8) <<"\t\t\t\t" << "\n\t\t\t\tPhone       : " << Client.Phone;
        cout << left << setw(8) <<"\t\t\t\t" << "\n\t\t\t\tAcc. Number : " << Client.AccountNumber();
        cout << left << setw(8) <<"\t\t\t\t" << "\n\t\t\t\tPassword    : " << Client.PinCode;
        cout << left << setw(8) <<"\t\t\t\t" << "\n\t\t\t\tBalance     : " << Client.AccountBalance;
        cout << "\n\t\t\t\t__________________________________\n";
    }
    static string _ReadAccountNumber() {
        string AccountNumber =
            clsInputValidate::ReadString();
        return AccountNumber;
    }


public:
    static void ShowWithDrawScreen() {

        _DrawScreenHeader("\t\t\WithDraw Screen .");

        cout << "\t\t\t\tEnter Client Account Number ? ";
        string AccountNumber = _ReadAccountNumber();

        while (!clsBankClient::IsClientExist(AccountNumber)) {
            cout << "\t\t\t\tNo Client Found For Account Number [" << AccountNumber << "] .\n";
            AccountNumber = _ReadAccountNumber();
        }

        clsBankClient Client = clsBankClient::Find(AccountNumber);
        _PrintClientInfohere(Client);

        cout << "\n\t\t\t\tEnter WithDraw Amount : ";
        double Amount = clsInputValidate::ReadDblNumber();

        char Answer;
        cout << "\n\t\t\t\tsure To Perform Transaction [Y , N] ?";
        cin >> Answer;

        if (tolower(Answer) == 'y') {

            if (Client.Withdraw(Amount)) {
                cout << "\t\t\t\tOperation Saved .\n";
                cout << "\t\t\t\tNew Balance : " << Client.AccountBalance << endl;
            }
            else {

                cout << "\n\t\t\t\tInsufficient Account Balance.\n";
                cout << "\t\t\t\tAccount Balance : " << Client.AccountBalance << endl;
            }
        }
        else {
            cout << "\t\t\t\tOperation Cancelled .\n";
        }

    }
};