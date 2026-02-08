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

class clsLogListScreen : protected ClsScreen
{
private:
    static void _PrintTrasLog(clsBankClient::Transferlog Object) {

        cout << "|" << setw(20) << Object.DateAndtime;
        cout << "|" << setw(10) << Object.AccountNumber1;
        cout << "|" << setw(10) << Object.AccountNumber2;
        cout << "|" << setw(10) << Object.Amount;
        cout << "|" << setw(13) << Object.BalanceFrom;
        cout << "|" << setw(13) << Object.BalanceTo;
        cout << "|" << setw(10) << Object.UserName << endl;
    }
public:

    static void ShowLogListScreen() {

        vector<clsBankClient::Transferlog>LogTrans = clsBankClient::_LoadTransferLogFromFileToVector();
        string Titel = "\t\t\t\t(" + to_string(LogTrans.size()) + ") Record .";
        _DrawScreenHeader("\t\t\tLog Screen .", Titel);

        cout << "\n";
        cout << "____________________________________________________________________________________________\n";

        cout << "|" << setw(20) << "DateAndtime";
        cout << "|" << setw(10) << "S.Acc";
        cout << "|" << setw(10) << "D.Acc";
        cout << "|" << setw(10) << "Amount";
        cout << "|" << setw(13) << "S.Balance";
        cout << "|" << setw(13) << "D.Balance";
        cout << "|" << setw(10) << "UserName" << endl;

        cout << "______________________________________________________________________________________________\n";
        if (LogTrans.size() == 0) {
            cout << "No Record Done Yet .";
        }

        for (clsBankClient::Transferlog& Items : LogTrans) {

            _PrintTrasLog(Items);
        }

        cout << "\n______________________________________________________________________________________________\n";
    }

};

