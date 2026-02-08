#pragma once
#include <iostream>
#include <string>
#include "clsPerson.h"
#include "clsString.h"
#include <iomanip>
#include "clsDate.h"
#include "clsUser.h"
#include "ClsScreen.h";
#include <vector>
#include <fstream>

using namespace std;
class clsLogManagement : protected ClsScreen
{
private:
    static void _PrintLoginRecord(clsUser::TimeLog Object) {
        cout << left << setw(8) << "" << "|" << left << setw(30) << Object.DateAndtime;
        cout << "|" << left << setw(15) << Object.USerName;
        cout << "|" << left << setw(17) << Object.PassWord;
        cout << "|" << left << setw(12) << Object.Permission << endl;
    }
public:

    static void ShowLogRecordList() {
        if(!ClsScreen::_CheckPermissionRight(clsUser::enPermission::pLogRegister)){

            return;
        }

        vector <clsUser::TimeLog>LogREcord = clsUser::LoadDataFromLogFile();

        string subTitel = "\t\t\t\t(" + to_string(LogREcord.size()) + ") Logs .";

        _DrawScreenHeader("\t\t\Log Login Screen .", subTitel);

        cout << left << setw(8) << "" << "______________________________________________ ";
        cout <<"_________________________________________\n";
        cout << left << setw(8) << "" << "|" << left << setw(30) << "DateAndtime";
        cout << "|" << left << setw(15) << "USer Name";
        cout << "|" << left << setw(17) << "PassWord";
        cout << "|" << left << setw(12) << "Permission";
        cout << "\n";
        cout << left << setw(8) << "" << "_________________________________________";
        cout << "______________________________________________\n";

        if (LogREcord.size() == 0) {
            cout << "\t\tNo Record Found In DataBase .\n";
            cout << left << "___________________________________________________";
            cout <<"____________________________________\n";
        }
        else {
            for (clsUser::TimeLog & Items : LogREcord) {

                _PrintLoginRecord(Items);
            }
            cout << left << setw(8) << "" << left << "_______________________________________________________________________________________\n";

        }
    }
};

