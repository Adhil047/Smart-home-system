#include "Light.h" 
#include <iostream>
#include <string> // used for function like getline()
#include <sstream> // used for stream() function and serialization of the objects
#include "Devicemanager.h" 
using namespace std;
Light::Light(const string& name) : Device(name,"Light"), isOnOff(false), brightness(50), sleeptimer(0) { //Deserialize constructor
	istringstream stream(name); //An istringstream object (stream) is created to parse serializedData. This allows the string to be treated as an input stream for serializedData.
	string type;
	stream >> type >> isOnOff >> brightness >> sleeptimer;
}
Light::~Light() {} 
// Coversion of the data object into a serialized string  
string Light::serialize() const {
	ostringstream stream;
	stream << "Light " << isOnOff << " " << brightness << " " << sleeptimer << ".\n";
	return stream.str(); //returns the serialized string
}
string Light::getName() const {
	return Device::getName();  // Used getter to return "name" from Device class
}
// For performing oneclickaction for light class objects
void Light :: performOneclickaction() {
	isOnOff = !isOnOff; 
	cout << "Toggling light" << getName() << " is now " << (isOnOff ? "ON." : "OFF." )<< "\n";
}
//Quickview - display an overall view for the selected object from devices
string Light::quickview() const {
	ostringstream stream;
	stream << ">>> Light " << getName() << " is " << (isOnOff ? " On":" Off") << " , Brightness : " << brightness << "%, Sleeptimer : " << sleeptimer <<" minutes. \n";
	return stream.str();
}
//Displaying the Menu
void Light::displaylightMenu() const {
	cout << ">>>>>>>>>>>>>>> LIGHT MENU <<<<<<<<<<<<<<<<<<<\n";
	cout << " 1. Check ON/OFF\n 2. Adjust Brightness\n 3. Sleeptimer \n 9. To Exit Menu\n";
}
//setting the light class class as device class name 
void Light::setName(const string& name) {
	Device::setName(name);
}
//Deleting a light device from the system
void Light::deleteDevices() const {
	cout << "Heating device " << getName() << " marked for deletion.\n";
}
//Renaming a light device from the system
void Light::renameDevices() const {
	cout << "Heating device " << getName() << " can be renamed via manager.\n";
}
//Interacting with the main menu 
void Light::interact() {
	system("cls"); //used to clear the console screen
	int lightinput;
	do {
		displaylightMenu();
		cout << "Enter your choice for " << getName() << " OR select '9' to exit: \n";
		cin >> lightinput;
		//Error handling if the wrong input has been entered by the user for 'Light' menu choice
		if (cin.fail()) {
			cout << ">>> Invalid input has been entered !!! \n";
			cin.clear(); // Resets the error state of the cin stream.
			cin.ignore(numeric_limits<streamsize>::max(), '\n'); //Discards characters in the input to a specific limit or until a specified delimiter is found
			continue;
		}
		switch (lightinput) { 
		case 1:
		{
			//User can on or off the lightdevice
			isOnOff = !isOnOff;
			cout << ">>> Light is now" << (isOnOff ? "On" : "Off") << ".\n"; //Used (if-then-else) function
			break;
		} 
		case 2 :
		{
			//User can enter the brightness level for the light device
			cout << "Enter the brightness level :";
			cin >> brightness;
			if (brightness < 0) brightness = 0; // if brightness is less than 0 (-3), then brightness is set as 0 
			if (brightness > 100) brightness = 100;// if brightness is more than 100 (124), then brightness is set as 100 
			if (cin.fail()) {
				cout << ">>> Invalid input has been entered. Setting back to default brightness {50}.\n"; // Error Handling - if an invalid input has been entered, then brightness is set as default value.
				brightness = 50;
				cin.clear();
				cin.ignore(numeric_limits<streamsize>::max(), '\n');
			}
			cout << ">>> Brightness is :" << brightness << " %\n";
			break;
		}
		case 3:
		{
			int hours = 0;
			int minutes = 0;
			int seconds = 0;
			// Input for hours
			cout << "Set the sleeptime (hours): ";
			cin >> hours;
			if (cin.fail() || hours < 0) { //Error Handling for hours
				cout << ">>> Invalid input has been entered for hours. Setting back to default value {0}.\n";
				hours = 0;
				cin.clear();
				cin.ignore(numeric_limits<streamsize>::max(), '\n');
			}
			// Input for minutes
			cout << "Set the sleeptime (minutes): ";
			cin >> minutes;
			if (cin.fail() || minutes < 0 || minutes >= 60) {//Error Handling for minutes

				cout << ">>> Invalid input has been entered for minutes. Setting back to default value {0}.\n";
				minutes = 0;
				cin.clear();
				cin.ignore(numeric_limits<streamsize>::max(), '\n');
			}
			// Input for seconds
			cout << "Set the sleeptime (seconds): ";
			cin >> seconds;
			if (cin.fail() || seconds < 0 || seconds >= 60) {//Error Handling seconds

				cout << ">>> Invalid input has been entered for seconds. Setting back to default value {0}.\n";
				seconds = 0;
				cin.clear();
				cin.ignore(numeric_limits<streamsize>::max(), '\n');
			}
			//Calculating the total time
			sleeptimer = hours * 60 + minutes + (seconds >= 30 ? 1 : 0); // Rounding up the seconds to the nearest minute.(proof included in testing)
			cout << "Sleeptime in " << hours << " hours " << minutes << " minutes " << seconds << " seconds. \n";
			cout << ">>> Sleeptimer for " << getName() << " is :" << sleeptimer << "minutes.\n";
			break;
		}
		case 4: { // Deleting the light device 
			DeviceManager Deviceman; // Object instantiation
			Deviceman.deleteDevices(getName()); //delete function is specified in the DeviceManager
			break;
		}
		case 5: { // Updating the light device name
			cout << ">>> Updated " << getName()<< " name to :" << name << " .\n ";
			break;
		}
		case 9: //Exiting the light menu back to the main menu 
		{
			cout << ">>> Exiting the Light Menu.\n";
			system("cls");
			return;
		}
		default:// If invalid input is entered, then mentions it and continues the light menu
		{
			cout << ">>> Invalid Input has been entered. Please try again.\n";
			continue;
		}
		}


	} while (lightinput != 9);
}

