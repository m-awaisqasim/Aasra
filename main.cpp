#include <iostream>
#include "ModuleA.cpp"
#include "ModuleB.cpp"
#include "ModuleC.cpp"
using namespace std;

int main(){
    int choice;
    moduleA::InsuranceSystem& insurance =moduleA::sharedSystem();
    moduleC::PayoutManager& payouts =moduleC::sharedManager();

    do{
        cout << "\n\n========================================";
        cout << "\n          KISAAN AASRA SYSTEM";
        cout << "\n========================================";

        cout << "\n1. Farmer and Policy Management";
        cout << "\n2. Weather Analysis and Automatic Payout";
        cout << "\n3. View Payout Transaction History";
        cout << "\n4. View Insurer Performance Report";
        cout << "\n0. Exit";

        cout << "\n\nEnter your choice: ";
        cin >> choice;

        switch (choice){
            case 1:
                insurance.menu();
                break;

            case 2:
                integratedWeatherToPayout();
                break;

            case 3:
                payouts.showHistory();
                break;

            case 4:
                payouts.showReport();
                break;

            case 0:
                cout << "\nThank you for using Kisaan Aasra!";
                cout << "\nExiting the system...\n";
                break;

            default:
                cout << "\nInvalid choice! Please try again.\n";
        }
    } while (choice != 0);

    return 0;
}
