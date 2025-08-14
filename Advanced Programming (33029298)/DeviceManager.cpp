#include "DeviceManager.h"
#include <iostream>
#include <vector>
#include <algorithm> // for transform() , sort()
#include <cctype>  //for toLower()
#include <fstream> // for is_open(),ifstream ,ofstream 
#include <sstream> // for ostringstream, istringstream
#include "Light.h"
#include "TempHumidity.h"
#include "Speaker.h"
#include "Heating.h"
#include "Socketplugs.h"
#include "Radiator.h"

using namespace std;
// For case insensitivity
string toLower(const string& str) {
	string lowerString = str; //After taking the string and coverting it into lowercase,it creates a copy which will be modified.
	transform(lowerString.begin(), lowerString.end(), lowerString.begin(),[](unsigned char c) { return tolower(c); });
	return lowerString; //transform() - applies the toLower() function to each string,where lambda function is used to ensure proper handling of the charcters of the string which is then returned in its lowercase.
}

DeviceManager::DeviceManager() {} //Constructor
DeviceManager::~DeviceManager() {} //Destructor

//To display the entire list of devices within the device vector
void DeviceManager::listofDevices() const {
	system("cls");
	if (devices.empty()) {
		cout << " >>> No devices are to be found in the system.\n";
		return;
	}
	cout << "______ All the devices in the Smart home system ___________ \n";
	for (size_t i = 0; i < devices.size();i++) {  //iterates through the devices and prints its name and type 
		cout << (i + 1) << " : " << devices[i]->getName() << " (" << devices[i]->getType() <<") \n";
	}
}
//Sorts the list of devices in their name order within the device index from start to the end
void DeviceManager::sortName() {
	system("cls");
	sort(devices.begin(), devices.end(), [](const unique_ptr<Device>& a, const unique_ptr<Device>& b) { //Lambda function
		return a->getName() < b->getName();
		});
	cout << ">>> Devices are now sorted by (name) order. \n";
}
//Sorts the list od devices in their type order, then through the second loop prints the sorted list in their type in name order within the device index from start to the end
void DeviceManager::sortType() {
	system("cls");
	sort(devices.begin(),devices.end(),[](const unique_ptr<Device>& a, const unique_ptr<Device>& b){
		if (a->getType() == b->getType())
			return a->getName() < b->getName();// Secondary sort by name
		return a->getType() < b->getType();
		});
	cout << ">>> Devices are now sorted by (type) order. \n";
} 
//To Add a device into the system 
void DeviceManager::addDevices(unique_ptr<Device> device) {
	system("cls");
	for (const auto& d : devices) {
		if (toLower(d->getName()) == toLower(device->getName())) {
			cout << ">>> Device name must be unique.\n"; //If the device name entered by the user is already in the device vector then the new device entered will not be added as the name must be unique.
			return;
		}
	}
	devices.push_back(move(device)); //used to move a device object into the devices vector
	cout << ">>> Device added successfully.\n";
}
//To interact the application menus (derived classes) to the main menu
void DeviceManager::interact(){
	if (devices.empty()) {
		cout << ">>> No devices are to be found in the system.";
		return;
	}
	else {
		size_t index;
		cout << "Select a device to interact with (1 - "<<devices.size()<<") : ";
		cin >> index;
		if (index >= 1 && index <= devices.size()) { //If the user entered index input is within the device vector then it proceeds to interact with its type menu (deried class), else  it shows 'Invalid input' ,message
			devices[index - 1]->interact(); 
		}
		else {
			cout << ">>> Invalid device has been selected. \n";
		}
	}
}
//To delete a device from the device vector 
void DeviceManager::deleteDevices(const string& name) {
	system("cls");
	auto it = remove_if(devices.begin(), devices.end(), [&name](const unique_ptr<Device> &device) { //similar to sort, use of lambda function to remove the device 
		return device->getName() == name;
		});
	if (it != devices.end()) { //If the user has entered name is from the list od devices, then its deleted from the device vector or error message is shown
		devices.erase(it, devices.end());
		cout << ">>> Device - " << name <<" has been deleted sucessfully. \n";
	}
	else {
		cout << ">>> Device - " << name << " can't be found within the system devices. \n";
	}
}
//To rename a device name from the list of devices
void DeviceManager::renameDevices(const string& name, const string& newName) {
	system("cls");
	//foreach is used to check whether the name entered by the user is mentioned in the device vector, if yes it is renamed as the new name or else error message is shown
	for (const auto& d : devices) {  
		if (toLower(d->getName()) == toLower(newName)) {
			cout << ">>> Device name must be unique. "<< newName <<" already exists. \n";
			return;
		}
	}
	for (const auto& d : devices) {
		if (toLower(d->getName()) == toLower(name)) {
			d->setName(newName);
			cout << ">>> Device - " << name << " has been renamed to "  << newName << " sucessfull .\n";
			//return;
		}
	}

}
// To perform one-clickaction for the user entered index from the device vector
void DeviceManager::performOneclickaction(size_t index) {
	system("cls");
	if (index < devices.size()) {
		devices[index]->performOneclickaction();
	}
	else {
		cout << ">>> Invalid Index has been entered. \n";
	}
}
// To show a quickview of the device by the user entered index from the device vector
void DeviceManager::quickview(size_t index)const {
	system("cls");
	if (index < devices.size()) {
		cout << devices[index]->quickview() << "\n";
	}
}
//To save the device vecotr data into a text file for storage
void DeviceManager :: saveFile(const string& filename){
	system("cls");
	ofstream file(filename);
	//if file is open then the serialize function from the derived clasess are used here where all the data inputted within those menu are then saved to a text file if the user decides to save all the data accumilated till then or gives the error message
	if (!file.is_open()) {
		cerr << ">> Error: could not open the file. \n"; //cerr -  used to write error messages or information to the standard error stream
		return;
	}
	for (const auto& d : devices) {
		file << d->serialize() << "\n";
	}
	cout << ">>> Devices has been successfully saved to " << filename << " .\n";
}
//To load the device vector data from the data inputted text file
void DeviceManager::loadFile(const string& filename) {
	system("cls");
	ifstream file(filename);
	if (!file.is_open()) {
		cerr << ">> Error: could not open the file. \n";
		return;
	}
	devices.clear(); //clears if its empty file
	string line;
	while (getline(file, line)) { //loop where it reads the file and converts it into a stream to extract its individual components based on the type of derived class 
		istringstream stream(line);
		string type;
		stream >> type;
		if (type == "Light") {
			devices.push_back(make_unique<Light>(line));
		}
		if (type == "TempHumidity") {
			devices.push_back(make_unique<TempHumidity>(line));
		}
		if (type == "Speaker") {
			devices.push_back(make_unique<Speaker>(line));
		}
		if (type == "Heating") {
			devices.push_back(make_unique<Heating>(line));
		}
		if (type == "Socketplugs") {
			devices.push_back(make_unique<Socketplugs>(line));
		}
		if (type == "Radiator") {
			devices.push_back(make_unique<Radiator>(line));
		}
	}
	cout << ">>> Devices has been loaded successfully from " << filename <<" .\n";
}