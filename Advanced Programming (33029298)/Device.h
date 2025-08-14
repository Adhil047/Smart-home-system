#pragma once
#include<iostream>
#include "Menu.h"
using namespace std;
class Device
{
public:
	Device(const string& name, const string& type); // Constructor
	virtual ~Device(); // destructor
	// All are pure virtuals so that it can be overridden which plays a crucial role in absract classes and enables polymorphism
	virtual string getName() const = 0; //To get a name
	virtual string getType() const = 0; //to get a type
	virtual string quickview() const = 0; // to quickvoew a device
	virtual void performOneclickaction()= 0; // to perform oneclickaction for a device
	virtual void deleteDevices() const = 0; // to delete a device 
	virtual void renameDevices() const = 0; // to rename a device
	virtual void interact() = 0; // to interact with a device
	virtual void setName( const string& name); // to set a name for the device
	virtual string serialize() const = 0; // for serialized string conversion of the object
private:
	string name;
	string type;
};

