#include "Speaker.h"
#include <iostream>
#include <sstream> // used for stream() function and serialization of the objects
#include "Devicemanager.h"
using namespace std;

Speaker :: Speaker( const string& name) : Device(name,"Speaker"), volume(0), isPlaying(false){
	istringstream stream(name); //An istringstream object (stream) is created to parse serializedData. This allows the string to be treated as an input stream for serializedData.
	string type;
	stream >> type >> volume >> isPlaying;
}
Speaker ::~Speaker(){}
string Speaker::getName() const {// Used getter to return "name" from Device class
	return Device::getName();
}
// Coversion of the data object into a serialized string  
string Speaker::serialize() const {
	ostringstream stream;
	stream << "Speaker " << volume << " " << isPlaying << ".\n";
	return stream.str();
}
//Displaying the Menu
void Speaker :: displayVolumeMenu() const {
	cout << " <<<<<<<< SPEAKER MENU >>>>>>>>> \n";
	cout << " 1. Check to Play/Stop \n 2. Set Volume \n 9. Exit the Speaker Menu\n ";
}
// For performing oneclickaction for speaker class objects
void Speaker::performOneclickaction(){
	isPlaying = !isPlaying;
	cout << " One-click action : Speaker" << getName() << " is now "<< (isPlaying ? " Playing.":" Stopped.")<<"\n";
}
//Quickview - display an overall view for the selected object from devices
string Speaker::quickview() const {
	ostringstream stream;
	stream << ">>> Speaker " << getName() << " is " << (isPlaying ? " Playing" : " Stopped") << " , Volume : " << volume << "%. \n";
	return stream.str();
}
//setting the speaker class class as device class name 
void Speaker::setName(const string& name) {
	Device::setName(name);
}
//Deleting a speaker device from the system
void Speaker::deleteDevices() const {
	cout << "Heating device " << getName() << " marked for deletion.\n";
}
//Renaming a speaker device from the system
void Speaker::renameDevices() const {
	cout << "Heating device " << getName() << " can be renamed via manager.\n";
}
//Interacting with the main menu 
void Speaker::interact() {
	system("cls"); //used to clear the console screen
	displayVolumeMenu();
	int speakinput;
	do {
		cout << "Enter the choice for " << getName() << " Or exit the Menu (Speaker) by entering '9' : \n";
		cin >> speakinput;
		//Error handling if the wrong input has been entered by the user for 'Light' menu choice
		if (cin.fail()) {
			cout << ">>> Invalid Input has been entered !! \n";
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			continue;
		}
		switch (speakinput) {
		case 1: {//Whether the device is currently stopped or playing
			isPlaying = !isPlaying;
			cout << ">>> Speaker is now " << (isPlaying? "Playing.":"Stopped.") << "\n"; 
			break;
		}
		case 2: { //Set a volume
			int volume;
			cout << "Enter the Volume(0-100) : \n";
			cin >> volume;
			if (volume < 0) volume = 0;
			if (volume> 100) volume = 100;
			if (cin.fail()) {
				cout << ">>> Invalid Input has been entered. The volume is set to default{0}.";
				volume = 0;
				cin.clear();
				cin.ignore(numeric_limits<streamsize> ::max(), '\n');
			}
			cout << ">>> Volume of " << getName()<< " is " << volume << " %.\n";
			break;
		}
		case 4: { // Deleting the light device 
			DeviceManager Deviceman;
			Deviceman.deleteDevices(getName());
		}
		case 5: {// Updating the light device name
			cout << ">>> Updated " << getName() << " name to :" << name << " .\n ";
		}
		case 9: {//Exiting the light menu back to the main menu 
			cout << ">>> Exiting the Speaker Menu. \n";
			system("cls");
			return;
		}
		default:// If invalid input is entered, then mentions it and continues the speaker menu
			cout << ">>> Invalid Input has been entered !! \n";
			continue;
		}

	} while (speakinput != 9);
}

//TESTING FOR SPEAKER MENU
/*
*  <<<<<<<< SPEAKER MENU >>>>>>>>>
 1. Check to Play/Stop
 2. Set Volume
 9. Exit the Speaker Menu
 Enter the choice for Livingroom Or exit the Menu (Speaker) by entering '9' :
1
>>> Speaker is now Playing.
Enter the choice for Livingroom Or exit the Menu (Speaker) by entering '9' :
2
Enter the Volume(0-100) :
-12
>>> Volume of Livingroom is 0 %.
Enter the choice for Livingroom Or exit the Menu (Speaker) by entering '9' :
2
Enter the Volume(0-100) :
104
>>> Volume of Livingroom is 100 %.
Enter the choice for Livingroom Or exit the Menu (Speaker) by entering '9' :
2
Enter the Volume(0-100) :
12
>>> Volume of Livingroom is 12 %.
******************************************************************************************
* >> one -clickaction
*  One-click action : SpeakerLivingroom is now  Stopped.
* >> quickview
* >>> Speaker Livingroom is  Stopped , Volume : 0%.
*/