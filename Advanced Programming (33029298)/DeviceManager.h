#pragma once
#include <iostream>
#include <vector> // to use vector<> functions

#include "Device.h"

using namespace std;
class DeviceManager 
{
public:
	DeviceManager();
	~DeviceManager();
	void performOneclickaction(size_t index); // Performing oneclickaction where the user can select from the device index
	void quickview(size_t index)const; // Performing quickview where the user can select from the device index
	void listofDevices() const;
	void sortName();
	void sortType();
	void addDevices(unique_ptr<Device>device); // Adding devices into the system
	void deleteDevices(const string& name);
	void interact();
	void renameDevices(const string& name, const string& newName); // Renaming current device name into another new name 
	void saveFile(const string& filename); //to save device data into a text file
	void loadFile(const string& filename); //to load device data from that text file
private:
	vector<unique_ptr<Device>> devices; // used here to store unique pointers to Device objects
}; 

