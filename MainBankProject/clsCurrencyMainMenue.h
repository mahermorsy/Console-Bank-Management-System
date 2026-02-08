#pragma once
#include "ClsScreen.h"
#include "clsInputValidation.h"
#include "clsCurrencyList.h"
#include "clsFinCurrency.h"
#include "clsUpdateCurrencyRate.h"
#include "clsCurrencyCalculator.h"

class clsCurrencyMainMenue : protected ClsScreen
{
private:
	enum ScreenChoice{EnListCurrency = 1 , EnFindCurrency = 2 ,
	EnUpdateRate = 3 , EnCurrencyCalculator = 4 , EnMainMenue = 5};
	static int _ReadCurrencyChoices() {
		cout << "\t\t\t\tEnter Choice From [1] , [5] ? ";
		int Choice = 
		clsInputValidate::ReadIntNumberBetween(1, 5, "\t\t\t\tInvalid Input ,Choose Number Between [1] , [5]");
		return Choice;
	}
	static void _ListCurrencyScreen() {

		clsCurrencyList::ShowCurrencyListScreen();
		//cout << "\t\t\t\tListCurrency \n";
	}
	static void _FindCurrencyScreen() {
		//cout << "\t\t\t\tFind Currency \n";
		clsFinCurrency::ShowFindCurrencyScreen();
	}
	static void _UpdateRateScreen() {
		//cout << "\t\t\t\tUpdate Rate \n";
		clsUpdateCurrencyRate::ShowUpdateCurrencyRate();
	}
	static void _CurrencyCalculatorScreen() {
		//cout << "\t\t\t\tCurrency Calculator \n";
		clsCurrencyCalculator::ShowCalculatorScreen();
	}
	static void _GoBackToCurrencyMainScreen() {

		cout << "\t\t\t\tPress To GO Back To Currency Main Menue ...... ";
		system("pause>0");
		ShowCurrencyMainScreen();
	}
	static void _GoBackToMainMenueScreen() {

		cout << "\t\t\t\tPress To GO Back To Main Menue Screen...... ";
	}

	static void PerformCurrencyChoice(ScreenChoice Choice) {
		switch (Choice)
		{
		case clsCurrencyMainMenue::EnListCurrency:
			system("cls");
			_ListCurrencyScreen();
			_GoBackToCurrencyMainScreen();
			break;
		case clsCurrencyMainMenue::EnFindCurrency:
			system("cls");
			_FindCurrencyScreen();
			_GoBackToCurrencyMainScreen();
			break;
		case clsCurrencyMainMenue::EnUpdateRate:
			system("cls");
			_UpdateRateScreen();
			_GoBackToCurrencyMainScreen();
			break;
		case clsCurrencyMainMenue::EnCurrencyCalculator:
			system("cls");
			_CurrencyCalculatorScreen();
			_GoBackToCurrencyMainScreen();
			break;
		case clsCurrencyMainMenue::EnMainMenue:
			system("cls");
			_GoBackToMainMenueScreen();
			break;
		default:
			break;
		}
	}
public:
	static void ShowCurrencyMainScreen() {

		system("cls");
		_DrawScreenHeader("\t\t\tCurrency Main Screen.");

		cout << "\t\t\t\t______________________________________________________\n";
		cout << "\t\t\t\t[1] Currency List .\n";
		cout << "\t\t\t\t[2] Currency Find.\n";
		cout << "\t\t\t\t[3] Update Rate.\n";
		cout << "\t\t\t\t[4] Currency Calculator.\n";
		cout << "\t\t\t\t[5] Main Menue .\n";
		cout << "\t\t\t\t______________________________________________________\n";
		PerformCurrencyChoice(ScreenChoice(_ReadCurrencyChoices()));
	}
};

