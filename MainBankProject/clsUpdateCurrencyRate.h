#pragma once
#include "ClsScreen.h"
#include "clsCurrency.h"  
#include "clsFinCurrency.h"  
#include "clsInputValidation.h" 

class clsUpdateCurrencyRate : protected ClsScreen
{
private:

	static void   _PrintCurrencyDeltailsCard(clsCurrency Object) {
		cout << "\t\t\t\tCurrency Card.\n";
		cout << "\t\t\t\t__________________________________________________\n";

		cout << "\t\t\t\t|Country        : " << Object.Country() << endl;
		cout << "\t\t\t\t|Currency  Code : " << Object.CurrencyCode() << endl;
		cout << "\t\t\t\t|Currency Name  : " << Object.CurrencyName() << endl;
		cout << "\t\t\t\t|Rate (1$)      : " << Object.Rate() << endl;
		cout << "\t\t\t\t__________________________________________________\n";
	}
	static clsCurrency _FindByCurrencyCode() {
		cout << "\n";
		cout << "\t\t\t\tEnter Currency Code ? ";
		string CurrencyCode = clsInputValidate::ReadString();
		while (!clsCurrency::IsCurrencyExists(CurrencyCode)) {
			cout << "No Currency Found For " << CurrencyCode << " Code ,\nEnter Valid Currency Code ? ";
			CurrencyCode = clsInputValidate::ReadString();
		}
		return clsCurrency::FindCurrencyByCode(CurrencyCode);
	}
	static  float _ReadNewRate() {
		cout << "Enter New Rate ? ";
		float NewRate = clsInputValidate::ReadFloatNumber();
		return  NewRate;
	}

public:
	static void ShowUpdateCurrencyRate() {

		_DrawScreenHeader("\t\t\tUpdate Screen.");

		clsCurrency CurrencyObject = _FindByCurrencyCode();
		_PrintCurrencyDeltailsCard(CurrencyObject);

		char Choice = clsInputValidate::Readchar("Sure To Perform Currency Rate Update ? ");

		if (tolower(Choice) == 'y') {
	
			CurrencyObject.UpdateRate(_ReadNewRate());
			cout << "Rate Updated .\n";
			_PrintCurrencyDeltailsCard(CurrencyObject);
		}
		else {
			cout << "Update Currency Rate Cancelled .\n ";
		}
	}
};

