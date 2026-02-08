#pragma once
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include "ClsString.h"


using namespace std;

class clsCurrency {

private:
    enum EnMode { EnEmptyMode = 0, EnUpdateMode = 1 };
    EnMode _Mode;
    string _Counrty;
    string _CurrencyCode;
    string _CurrencyName;
    float  _Rate;


    static clsCurrency _ConvertLineToCurrencyObj(string Line, string Delim = "#//#") {
    
        vector<string>CurrencyObj = clsString::Splitstatic(Line , Delim);

        /*
        clsCurrency Object (EnMode::EnUpdateMode, "", "", "", 0);

        Object._Counrty = CurrencyObj[0];
        Object._CurrencyCode = CurrencyObj[1];
        Object._CurrencyName = CurrencyObj[2];
        Object._Rate = stod(CurrencyObj[3]); */

        return clsCurrency(EnMode::EnUpdateMode , CurrencyObj[0] , CurrencyObj[1] , CurrencyObj[2] , stod(CurrencyObj[3]));

    }
    static string _ConvertCurrencyObjectToLine(clsCurrency Object, string Delim = "#//#") {

        string Line = Object.Country() + Delim
            + Object.CurrencyCode() + Delim
            + Object.CurrencyName() + Delim
            + to_string(Object.Rate()) + Delim;  

              return Line;
    }
    static vector<clsCurrency> _LoadCurrencyDataFromFile() {

        vector<clsCurrency>CurrencyVect;
        string line = "";

        fstream CurrencyFile;
        CurrencyFile.open("Currencies.txt", ios::in);

        if (CurrencyFile.is_open()) {

            while (getline(CurrencyFile, line)) {

                CurrencyVect.push_back(_ConvertLineToCurrencyObj(line));
            }
            CurrencyFile.close();
        }
        return CurrencyVect;
    }
    static void _SaveCurrencyDataFromVectToFile(vector<clsCurrency>&Vect) {

        fstream CurrencyFile;

        CurrencyFile.open("Currencies.txt", ios::out);

        if (CurrencyFile.is_open()) {

            for (clsCurrency& Object : Vect) {

                CurrencyFile << _ConvertCurrencyObjectToLine(Object) << endl;
            }
            CurrencyFile.close();
        }
    }
    void _Update() {

        vector<clsCurrency>vect = _LoadCurrencyDataFromFile();

        for (clsCurrency& Items : vect) {

            if (Items.CurrencyCode() == _CurrencyCode) {

                Items = *this;

                break;
            }
        }
        _SaveCurrencyDataFromVectToFile(vect);
    }
    static clsCurrency _GetEmptyObject() {
        return clsCurrency(EnMode::EnEmptyMode, "", "", "",0);
    }

public:
    clsCurrency(EnMode Mode, string Counrty, string CurrencyCode, string CurrencyName, float Rate) {
        _Mode = Mode;
        _Counrty = Counrty;
        _CurrencyCode = CurrencyCode;
        _CurrencyName = CurrencyName;
        _Rate = Rate;
    }

    static vector<clsCurrency> GetAllCurrenciesRates() {

        return _LoadCurrencyDataFromFile();
    }

    bool IsEmpty() {
        return (_Mode == EnEmptyMode);
    }

    string Country() {
        return _Counrty;
    }

    string CurrencyCode() {
        return _CurrencyCode;
    }

    string CurrencyName() {
        return _CurrencyName;
    }

    void UpdateRate(float NewRate) {
        _Rate = NewRate;
        _Update();
    }

    float Rate() {
        return _Rate;
    }

    static clsCurrency FindCurrencyByCode(string CurrencyCode) {

        vector<clsCurrency>vect = _LoadCurrencyDataFromFile();

        CurrencyCode = clsString::UpperAllString(CurrencyCode);

        for (clsCurrency& Items : vect) {

            if (Items.CurrencyCode() == CurrencyCode) {

                return Items;

            }
        }
        return _GetEmptyObject();
    }

    static clsCurrency FindCurrencyByCounrty(string Country) {
        Country = clsString::UpperAllString(Country);

        vector<clsCurrency>vect = _LoadCurrencyDataFromFile();

        for (clsCurrency& Items : vect) {

            if (clsString::UpperAllString(Items.Country()) == Country) {

                return Items;

            }
        }
        return _GetEmptyObject();
    }

    static bool IsCurrencyExists(string CurrencyCode) {

        clsCurrency Object = FindCurrencyByCode(CurrencyCode);

        return (!Object.IsEmpty());
    }

    static void PrintCurrencyCard(clsCurrency Object) {

        cout << " __________________________________________________\n";
        cout << "Country       : " << Object.Country() << endl;
        cout << "Currency Code : " << Object.CurrencyCode() << endl;
        cout << "Currency Name : " << Object.CurrencyName() << endl;
        cout << "Rate          : " << Object.Rate() << endl;
        cout << " __________________________________________________\n";

    }

    float ConvertToUSD(float Amount) {
  
        return Amount / Rate();
    }

    float ConvertToAnotherCurrency(float Amount , clsCurrency Object) {

        float ExchangedToUSD = ConvertToUSD(Amount);

        if (Object.CurrencyCode() == "USD" || CurrencyCode() == "USD") {

            return ExchangedToUSD;
        }
        return ExchangedToUSD * Object.Rate();
    }
};



