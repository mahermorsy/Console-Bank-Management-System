#pragma once
#include "ClsScreen.h"
#include "clsCurrency.h"
#include <iomanip>

class clsCurrencyList : protected ClsScreen
{
private:

	static void _PrintCurrencyDeltailsCard(clsCurrency Object) {

		cout << "\t|" << left << setw(30) << Object.Country();
		cout << "\t|" << left << setw(12) << Object.CurrencyCode();
		cout << "\t|" << left << setw(39) << Object.CurrencyName();
		cout << "\t|" << left << setw(12) << Object.Rate() << endl;
	}

public:
	static void ShowCurrencyListScreen() {

		vector<clsCurrency>Vect = clsCurrency::GetAllCurrenciesRates();
		string Tiltel = "\t\t\t\t[" + to_string(Vect.size()) +"] Currency.";
		_DrawScreenHeader("\t\t\tCurrencies List Screen." , Tiltel);

		cout << "\n\t____________________________________________________________________________________________________________\n";
		cout << "\t|" << left << setw(30) << "Country";
		cout << "\t|" << left << setw(12) << "Curr.Code";
		cout << "\t|" << left << setw(39) << "Curr.Name";
		cout << "\t|" << left << setw(12) << "Rate (1$) "<< endl;
		cout << "\n\t____________________________________________________________________________________________________________\n";
		if (Vect.size() == 0) {
			cout << "No Record For Currencies Yet.";
		}
		else{
			for (clsCurrency & Objects : Vect) {

				_PrintCurrencyDeltailsCard(Objects);

			}
		}
		cout << "\n\t____________________________________________________________________________________________________________\n";
	}
};

