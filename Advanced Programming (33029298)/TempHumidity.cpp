#include "TempHumidity.h"
#include "Device.h"
#include <iostream>
#include <vector> 
#include <sstream>// used for stream() function and serialization of the objects
#include "Devicemanager.h"

using namespace std;

TempHumidity::TempHumidity(const string& name) : Device(name, "Tempsensor"), currenttemperature(20.0), currenthumidity(60.0) {
	istringstream stream(name); //An istringstream object (stream) is created to parse serializedData. This allows the string to be treated as an input stream for serializedData.
	string type;
	stream >> type >> currenttemperature >> currenthumidity;
}
TempHumidity::~TempHumidity(){}
string TempHumidity :: getName() const{// Used getter to return "name" from Device class
	return Device::getName();
}
// Coversion of the data object into a serialized string  
string TempHumidity::serialize() const {
	ostringstream stream;
	stream << "TempHumidity " << currenttemperature << " " << currenthumidity << ".\n";
	return stream.str();//returns the serialized string
}
float TempHumidity::getTemperature() const{
	return currenttemperature; //Getter for current temperature
}
float TempHumidity::getHumidity() const {
	return currenthumidity;//Getter for current humidity
}
void TempHumidity::displayTempsensor() const{
	cout << "----- WELCOME TO THE TEMPERATURE AND HUMIDITY SENSOR ------ \n";
	cout << " 1. Live Data \n 2. Historic Data \n 3. Updating the current Data \n 9. Exit the Tempsensor Menu \n";
}
// For performing oneclickaction for temphumidity class objects
void TempHumidity::performOneclickaction() {
	cout << "One-click action: Temperature = " << getTemperature() << "degree C, Humidity = " << getHumidity() << "%.\n";
}
//Quickview - display an overall view for the selected object from devices

string TempHumidity::quickview() const {
	ostringstream stream;
	stream << ">>> TempHumidity " << getName() << " is " << "Temperature = " << getTemperature() << "degree C, Humidity = " << getHumidity() << " % .\n";
	return stream.str();
}
//setting the temphumidity class class as device class name 
void TempHumidity::setName(const string& name) {
	Device::setName(name);
}
//Deleting a temphumidity device from the system
void TempHumidity::deleteDevices() const {
	cout << "Heating device " << getName() << " marked for deletion.\n";
}
//Renaming a temphumidity device from the system
void TempHumidity::renameDevices() const {
	cout << "Heating device " << getName() << " can be renamed via manager.\n";
}
void TempHumidity::interact() {
	system("cls");
	displayTempsensor();
	int tempHinput;
	do {
		displayTempsensor();
		cout << "Enter the choice for " << getName() << " or click '9' to exit this TempHumidity menu: \n";
		cin >> tempHinput;
		if (cin.fail()) {
			cout << ">>> Invalid input has been entered !!! \n";
			cin.clear(); // Resets the error state of the cin stream.
			cin.ignore(numeric_limits<streamsize>::max(), '\n');//Discards characters in the input to a specific limit or until a specified delimiter is found
			continue;
		}
		switch (tempHinput) {
		case 1: {
			//srand(time(nullptr));
			cout << " >>>> LIVE DATA <<<<< \n";
			cout << "Enter the temperature : \n";
			cin >> currenttemperature;
			cout << "Enter the humidity : \n";
			cin >> currenthumidity;
			historicData.emplace_back(currenttemperature,currenthumidity); //Adds the current data into the historicData vector
			break;

		}
		case 2:
		{
			//Displays the data stored in the historicData vector
			cout << " >>>> HISTORIC DATA <<<< \n";
			cout << "Historic Dta for " << getName() << " : \n";
			for (const auto& data : historicData) {
				cout << ">>> Temperature : " << data.first <<  "degree*C" << " Humidity :" << data.second << " % \n";
			}
			break;
		}
		case 3:
		{
			currenttemperature += (rand() % 5 - 2); // Adjusts the range btw -2°C and 2°c 
			currenthumidity += (rand() % 5 - 2); // Adjusts the range btw -2% and 2% 
			//if cuurenttemperature and currenthumidity is less than 0 the it becomes 0 , if its more than 100 then  its becomes 100
			if (currenttemperature > 100) currenttemperature = 100;
			if (currenttemperature < 0) currenttemperature = 0;
			if (currenthumidity > 100) currenthumidity = 100;
			if (currenthumidity < 0) currenthumidity = 0;
			historicData.emplace_back(currenttemperature, currenthumidity); //Adds this data into the vector 
			cout << ">>> Updated Data : \n" << "Updated Temperature :" << getTemperature() << "degree C \n" << " Updated Humidity :" << getHumidity() << " %\n";//Updated data is displayed 
			break;
		}
		case 4: {// Deleting the Temphumidity device 
			DeviceManager Deviceman;
			Deviceman.deleteDevices(getName());
		}
		case 5: {// Updating the temhumidity device name
			cout << ">>> Updated " << getName() << " name to :" << name << " .\n ";
		}
		case 9:
		{//Exiting the temhumidity menu back to the main menu 
			cout << ">>> Exiting this menu, back to the main menu !! \n";
			system("cls");
			return;
		}
		default:// If invalid input is entered, then mentions it and continues the light menu
			cout << ">>> Invalid input has been entered !! \n";
			continue;
		}

	} while (tempHinput!=9);
}

