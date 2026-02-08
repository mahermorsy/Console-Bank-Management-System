#pragma once
#include <iostream>
#include "ClsScreen.h";
#include "clsBankClient.h";
#include "clsUser.h";
#include <iomanip>

class ClsClientsList : protected ClsScreen
{
private:
    static void _PrintClientRecord(clsBankClient Object) {
        cout << left << setw(8)<<"" << "|" << left << setw(17) << Object.AccountNumber();
        cout << "|" << left << setw(16) << Object.FullName();
        cout << "|" << left << setw(15) << Object.Phone;
        cout << "|" << left << setw(30) << Object.Email;
        cout << "|" << left << setw(11) << Object.PinCode;
        cout << "|" << left << setw(13) << Object.AccountBalance << "|" << endl;;
    }
public:
    static void ClientsList() {

        if (!_CheckPermissionRight(clsUser::enPermission::pListClients)) {

            return;
        }

        vector <clsBankClient>Clientvect = clsBankClient::GetClientList();
        string subTitel ="\t\t\t\t("+ to_string(Clientvect.size()) + ") Clients .";
        _DrawScreenHeader("\t\t\tClients List Screen .", subTitel);

        cout << left << setw(8) <<"" << "____________________________________________________________________________________________________________\n";
        cout << left << setw(8) <<"" << "|" << left << setw(17) << "Account Number";
        cout << "|" << left << setw(16) << "Client Name";
        cout << "|" << left << setw(15) << "Phone";
        cout << "|" << left << setw(30) << "Email";
        cout << "|" << left << setw(11) << "PinCode";
        cout << "|" << left << setw(13) << "Balance" << "|" << endl;;
        cout << left << setw(8) <<"" << "____________________________________________________________________________________________________________\n";

        if (Clientvect.size() == 0) {
            cout << "\t\tNo Clients Found In DataBase .\n";
            cout << left << "____________________________________________________________________________________________________________\n";
        }
        else {
            for (clsBankClient& Items : Clientvect) {

                _PrintClientRecord(Items);
            }
            cout << left << setw(8) << "" << left << "____________________________________________________________________________________________________________\n";

        }

    }
};

