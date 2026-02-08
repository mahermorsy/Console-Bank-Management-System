#pragma once
#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
#include "clsBankClient.h"
#include "clsInputValidation.h"
#include "ClsScreen.h" 
#include "clsDate.h" 
#include "Global.h"
#include "clsString.h"
#include <vector>

class clsTransferScreen : protected ClsScreen
{
private:

    static void   _PrintClientInfohere(clsBankClient& Client) {

        cout << left << setw(8) << "\t\t\t\t" << "\n\t\t\t\tClient Card:";
        cout << left << setw(8) << "\t\t\t\t" << "\n\t\t\t\t__________________________________";

        cout << left << setw(8) << "\t\t\t\t" << "\n\t\t\t\tFull Name   : " << Client.FullName();
        cout << left << setw(8) << "\t\t\t\t" << "\n\t\t\t\tAcc. Number : " << Client.AccountNumber();
        cout << left << setw(8) << "\t\t\t\t" << "\n\t\t\t\tBalance     : " << Client.AccountBalance;

        cout << "\n\t\t\t\t__________________________________\n";
    }
    static string _ReadAccountNumber(string Message) {
        cout << Message << endl;
        string AccountNumber = clsInputValidate::ReadString();

        while (!clsBankClient::IsClientExist(AccountNumber)) {
            cout << "No Customer Data For Account Number,Renter Account To Transfer From : \n";
            AccountNumber = clsInputValidate::ReadString();
        } 
        return AccountNumber;
    }
    static double _ReadAmount(clsBankClient& ClientFrom ) {
        
        cout << "Enter Amount To Transfer : ";
        double Amount = clsInputValidate::ReadDblNumber();

        while (Amount > ClientFrom.AccountBalance) {
            cout << "The Amount Exceeded Available Balance \n";
            cout << "Enter Amount : ";
            Amount = clsInputValidate::ReadDblNumber();
        }
        return Amount;
    } 

public:
    static void ShowTransferScreen() {

        _DrawScreenHeader("\t\t\tTransfer Screen . ");

        //vector <clsBankClient>ClientList = clsBankClient::GetClientList();
        //

        string AccountFrom = _ReadAccountNumber("Enter Account To Transfer From : ");
        clsBankClient ClientFrom = clsBankClient::Find(AccountFrom);
        _PrintClientInfohere(ClientFrom);

        string AccountTo = _ReadAccountNumber("Enter Account To Transfer To : ");
        clsBankClient ClientTo = clsBankClient::Find(AccountTo);
        _PrintClientInfohere(ClientTo);


        double Amount = _ReadAmount(ClientFrom);


        char Answer = clsInputValidate::Readchar("Are You Sure To Perform Transfer ? ");
        if (tolower(Answer) == 'y') {
            if (ClientFrom.MakeTransfer(Amount, ClientTo)) {

                cout << "Transfer Done Successfully .";
            }
            else {
                cout << "Transfer Failed .";
            }
        }
        else {
            cout << "Operation Cancelled .";

        }
   
        _PrintClientInfohere(ClientFrom);
        _PrintClientInfohere(ClientTo);

        ClientFrom._SaveLogTransferLineToFile(Amount , ClientTo);
    }

};
