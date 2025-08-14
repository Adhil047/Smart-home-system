#include "Heating.h"
#include <iostream>
#include <string>// used for function like getline()
#include <sstream>// used for stream() function and serialization of the objects
#include <ctime> //time(nullptr)
#include "Devicemanager.h"
using namespace std;

Heating :: Heating(const string& name) : Device(name, "Heating"), isOnOff(false), schedule(schedule), starttime(0), currenttime(0) {//Deserialize constructor
	istringstream stream(name); //An istringstream object (stream) is created to parse serializedData. This allows the string to be treated as an input stream for serializedData.
	string type;
	stream >> type >> isOnOff >> schedule ;
}
Heating :: ~Heating() {}

string Heating::getName() const {// Used getter to return "name" from Device class
	return Device::getName();
}
// Coversion of the data object into a serialized string  
string Heating::serialize() const {
	ostringstream stream;
	stream << "Heating " << isOnOff << " " << schedule << ".\n";
	return stream.str();//returns the serialized string
}
// For performing oneclickaction for heating class objects
void Heating :: performOneclickaction() {
	isOnOff = !isOnOff;
	cout << ">>> Heating thermostat is now " << (isOnOff ? "ON." : "OFF") << "\n";
}
//Quickview - display an overall view for the selected object from devices
string Heating::quickview() const {
	ostringstream stream;
	stream << ">>> Heating " << getName() << " is " << (isOnOff ? " On" : " Off") << " , Schedule : " << schedule << "\n";
	return stream.str();
}
//Displaying the Menu
void Heating :: displayheatingMenu() const {
	cout << " >>>>>> HEATING THERMOSTAT <<<<<< \n";
	cout << " 1. Check On/Off \n 2. Schedule a time \n 3. Check Heating boost (1 hour) \n 9. Exit the Heating Thermostat Menu. \n";
}
//setting the heating class class as device class name 
void Heating::setName(const string& name) {
	Device::setName(name);
}
//Deleting a heating device from the system
void Heating::deleteDevices() const {
	cout << "Heating device " << getName() << " marked for deletion.\n";
}
//Renaming a heating device from the system
void Heating::renameDevices() const {
	cout << "Heating device " << getName() << " can be renamed via manager.\n";
}
//Interacting with the main menu
void Heating::interact() {
	system("cls");//used to clear the console screen
	displayheatingMenu();
	int heatinginput;
	do {
		cout << "Enter the choice for " << getName() << " or press '9' to exit the menu : ";
		cin >> heatinginput;
		//Error handling if the wrong input has been entered by the user for 'Heating Thermostat' menu choice
		if (cin.fail()) {
			cout << ">>> Invalid Input has been entered. \n";
			cin.clear();
			cin.ignore(numeric_limits<streamsize> ::max(), '\n');
			continue;
		}
		switch (heatinginput) {
		case 1: {
			//User can on or off the heatingdevice
			isOnOff = !isOnOff;
			cout << ">>> Heating thermostat is now " << (isOnOff ? "ON." : "OFF") << "\n";
			break;
		}
		case 2: {
			// Schedule a session
			cout << "Enter the schedule (0:00 - 1:00): \n";
			cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
			getline(cin, schedule); // Used getline so that the entire line is printed, including spaces

			if (schedule.empty()) {
				cout << ">>> Invalid input has been entered. Default schedule is set to {0:00}. \n";//If invalid input has been entered, default value will be inputted instead, user can rewrite it but have to do this menu all again
				schedule = "0:00";
			}else {

				cout << ">>> Schedule has been set as " << schedule << ". \n";
			}
			break;
		}
		case 3: {
			//To check the heating boost is activated for a hour or more 
			if (schedule == "0:00") { // Check if a valid schedule is set before proceeding
				cout << ">>> Please set a valid schedule before activating the heating boost. \n";
				break;
			}
			starttime = time(nullptr); //time is set as null
			currenttime = time(nullptr); //time is set as null
			double elaspedtime;
			if (!isOnOff) {
				isOnOff = true;
				cout << ">>> Heating Boost has been activated for an hour. \n";
			}else{
				elaspedtime = difftime(currenttime,starttime);//difftime()- used to calculate the difference between two time_t values
				if (elaspedtime > 3600) {
					isOnOff = false;
					cout << ">>> Heating Boost has been deactivated after an hour.\n";
				}
				else {
					//To calculate and display the remaining time for a heating boost, assuming the total duration is 3600 seconds
					int remainingtime = static_cast<int>(3600-elaspedtime); //static_cast - cast double into int
					cout << ">>> Heating Boost is still active. Time remaining: " << remainingtime / 60 << " minutes and " << remainingtime % 60 << " seconds. \n";
				}
			}
			break;
		}
		case 4: {// Deleting the heating device 
			DeviceManager Deviceman; // Object instantiation
			Deviceman.deleteDevices(getName());//delete function is specified in the DeviceManager
		}
		case 5: {// Updating the heating device name
			cout << ">>> Updated " << getName() << " name to :" << name << " .\n ";
		}
		case 9: {
			//Exiting the light menu back to the main menu 
			cout << ">>> Exiting the  Heating Thermostat Menu.\n";
			system("cls");
			return;
		}
		default:// If invalid input is entered, then mentions it and continues the heating menu
			cout << ">>> Invalid Input has been entered, Please try again. \n";
			continue;
		}
	}while(heatinginput !=9);

}

//TESTING FOR HEATING THERMOSTAT
/* 
 >>>>>> HEATING THERMOSTAT <<<<<<
 1. Check On/Off
 2. Schedule a time
 3. Check Heating boost (1 hour)
 9. Exit the Heating Thermostat Menu.
Enter the choice for Guestroom or press '9' to exit the menu : 1
>>> Heating thermostat is now ON.
Enter the choice for Guestroom or press '9' to exit the menu : 2
Enter the schedule (0:00 - 1:00):
2:00 - 3:00
>>> Schedule has been set as 2:00 - 3:00.
Enter the choice for Guestroom or press '9' to exit the menu : 3
>>> Heating Boost is still active. Time remaining: 60 minutes and 0 seconds.
Enter the choice for Guestroom or press '9' to exit the menu : 2
Enter the schedule (0:00 - 1:00):
0:00 - 3:00
>>> Schedule has been set as 0:00 - 3:00.
Enter the choice for Guestroom or press '9' to exit the menu : 3
>>> Heating Boost is still active. Time remaining: 60 minutes and 0 seconds.
Enter the choice for Guestroom or press '9' to exit the menu : 1
>>> Heating thermostat is now OFF
Enter the choice for Guestroom or press '9' to exit the menu : 3
>>> Heating Boost has been activated for an hour.
****************************************************************************************
>> used another example
>> one click action 
>>> Heating thermostat is now OFF
>> Quickview
>>> Guestroom is  On , Schedule : 1:00 - 2:20
*/