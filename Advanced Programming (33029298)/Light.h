#pragma once // used to prevent multiple inclusions of the same header file while compilation
#include <iostream>
#include "Device.h"
class Light : public Device
{
public:
	Light(const string& name); //Constructor
	~Light(); // Destructor
	string getName() const override; // Light class overrides the Device class to use getter function for the name 
	virtual string getType() const override; //  Light class overrides the Device class to use getter function for the type 
	void setName(const string& name) override; // Light class overrides the Device class to use getter function to set the name
	void displaylightMenu() const; 
	void performOneclickaction() override; // Light class overrides the Device class to used this function to do oneclickaction for the light device
	void interact() override; // Light class overrides the Device class to use interact function 
	string quickview() const override; // Light class overrides the Device class to display a quickview of the light device 
	void deleteDevices() const override; // Light class overrides the Device class to use delete function
	void renameDevices() const override; // Light class overrides the Device class to use rename function
	string serialize() const override;
private:
	string name;
	bool isOnOff;
	int brightness;
	int sleeptimer;
};

inline string Light::getType() const { return "Light"; }; // used a getter to return the device type as 'Light'. Inline can only be used in header files