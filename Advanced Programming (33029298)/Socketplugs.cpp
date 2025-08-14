#include "Socketplugs.h"
#include <iostream>
#include <vector>
#include <string>// used for function like getline()
#include <sstream>/ used for stream() function and serialization of the objects
#include "Devicemanager.h"
using namespace std;
Socketplugs :: Socketplugs(const string&name) : Device(name,"Socketplugs"),isOnOff(false),schedule(schedule),sleeptimer(0),liveenergydata(0) {
	istringstream stream(name); //An istringstream object (stream) is created to parse serializedData. This allows the string to be treated as an input stream for serializedData.
	string type;
	stream >> type >> isOnOff >> schedule >> sleeptimer >> liveenergydata;
}
Socketplugs::~Socketplugs() {}
string Socketplugs::getName() const {// Used getter to return "name" from Device class
	return Device::getName();
}
// Coversion of the data object into a serialized string  
string Socketplugs::serialize() const {
	ostringstream stream;
	stream << "Socketplugs " << isOnOff << " " << schedule << " " << sleeptimer << " " << liveenergydata << ".\n";
	return stream.str();
}
void Socketplugs :: displaysocketMenu() const {
	cout << " >>>>>>> SOCKETS AND PLUGS MENU <<<<<<<<<< \n";
	cout << " 1. Check On/Off \n 2. Set a schedule \n 3. Set a sleeptimer \n 4. Live Energy Data \n 5. Historic Energy Data \n 9.Exit the SocketPlug Menu \n";
}
// For performing oneclickaction for socketplugs class objects
void Socketplugs::performOneclickaction() {
	cout << ">>> "<<getName() <<" is now " <<(isOnOff ? "{switch on}\n":"{switch off}\n");
}
//Quickview - display an overall view for the selected object from devices
string Socketplugs::quickview() const {
	ostringstream stream;
	stream << ">>> Socketplugs " << getName() << " is " << (isOnOff ? " On" : " Off") << " , Schedule : " << schedule << ", Sleeptimer : " << sleeptimer << "minutes" << ", LiveEnergyData :" << liveenergydata << "W. \n";
	return stream.str();
}
//setting the socketplug class class as device class name 
void Socketplugs::setName(const string& name) {
	Device::setName(name);
}
//Deleting a socketplug device from the system
void Socketplugs::deleteDevices() const {
	cout << "Heating device " << getName() << " marked for deletion.\n";
}
//Renaming a socketplug device from the system
void Socketplugs::renameDevices() const {
	cout << "Heating device " << getName() << " can be renamed via manager.\n";
}
void Socketplugs::interact() {
	system("cls");//used to clear the console screen
	displaysocketMenu();
	int socketinput;
	do {
		cout << "Enter the choice for " << getName() << " or press '9' to exit the Socket and plug menu : \n";
		cin >> socketinput;
		//Error handling if the wrong input has been entered by the user for 'Socketplugs' menu choice
		if (cin.fail()) {
			cout << ">>> Invalid input has been entered !!! \n";
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			continue;
		}
		switch (socketinput) {
		case 1: {
			//User can on or off the device
			isOnOff = !isOnOff;
			cout << ">>> Socket/Plug is now " << (isOnOff ? "ON." : "OFF") << "\n";
			break;
		}
		case 2: {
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
		case 3: {
			int hours = 0;
			int minutes = 0;
			int seconds = 0;
			// Input for hours
			cout << "Set the sleeptime (hours): ";
			cin >> hours;
			if (cin.fail() || hours < 0) {
				cout << ">>> Invalid input has been entered for hours. Setting back to default value {0}.\n";
				hours = 0;
				cin.clear();
				cin.ignore(numeric_limits<streamsize>::max(), '\n');
			}
			// Input for minutes
			cout << "Set the sleeptime (minutes): ";
			cin >> minutes;
			if (cin.fail() || minutes < 0 || minutes >= 60) {
				cout << ">>> Invalid input has been entered for minutes. Setting back to default value {0}.\n";
				minutes = 0;
				cin.clear();
				cin.ignore(numeric_limits<streamsize>::max(), '\n');
			}
			// Input for seconds
			cout << "Set the sleeptime (seconds): ";
			cin >> seconds;
			if (cin.fail() || seconds < 0 || seconds >= 60) {
				cout << ">>> Invalid input has been entered for seconds. Setting back to default value {0}.\n";
				seconds = 0;
				cin.clear();
				cin.ignore(numeric_limits<streamsize>::max(), '\n');
			}
			//Calculating the total time
			sleeptimer = hours*60 + minutes + (seconds >= 30 ? 1:0); // Rounding up the seconds to the nearest minute.
			cout << "Sleeptime in "<< hours <<" hours "<< minutes << " minutes " << seconds << " seconds. \n";
			cout << ">>> Sleeptimer for "<< getName() << " is :" << sleeptimer << "minutes.\n";
			break;
		}
		case 4: {
			//Give detials for the data to be entered
			cout << ">>>> LIVE ENERGY USAGE <<<< \n";
			cout << "Enter the live energy : ";
			cin >> liveenergydata;
			if (cin.fail()) {
				cout << "Invalid input has been entered. \n";
				cin.clear();
				cin.ignore(numeric_limits<streamsize>::max(), '\n');
			}
			historicenergydata.emplace_back(liveenergydata); // data is then add into the historicenergydata vector
			break;
		}
		case 5: {
			cout << ">>>> HISTORIC ENERGY USAGE <<<<< \n";
			for (const auto& data : historicenergydata) {
				cout << ">>> Energy uasge for " << getName() << " is " << data << " W. \n";
			}
			break;
		}
		case 6: { // Deleting the socketplug device 
			DeviceManager Deviceman;
			Deviceman.deleteDevices(getName());
		}
		case 7: {// Updating the socketplug device name
			cout << ">>> Updated " << getName() << " name to :" << name << " .\n ";
		}
		case 9: { //Exiting the socketplug menu back to the main menu 
			cout << ">>> Exiting this menu, back to the main menu !! \n";
			system("cls");
			return;
		}
		default:// If invalid input is entered, then mentions it and continues the socketplug menu
			cout << ">>> Invalid input has been entered !! \n";
			continue;
		}
	} while( socketinput != 9);
}

//TESTING FOR SOCKETPLUGS MENU
/*Enter the choice for Upstairs or press '9' to exit the Socket and plug menu :
1
>>> Socket/Plug is now ON.
Enter the choice for Upstairs or press '9' to exit the Socket and plug menu :
2
Enter the schedule (0:00 - 1:00):
0:00 - 10:00
>>> Schedule has been set as 0:00 - 10:00.
Enter the choice for Upstairs or press '9' to exit the Socket and plug menu :
3
Set the sleeptime (hours): 1
Set the sleeptime (minutes): 22
Set the sleeptime (seconds): 22
Sleeptime in 1 hours 22 minutes 22 seconds.
>>> Sleeptimer for Upstairs is :82minutes.
Enter the choice for Upstairs or press '9' to exit the Socket and plug menu :
4
>>>> LIVE ENERGY USAGE <<<<
Enter the live energy : 12
Enter the choice for Upstairs or press '9' to exit the Socket and plug menu :
4
>>>> LIVE ENERGY USAGE <<<<
Enter the live energy : 23
Enter the choice for Upstairs or press '9' to exit the Socket and plug menu :
5
>>>> HISTORIC ENERGY USAGE <<<<<>>> Energy uasge for Upstairs is 12 W.
>>> Energy uasge for Upstairs is 23 W.
*************************************************************************************************
* >> one click action
* >>> Upstairs is now {switch on}
* >> quickview
* >>> Socketplugs Upstairs is  On , Schedule : 0:00 - 10:00, Sleeptimer : 82minutes, LiveEnergyData :23W.
*/