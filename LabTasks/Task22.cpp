#include <string>
#include <iostream>
#include <iomanip>
using namespace std;

int main(int argc, char* argv[]) {
	double d = 1.234;
	cout << " Nr Oct  Hex String  Fixed     Scientific " << endl;
	for (int k = 1; k < 11; k++)
	{
		cout << dec << right << setfill(' ') << noshowbase << setw(3) << k;
		cout << oct << showbase << setfill('0') << setw(4) << k;
		cout << hex << showbase << nouppercase << setfill(' ') << setw(4) << k << " ";
		cout << left << setfill('+') << setw(8) << string(k % 5 + 1, '*') << " ";
		cout << fixed << showpos << setfill(' ') << setw(8) << setprecision(3) << d << " ";
		cout << scientific << noshowpos << uppercase << setw(10) << setprecision(3) << d;
		d = d * -2;

		cout << endl;
	}


    for (int k = 1; k < 11; k++)
	{
		cout << dec << right << noshowbase << setfill(' ') << setw(2) << k << " ";
		cout << oct << showbase << setfill(' ') << setw(3) << k << " ";
		cout << hex << showbase << nouppercase << setfill(' ') << setw(3) << k << " ";
		cout << left << setfill('+') << setw(7) << string(k % 5 + 1, '*') << " ";
		cout << fixed << showpos << internal << setfill(' ') << setw(9) << setprecision(3) << d << " ";
		cout << scientific << noshowpos << uppercase << setfill(' ') << setw(10) << setprecision(3) << d;
		d = d * -2;

		cout << endl;
	}


	for (int k = 1; k < 11; k++)
	{
		cout << std::setw(3)  << right << dec << k;
		cout << std::setw(4)  << right << showbase << oct << k;
		cout << std::setw(5)  << right << hex << nouppercase << k << " ";
		cout << std::setw(7)  << left  << setfill('+') <<  string(k % 5 + 1, '*')  << " ";
		cout << std::setw(9)  << right << setfill(' ') << fixed << internal << showpos << setprecision(3) << d;
		cout << std::setw(11) << uppercase << right << noshowpos << setprecision(3) << scientific << d;
		d = d*-2;
		
		cout << endl;
	}
	return 0;
}

