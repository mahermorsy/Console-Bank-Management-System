#pragma once
#include <iostream>
#include <fstream>
#include "ClsScreen.h"
#include "clsUser.h"
#include "clsInputValidation.h"
#include "Global.h"
#include "clsMainScreen.h"


class clsLoginscreen : protected ClsScreen
{
private:
	static bool _LogIn() {

		int Tries = 3;
		bool Loginfailed = false;
		
		string UserName  , PassWord  ;

		do {
			if (Loginfailed) {
				cout << "\t\tInvalid UserName OR Password .\n";
				cout << Tries << "\t\tTries Left .\n\n";
			}

			cout << "Enter User Name : ";
			string UserName = clsInputValidate::ReadString();
			cout << "Enter PassWord : ";
			string PassWord = clsInputValidate::ReadString();
			CurrentUser  =  clsUser::Find(UserName , PassWord);

			Loginfailed = CurrentUser.IsEmpty();

			Tries--;

			if (Tries == 0) {
				cout << "\t\t\t\tSystem Locked. ";
				return false;
			}


		} while (Loginfailed);

		CurrentUser.SaveLoginToFile();
		clsMainScreen::ShowMainMenue();
		return true;

	}


public:
	static bool ShowLoginScreen() {
		system("cls");
		_DrawScreenHeader("\t\t\tLogin Screen");
		return _LogIn();
	}
};

