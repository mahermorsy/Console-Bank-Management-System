#pragma once
#include <iostream>
#include <iomanip>
#include "clsInputValidation.h"
#include "ClsScreen.h"
#include "clsListUsersScreen.h"
#include "clsAddNewUserScreen.h"
#include "clsDeleteUserScreen.h"
#include "clsUpdateUserScreen.h"
#include "clsFindUserScreen.h"
using namespace std;

class ClsManageUsersScreen : protected ClsScreen
{
private:

    enum enManageUsersMenueOptions {
        eListUsers = 1, eAddNewUser = 2, eDeleteUser = 3,
        eUpdateUser = 4, eFindUser = 5, eMainMenue = 6
    };

    static void  _GoBackToManageUsersMenue() {
        cout << setw(37) << left << "" << "\n\tPress any key to go back to Manage Users Menue...\n";

        system("pause>0");
        ShdowManageUsersScreen();

    }

    static short _ReadManageUsersMenueOption()
    {
        cout << setw(37) << left << "" << "Choose what do you want to do? [1 to 6]? ";
        short Choice = clsInputValidate::ReadIntNumberBetween(1, 6, "Enter Number between 1 to 8? ");
        return Choice;
    }

    static void  _ShowListUsersScreen() {
        //cout << "List Users Will Be Here .\n";
        clsListUsersScreen::ShowUsersList();
    }

    static void  _ShowAddNewUserScreen() {
        //cout << "Add New Users Will Be Here .\n";
        clsAddNewUserScreen::ShowAddNewUserScreen();
    }

    static void  _ShowDeleteUserScreen() {

      //  cout << "Delete Users Will Be Here .\n";
        clsDeleteUserScreen::FindUserToDelete();
    }

    static void  _ShowUpdateUserScreen() {

       //cout << "Update Users Will Be Here .\n";
        clsUpdateUserScreen::FindUserToUpdate();
    }

    static void  _ShowFindUserScreen() {

       // cout << "Find Users Will Be Here .\n";
        clsFindUserScreen::FindUserToScreen();
    }

    static void  _PerfromManageUsersMenueOption(enManageUsersMenueOptions ManageUsersMenueOption)
    {
        switch (ManageUsersMenueOption)
        {
        case enManageUsersMenueOptions::eListUsers:
        {
            system("cls");
            _ShowListUsersScreen();
            _GoBackToManageUsersMenue();
            break;
        }

        case enManageUsersMenueOptions::eAddNewUser:
        {
            system("cls");
            _ShowAddNewUserScreen();
            _GoBackToManageUsersMenue();
            break;
        }

        case enManageUsersMenueOptions::eDeleteUser:
        {
            system("cls");
            _ShowDeleteUserScreen();
            _GoBackToManageUsersMenue();
            break;
        }

        case enManageUsersMenueOptions::eUpdateUser:
        {
            system("cls");
            _ShowUpdateUserScreen();
            _GoBackToManageUsersMenue();
            break;
        }

        case enManageUsersMenueOptions::eFindUser:
        {
            system("cls");

            _ShowFindUserScreen();
            _GoBackToManageUsersMenue();
            break;
        }

        case enManageUsersMenueOptions::eMainMenue:
        {
            //return It  Self;
        }
        }

    }
public:
    static void  ShdowManageUsersScreen() {
     
        if (!_CheckPermissionRight(clsUser::enPermission::pManageUsers)) {

            return;

        } 
        system("cls");
        _DrawScreenHeader("\t\tManage Users Screen.");
      
        cout << setw(37) << left << "" << "===========================================\n";
        cout << setw(37) << left << "" << "\t\t  Manage Users Menue\n";
        cout << setw(37) << left << "" << "===========================================\n";
        cout << setw(37) << left << "" << "\t[1] List Users.\n";
        cout << setw(37) << left << "" << "\t[2] Add New User.\n";
        cout << setw(37) << left << "" << "\t[3] Delete User.\n";
        cout << setw(37) << left << "" << "\t[4] Update User.\n";
        cout << setw(37) << left << "" << "\t[5] Find User.\n";
        cout << setw(37) << left << "" << "\t[6] Main Menue.\n";
        cout << setw(37) << left << "" << "===========================================\n";

        _PerfromManageUsersMenueOption((enManageUsersMenueOptions)_ReadManageUsersMenueOption());
    }
};

