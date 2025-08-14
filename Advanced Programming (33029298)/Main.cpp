#include<iostream>
#include <string> // for getline()
#include "Device.h"
#include "Menu.h" // for the Menu (Object instantiation)
#include "DeviceManager.h" //for the Device Manager(Object instantiation)
#include <vector> //for the device vector
#include "Light.h"
#include "TempHumidity.h"
#include "Speaker.h"
#include "Heating.h"
#include "Socketplugs.h"
#include "Radiator.h"
using namespace std;

// Included this trim method as without it the whitespaces are included while sorting and proper order wasn't maintained.
string trim(const string& str) {
	size_t start = str.find_first_not_of(" \t"); // After searching this finds the non space inputs from the beginning which isn't a whitespace or tab, returns null if its all whitespaces.
	size_t end = str.find_last_not_of(" \t");   // After searching this finds the non space inputs from the end which isn't a whitespace or tab, returns null if its all whitespaces.
	return (start == string::npos) ? ">> Invalid string (contains whitespaces / tab).\n" : str.substr(start, end - start + 1); // returns if no whitespaces are there within the string 
}

int main() {

#ifdef _DEBUG
	onexit(_CrtDumpMemoryLeaks);
#endif

	DeviceManager Deviceman; // Object instantiation
	Menu Menu;// Object instantiation
	bool endswitch = false; //do-while loop
	int choice;
	string deviceName;
	do {
		Menu.displayMainMenu();
		cout << "Enter your menu choice : ";
		cin >> choice;
		if (cin.fail()) {
			cout << " Invalid input has been entered !!! \n";
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(),'\n');
			continue;
		}
		//All the functions are called from the DeviceManager class
		switch (choice) {
		case 1://Shows the list of devices within the device vector
			Deviceman.listofDevices();
			break;

		case 2://Prints the sorted device list by name
			Deviceman.sortName();
			Deviceman.listofDevices();
			break;
		case 3://Prints the sorted device list by name (Based on their type) 
			Deviceman.sortType();
			Deviceman.listofDevices();
			break;
		case 4://For interaction with the main class
			Deviceman.interact();
			break;
		case 5: //To add a device to the device vector
		{
			Menu.showdeviceMenu();
			int deviceTypeentry;
			cout << "Enter the Device Name: ";
			cin.ignore(numeric_limits<streamsize>::max(), '\n'); //Clears if there is an empty string
			getline(cin, deviceName);
			deviceName = trim(deviceName);//trims the whitespaces so that it is not included and it doesn't affect with the sorting of the device lists
			cout << "Enter the device type: ";
			cin >> deviceTypeentry;
			system("cls"); 
			//Adds the device name into the assigned type by the user 
			Menu.displayMainMenu();
			if (deviceTypeentry ==1) {
				Deviceman.addDevices(make_unique<Light>(deviceName));
			}
			if (deviceTypeentry == 2) {
				Deviceman.addDevices(make_unique<TempHumidity>(deviceName));
			}
			if (deviceTypeentry == 3) {
				Deviceman.addDevices(make_unique<Speaker>(deviceName));
			}
			if (deviceTypeentry == 4) {
				Deviceman.addDevices(make_unique<Heating>(deviceName));
			}
			if (deviceTypeentry == 5) {
				Deviceman.addDevices(make_unique<Socketplugs>(deviceName));
			}
			if (deviceTypeentry == 6) {
				Deviceman.addDevices(make_unique<Radiator>(deviceName));
			}
			break;
		}
		case 6: { //Deleting a device from the device vector
			cout << "Enter the device name to be deleted : \n";
			cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Clear input buffer
			getline(cin, deviceName);

			deviceName = trim(deviceName);// to exclude whitespaces

			Deviceman.deleteDevices(deviceName);
			break;
		}
		case 7: { //Renaming the device names within the device vector
			string name, newName;
			cout << "Enter the current name of the device to be renamed : \n";
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			getline(cin, name);
			cout << "Enter the new name for the device : ";
			getline(cin, newName);
			name = trim(name);
			newName = trim(newName);
			Deviceman.renameDevices(name,newName);
			break;
		}
		case 8: {//To perform one-click action
			size_t index;
			cout << "Enter the device index to perform one click action : \n";
			cin >> index;
			Deviceman.performOneclickaction(index-1);
			break;
		}
		case 9: {//Quickview of the devices within the devuce vector
			size_t index;
			cout << "Enter the device index to perform one click action : \n";
			cin >> index;
			Deviceman.quickview(index - 1);
			break;
		}
		case 10: {//Saving data into the text file
			Deviceman.saveFile("devices.txt");
			break;
		}
		case 11: {//Loading data from the text file
			Deviceman.loadFile("devices.txt");
			break;
		}
		case 12://Exiting and terminating the system
			cout << "The Smart Home System has been terminated.";
			endswitch = true;
			break;
		default: cout << "Invalid Input !! \n"; continue; 
		}
	} while (!endswitch);
}

//TESTING FOR MAIN MENU FUNCTIONS 
/*
>> List of Devices 
______ All the devices in the Smart home system ___________
1 : Bedroom (Light)
2 : Bathroom (Tempsensor)
3 : LivingRoom (Speaker)
4 : Secondroom (Heating)
5 : Upstairs (Socketplugs)
6 : Kitchen (Radiator)
7 : Garden room (Light)
********************************************************************
>>
Sort by name
______ All the devices in the Smart home system ___________
1 : Bathroom (Tempsensor)
2 : Bedroom (Light)
3 : Garden room (Light)
4 : Kitchen (Radiator)
5 : LivingRoom (Speaker)
6 : Secondroom (Heating)
7 : Upstairs (Socketplugs)
****************************************************************************
>>
Sort by name (type) 
______ All the devices in the Smart home system ___________
1 : Secondroom (Heating)
2 : Bedroom (Light)
3 : Garden room (Light)
4 : Kitchen (Radiator)
5 : Upstairs (Socketplugs)
6 : LivingRoom (Speaker)
7 : Bathroom (Tempsensor)

*******************************************************************************
>> Adding devices
Enter your menu choice : 5
 1. Light
 2. Tempearture and Humidity
 3. Speaker
 4. Heating Thermostat
 5. Sockets and Plugs
 6. Radiator valves
Enter the Device Name: Diningroom
Enter the device type: 4
>>> Device added successfully.

*************************************************************************
>>Deleting devices
Enter your menu choice : 6
Enter the device name to be deleted :
Upstairs
>>> Device - Upstairs has been deleted sucessfully.
______ All the devices in the Smart home system ___________
1 : Secondroom (Heating)
2 : Bedroom (Light)
3 : Garden room (Light)
4 : Kitchen (Radiator)
5 : LivingRoom (Speaker)
6 : Bathroom (Tempsensor)
7 : Diningroom (Heating)

************************************************************************

>>Renaming devices
Enter your menu choice : 7
Enter the current name of the device to be renamed :
Secondroom
Enter the new name for the device : Guestroom
>>> Device - Secondroom has been renamed to Guestroom sucessfull .
______ All the devices in the Smart home system ___________
1 : Guestroom (Heating)
2 : Bedroom (Light)
3 : Garden room (Light)
4 : Kitchen (Radiator)
5 : LivingRoom (Speaker)
6 : Bathroom (Tempsensor)
7 : Diningroom (Heating)


>>>> Saving and loading (device.txt) () just have one for kitchen in this example
Radiator 1 23 0:00 - 6:00.

*/
