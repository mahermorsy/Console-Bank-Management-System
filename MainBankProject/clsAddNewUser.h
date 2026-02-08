#pragma once

#include <iostream>
#include "clsScreen.h"
#include "clsUser.h"
#include "clsInputValidation.h"
#include <iomanip>

class clsAddNewUserScreen : protected ClsScreen
{
private:
	static void _ReadUserInfo(clsUser& USer) {

		USer.FirstName = clsInputValidate::ReadString();
		USer.LastName = clsInputValidate::ReadString();
		USer.Email = clsInputValidate::ReadString();
		USer.Phone = clsInputValidate::ReadString();
		USer.Password = clsInputValidate::ReadString();
		USer.Permissions =0;
	}
	static int SetPermissionds() {
		int Permissions =0;

		cout << "Add Full Access For System ?";


	}

};
