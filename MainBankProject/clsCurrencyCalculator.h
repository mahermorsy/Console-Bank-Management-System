#pragma once
#include "ClsScreen.h"
#include "clsCurrency.h"  
#include "clsInputValidation.h" 

class clsCurrencyCalculator : protected ClsScreen
{
private:
	static void   _PrintCurrencyDeltailsCard(clsCurrency Object , string Message) {

		cout << "\t\t\t\t " << Message<< ".\n";
		cout << "\t\t\t\t__________________________________________________\n";

		cout << "\t\t\t\t|Country        : " << Object.Country() << endl;
		cout << "\t\t\t\t|Currency  Code : " << Object.CurrencyCode() << endl;
		cout << "\t\t\t\t|Currency Name  : " << Object.CurrencyName() << endl;
		cout << "\t\t\t\t|Rate (1$)      : " << Object.Rate() << endl;

		cout << "\t\t\t\t__________________________________________________\n";
	}
	static  float _ReadAmount() {
		cout << "Enter Amount : ";
		float Amount = clsInputValidate::ReadFloatNumber();
		return Amount;
	}
	static clsCurrency _CurrencyCode(string Message) {
	
		cout << Message ;
		string CurrencyCode1 = clsInputValidate::ReadString();
		while (!clsCurrency::IsCurrencyExists(CurrencyCode1)) {
			cout << "Invalid Currency Code. ,\nEnter Valid Currency :";
			CurrencyCode1 = clsInputValidate::ReadString();
		}
		clsCurrency Object1 = clsCurrency::FindCurrencyByCode(CurrencyCode1);
		return Object1;
	}

	static void _CurrencyExchange(float Amount , clsCurrency CurrencyFrom , clsCurrency CurrencyTo) {


		_PrintCurrencyDeltailsCard(CurrencyFrom ," Convert From" );
		float ExchangedAmountToUSD = CurrencyFrom.ConvertToUSD(Amount);
		cout << Amount << CurrencyFrom.CurrencyCode() << " = " << ExchangedAmountToUSD << " $ .\n";

		if (CurrencyTo.CurrencyCode() == "USD") {

			return;
		}

		cout << "Converting From USD To \n";
		_PrintCurrencyDeltailsCard(CurrencyTo , " To");
		float ExchangedAmountToCurrencyto = CurrencyFrom.ConvertToAnotherCurrency(Amount , CurrencyTo);
		cout << Amount << CurrencyFrom.CurrencyCode() << " = " << ExchangedAmountToCurrencyto << CurrencyTo.CurrencyCode()  <<"\n";

	}
public:
	static void ShowCalculatorScreen() {

		_DrawScreenHeader("\t\t\tCalculator Screen.");

		char Answer = 'y';

		while (tolower(Answer) == 'y'){

			system("cls");

			clsCurrency CurrencyFrom = _CurrencyCode("Enter Currency Code To Exchange From : ");
			clsCurrency CurrencyTo = _CurrencyCode("Enter Currency Code To Exchange To : ");
			float Amount = _ReadAmount();
			_CurrencyExchange(Amount, CurrencyFrom , CurrencyTo);
			Answer = clsInputValidate::Readchar("Do You Want To Perform Another Calculate ? ");

		}
		
	}
};

