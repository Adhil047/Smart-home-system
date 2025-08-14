#include "Radiator.h"
#include <iostream>
#include <string>// used for function like getline()
#include <sstream>// used for stream() function and serialization of the objects
#include "Devicemanager.h"
using namespace std;

Radiator :: Radiator(const string& name) : Device(name, "Radiator"), isOnOff(false), currenttemperature(0), schedule(schedule) {
	istringstream stream(name); //An istringstream object (stream) is created to parse serializedData. This allows the string to be treated as an input stream for serializedData.
	string type;
	stream >> type >> isOnOff >> currenttemperature >> schedule;
}
Radiator :: ~Radiator(){}

string Radiator::getName() const {
	return Device::getName();// Used getter to return "name" from Device class
}
// Coversion of the data object into a serialized string  
string Radiator::serialize() const {
	ostringstream stream;
	stream << "Radiator " << isOnOff << " " << currenttemperature << " " << schedule << ".\n";
	return stream.str();
}
// For performing oneclickaction for radiator class objects
void Radiator::performOneclickaction() {
	cout << ">>> " << getName() << " is now " << (isOnOff ? "{switch on}\n" : "{switch off}\n");
}
void Radiator::displayradiatorMenu() const {
	cout << ">>>>> RADIATOR MENU <<<<< \n";
	cout << " 1. Check On/Off \n 2. Current Temperature \n 3. Set a schedule \n 9. Exit the radiator menu \n";
}
//Quickview - display an overall view for the selected object from devices
string Radiator::quickview() const {
	ostringstream stream;
	stream << ">>> Light " << getName() << " is " << (isOnOff ? " On" : " Off") << " , Temperature : " << currenttemperature << "degree C, Schedule : " << schedule << ". \n";
	return stream.str();
}
//setting the radiator class class as device class name 
void Radiator::setName(const string& name) {
	Device::setName(name);
}
//Deleting a radiator device from the system
void Radiator::deleteDevices() const {
	cout << "Heating device " << getName() << " marked for deletion.\n";
}
//Renaming a radiator device from the system
void Radiator::renameDevices() const {
	cout << "Heating device " << getName() << " can be renamed via manager.\n";
}
//Interacting with the main menu 
void Radiator::interact() {
	system("cls");//used to clear the console screen
	displayradiatorMenu();
	int radiatorinput;
	do {
		cout << "Enter the choice for " << getName() << "or press '9' to exit the menu : \n";
		cin >> radiatorinput;
		//Error handling if the wrong input has been entered by the user for 'Radiator' menu choice
		if (cin.fail()) {
			cout << ">>> Invalid input has been entered !!! \n";
			cin.clear(); // Resets the error state of the cin stream.
			cin.ignore(numeric_limits<streamsize>::max(), '\n');//Discards characters in the input to a specific limit or until a specified delimiter is found
			continue;
		}
		switch (radiatorinput) {
		case 1: {
			//User can on or off the radiatordevice
			isOnOff = !isOnOff;
			cout << ">>> Radiator is now " << (isOnOff ? "ON." : "OFF") << "\n";
			break;
		}
		case 2: {
			//Set a temperature
			cout << "Enter the temperature : \n";
			cin >> currenttemperature;
			if (cin.fail()) {
				cout << ">>> Invalid input has been entered !!! \n";
				cin.clear();
				cin.ignore(numeric_limits<streamsize>::max(), '\n');
			}
			cout << ">>> The Current Temperature for " << getName() << " is " << currenttemperature <<"degree C. \n";
			break;
		}
		case 3: {
			//Set a schedule
			cout << "Enter the schedule (0:00 - 1:00): \n";
			cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
			getline(cin, schedule); // Used getline so that the entrie line is printed, including spaces
			if (schedule.empty()) {
				cout << ">>> Invalid input has been entered. Default schedule is set to {0:00}. \n";
				schedule = "0:00";
			}
			else {
				cout << ">>> Schedule has been set as " << schedule << ". \n";
			}
			break;
		}
		case 4: {// Deleting the radiator device 
			DeviceManager Deviceman;
			Deviceman.deleteDevices(getName());
		}
		case 5: {// Updating the radiator device name
			cout << ">>> Updated " << getName() << " name to :" << name << " .\n ";
		}
		case 9: {//Exiting the radiator menu back to the main menu 
			cout << ">>> Exiting the Radiator Menu. \n";
			system("cls");
			return;
		}
		default:// If invalid input is entered, then mentions it and continues the radiator menu
			cout << "Invalid Input has been entered. \n";
			continue;
		}
	} while(radiatorinput != 9);
}

//TESTING FOR RADIATOR MENU
/*
* >>>>> RADIATOR MENU <<<<<
 1. Check On/Off
 2. Current Temperature
 3. Set a schedule
 9. Exit the radiator menu
Enter the choice for Kitchenor press '9' to exit the menu :
1
>>> Radiator is now ON.
Enter the choice for Kitchenor press '9' to exit the menu :
2
Enter the temperature :
23
>>> The Current Temperature for Kitchen is 23degree C.
Enter the choice for Kitchenor press '9' to exit the menu :
3
Enter the schedule (0:00 - 1:00):
0:00 - 7:00
>>> Schedule has been set as 0:00 - 7:00.
Enter the choice for Kitchenor press '9' to exit the menu :
1
>>> Radiator is now OFF
***********************************************************
* >> one clickaction
* >>> Kitchen is now {switch off}
* >> quickview
* >>> Light Kitchen is  Off , Temperature : 23degree C, Schedule : 0:00 - 7:00.
*/