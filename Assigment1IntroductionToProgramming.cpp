//import of the libraries
#include<stdio.h>
#include<tchar.h>
#include<string>
#include<conio.h>
#include<iostream>
#include<ctime>
#include <limits>

using namespace std; //allows us not to write std all the time, just a standart

int calc(string op, int x, int y); //function delaration

int main() {

	cout << "Calculator" << endl;

	while (true) {
		cout << "---" << endl; //output
		cout << "Choose(+, -, *, /): "; //output

		string calcOperator = "+"; //creating a string variable
		int num1, num2 = 0; //variables to save 2 numbers

		cin >> calcOperator; //input to save the user's operator in calcOperator variable

		//if the input is invalid
		if (calcOperator != "+" && calcOperator != "-" && calcOperator != "*" && calcOperator != "/") {
			cout << "Invalid operator" << endl;
			continue; //here we go to the next iteration of the loop to start the program again
		}



		cout << "Fist number: "; //output
		cin >> num1; //input
		//if it's not a number 
		if (cin.fail()) {
			cout << "Invalid input" << endl; //message for the user
			cin.clear(); //resets the stream�s error state
			cin.ignore(numeric_limits<streamsize>::max(), '\n'); //discards everything left in the input buffer
			continue; //here we go to the next iteration of the loop to start the program again
		}

		cout << "Second number: "; //output
		cin >> num2; //input
		//if it's not a number 
		if (cin.fail()) {
			cout << "Invalid input" << endl; //message for the user
			cin.clear(); //resets the stream�s error state
			cin.ignore(numeric_limits<streamsize>::max(), '\n'); //discards everything left in the input buffer
			continue; //here we go to the next iteration of the loop to start the program again
		}

		//When we've got the operator and 2 numbers we envoke the calc function to get the values and output them
		cout << "Result: " << calc(calcOperator, num1, num2) << endl;


	}

	system("pause"); //pausing the system 

	return 0; //we return 0 to show that the app works perfectly
}

int calc(string op, int x, int y) {
	//Based on the operator we calculate and return the value
	if (op == "+") {
		return x + y;
	}
	else if (op == "-") {
		return x - y;
	}
	else if (op == "*") {
		return x * y;
	}
	else if (op == "/") {
		return x / y;
	}
}