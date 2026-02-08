#pragma once
#include <iostream>
#include "ClsScreen.h"
#include "clsUser.h"
#include "clsInputValidation.h"


class clsFindUserScreen : protected ClsScreen
{

    static void _PrintUser(clsUser User)
    {
        cout << "\nUser Card:";
        cout << "\n___________________";
        cout << "\nFirstName   : " << User.FirstName;
        cout << "\nLastName    : " << User.LastName;
        cout << "\nFull Name   : " << User.FullName();
        cout << "\nEmail       : " << User.Email;
        cout << "\nPhone       : " << User.Phone;
        cout << "\nUser Name   : " << User.UserName;
        cout << "\nPassword    : " << User.Password;
        cout << "\nPermissions : " << User.Permissions;
        cout << "\n___________________\n";

    }
public:
    static void FindUserToScreen() {

        _DrawScreenHeader("\t\t\t\tFind User Screen .");

        string UserName = "";

        cout << "\nPlease Enter User Name: ";

        UserName = clsInputValidate::ReadString();

        while (!clsUser::IsUserExist(UserName))
        {
            cout << "\nUser Name not found, choose another one: ";
            UserName = clsInputValidate::ReadString();
        }

        clsUser User = clsUser::Find(UserName);

        if (User.IsEmpty()) {
            cout << "USer Not Found .\n";
        }
        else {
            _PrintUser(User);
        }  
    }
};

