#pragma once
#include <iostream>
#include "ClsScreen.h";
#include "clsInputValidation.h"
#include "clsUser.h"

class clsDeleteUserScreen : protected ClsScreen
{
private:
    static void _PrintUsertInfo(clsUser& USer) {

        cout << "\nUser Card:";
        cout << "\n___________________";
        cout << "\nFirstName   : " << USer.FirstName;
        cout << "\nLastName    : " << USer.LastName;
        cout << "\nFull Name   : " << USer.FullName();
        cout << "\nEmail       : " << USer.Email;
        cout << "\nPhone       : " << USer.Phone;
        cout << "\nUser Name   : " << USer.UserName;
        cout << "\nPassword    : " << USer.Password;
        cout << "\Permissions  : " << USer.Permissions;
        cout << "\n___________________\n";

    };
public:
    static void FindUserToDelete() {

        _DrawScreenHeader("\t\t\t\tDelete User Screen .");

        string UserName = "";

        cout << "\nPlease Enter User Name: ";

        UserName = clsInputValidate::ReadString();

        while (!clsUser::IsUserExist(UserName))
        {
            cout << "\nUser Name not found, choose another one: ";
            UserName = clsInputValidate::ReadString();
        }

        clsUser User = clsUser::Find(UserName);
        _PrintUsertInfo(User);

        char AskingForDelete = clsInputValidate::Readchar("Are Sure To Delete [y] : [N]?");


        if (tolower(AskingForDelete) == 'y') {

            if (User.DeleteUser()) {

                cout << "User Deleted.\n";
                _PrintUsertInfo(User);
            }
            else {
                cout << "Delete User Not Completed.\n";
            }
        }
        else {
            cout << "Cancelled Operation .";
            return;
        }
    }
};

