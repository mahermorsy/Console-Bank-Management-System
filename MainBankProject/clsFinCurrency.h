#pragma once
#include "ClsScreen.h"
#include "clsCurrency.h" 
#include "clsInputValidation.h"
#include <iomanip>

class clsFinCurrency : protected ClsScreen
{
private:

	enum EnFindBy{EnByCurrenctyCode = 1 , EnByCountryName = 2};

	static void        _PrintCurrencyDeltailsCard(clsCurrency Object) {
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

		return clsCurrency::FindCurrencyByCode(CurrencyCode);
	}
	static clsCurrency _FindByCountryName() {
		cout << "\n";
		cout << "\t\t\t\tEnter Country Name ? ";
		string CountryName = clsInputValidate::ReadString();

		return clsCurrency::FindCurrencyByCounrty(CountryName);

	}
	static int         _ReadFindChoice() {
		cout << "\n\t\t\t\t__________________________________________\n";
		cout << "\t\t\t\tEnter [1] Find By Currency Code.\n\t\t\t\t[2] Find By Country Name ? ";
;		return clsInputValidate::ReadIntNumberBetween( 1,2,"Invalid ,Enter 1 Or 2 ? ");
	}
	static clsCurrency _PerformChoiceFind(EnFindBy FindCurrChoice) {
		switch (FindCurrChoice)
		{
		case clsFinCurrency::EnByCurrenctyCode:
			return _FindByCurrencyCode();
		case clsFinCurrency::EnByCountryName:
			return _FindByCountryName();
		default:
			break;
		}
	}
public:
	static void ShowFindCurrencyScreen() {

		_DrawScreenHeader("\t\t\tFind Currency Screen .");
		clsCurrency Object  = _PerformChoiceFind(EnFindBy (_ReadFindChoice()));
		_PrintCurrencyDeltailsCard(Object);
	}
};