// TESTING FOR LIGHT MENU 
/*>>>>>>>>>>>>>>> LIGHT MENU <<<<<<<<<<<<<<<<<<<
1. Check ON/OFF
 2. Adjust Brightness
 3. Sleeptimer
 9. To Exit Menu
Enter your choice for Bedroom OR select '9' to exit:
1
>>> Light is nowOn.
>>>>>>>>>>>>>>> LIGHT MENU <<<<<<<<<<<<<<<<<<<
1. Check ON/OFF
 2. Adjust Brightness
 3. Sleeptimer
 9. To Exit Menu
Enter your choice for Bedroom OR select '9' to exit:
2
Enter the brightness level :124
>>> Brightness is :100 %
>>>>>>>>>>>>>>> LIGHT MENU <<<<<<<<<<<<<<<<<<<
1. Check ON/OFF
 2. Adjust Brightness
 3. Sleeptimer
 9. To Exit Menu
Enter your choice for Bedroom OR select '9' to exit:

2
Enter the brightness level :-14
>>> Brightness is :0 %
>>>>>>>>>>>>>>> LIGHT MENU <<<<<<<<<<<<<<<<<<<
1. Check ON/OFF
 2. Adjust Brightness
 3. Sleeptimer
 9. To Exit Menu
Enter your choice for Bedroom OR select '9' to exit:
3
Set the sleeptime (hours): 1
Set the sleeptime (minutes): 89
>>> Invalid input has been entered for minutes. Setting back to default value {0}.
Set the sleeptime (seconds): 23
Sleeptime in 1 hours 0 minutes 23 seconds.
>>> Sleeptimer for Bedroom is :60minutes.
>>>>>>>>>>>>>>> LIGHT MENU <<<<<<<<<<<<<<<<<<<
1. Check ON/OFF
 2. Adjust Brightness
 3. Sleeptimer
 9. To Exit Menu
Enter your choice for Bedroom OR select '9' to exit:
3
Set the sleeptime (hours): 1
Set the sleeptime (minutes): 25
Set the sleeptime (seconds): 36
Sleeptime in 1 hours 25 minutes 36 seconds.
>>> Sleeptimer for Bedroom is :86minutes.
>>>>>>>>>>>>>>> LIGHT MENU <<<<<<<<<<<<<<<<<<<
1. Check ON/OFF
 2. Adjust Brightness
 3. Sleeptimer
 9. To Exit Menu
Enter your choice for Bedroom OR select '9' to exit:
**************************************************************************************
After exiting the most recent user entered values are the ones included with the light device
when performing its quickview 
Enter your menu choice : 9
Enter the device index tp perform one click action :

1
>>> Light Bedroom is  On , Brightness : 0%, Sleeptimer : 86 minutes.
when performing its oneclickaction
Enter your menu choice : 8
Enter the device index tp perform one click action :
1
Toggling lightBedroom is now OFF.
*/