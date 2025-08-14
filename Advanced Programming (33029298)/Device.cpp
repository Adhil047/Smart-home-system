#include "Device.h"
#include <iostream>
using namespace std;

Device :: Device (const string& name , const string& type) : name(name), type(type) {} // Device constructor where the 'name' and 'type' has been initialised
Device :: ~Device(){} // Destructor

string Device::getName()const { // Getter function for name 
	return name;
}
void Device::setName(const string& name) {
	this->name = name;//Used to assign a value to a member variable of the class
}
string Device::getType()const { //Getter function for type
	return type;
}