//TESTING FOR TEMPERATURE AND HUMIDITY MENU 
/*
* ----- WELCOME TO THE TEMPERATURE AND HUMIDITY SENSOR ------
 1. Live Data
 2. Historic Data
 3. Updating the current Data
 9. Exit the Tempsensor Menu
Enter the choice for Bathroom or click '9' to exit this TempHumidity menu:
1
 >>>> LIVE DATA <<<<<
Enter the temperature :
-23
Enter the humidity :
%
----- WELCOME TO THE TEMPERATURE AND HUMIDITY SENSOR ------
 1. Live Data
 2. Historic Data
 3. Updating the current Data
 9. Exit the Tempsensor Menu
Enter the choice for Bathroom or click '9' to exit this TempHumidity menu:
>>> Invalid input has been entered !!!
----- WELCOME TO THE TEMPERATURE AND HUMIDITY SENSOR ------
 1. Live Data
 2. Historic Data
 3. Updating the current Data
 9. Exit the Tempsensor Menu
Enter the choice for Bathroom or click '9' to exit this TempHumidity menu:
1
 >>>> LIVE DATA <<<<<
Enter the temperature :
-23
Enter the humidity :
23
----- WELCOME TO THE TEMPERATURE AND HUMIDITY SENSOR ------
 1. Live Data
 2. Historic Data
 3. Updating the current Data
 9. Exit the Tempsensor Menu
Enter the choice for Bathroom or click '9' to exit this TempHumidity menu:
2
 >>>> HISTORIC DATA <<<<
Historic Dta for Bathroom :
>>> Temperature : -23degree*C Humidity :0 %
>>> Temperature : -23degree*C Humidity :23 %
----- WELCOME TO THE TEMPERATURE AND HUMIDITY SENSOR ------
 1. Live Data
 2. Historic Data
 3. Updating the current Data
 9. Exit the Tempsensor Menu
Enter the choice for Bathroom or click '9' to exit this TempHumidity menu:
3
>>> Updated Data :
Updated Temperature :0degree C
 Updated Humidity :23 %
----- WELCOME TO THE TEMPERATURE AND HUMIDITY SENSOR ------
 1. Live Data
 2. Historic Data
 3. Updating the current Data
 9. Exit the Tempsensor Menu
Enter the choice for Bathroom or click '9' to exit this TempHumidity menu:
2
 >>>> HISTORIC DATA <<<<
Historic Dta for Bathroom :
>>> Temperature : -23degree*C Humidity :0 %
>>> Temperature : -23degree*C Humidity :23 %
>>> Temperature : 0degree*C Humidity :23 %
----- WELCOME TO THE TEMPERATURE AND HUMIDITY SENSOR ------
 1. Live Data
 2. Historic Data
 3. Updating the current Data
 9. Exit the Tempsensor Menu
 *****************************************************************************************************************
 * >> one clickaction
 * One-click action: Temperature = 0degree C, Humidity = 23%. (most recent output)
 * >> quickview
 * >>> TempHumidity Bathroom is Temperature = 0degree C, Humidity = 23 % .
*/