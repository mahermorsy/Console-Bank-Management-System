#pragma once
#include <iostream>
#include "Global.h"
#include "clsUser.h"
#include "clsDate.h"

using namespace std;
class ClsScreen
{
protected:
	static bool _CheckPermissionRight(clsUser::enPermission Permession) {

		if (!CurrentUser.CheckPermission(Permession)) {
			cout << "\t\t\t____________________________________________________________\n\n";
			cout << "\t\t\t\tAccess Denied Contact System Admin .\n\n	";
			cout << "\t\t____________________________________________________________\n";
			return false;
		}
		else {
			return true;
		}
	}
	static void _DrawScreenHeader(string Title , string SubTitle = "") {

		cout << "\t\t\t\t_____________________________________________________________\n";
		cout << "\n\t\t\t\t" <<Title << endl;
		if (!SubTitle.empty()) {
			cout << "\t\t\t" << SubTitle << endl;
		}
		cout << "\t\t\t\t_____________________________________________________________\n";

		cout << "\t\t\t\tUser :" << CurrentUser.UserName << endl;
		clsDate Date = clsDate::GetSystemDate();
		cout << "\t\t\t\tDate : "; 
		Date.Print();
	}

};

