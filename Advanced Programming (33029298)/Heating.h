#pragma once
#include<iostream>
#include "Device.h"
class Heating : public Device
{
public:
	Heating( const string& name);//Constructor
	~Heating();//Destructor
	string getName() const;
	virtual string getType() const override;
	void setName(const string& name) override;
	void displayheatingMenu() const;
	void performOneclickaction() override;
	string quickview() const override;
	void interact() override;
	void deleteDevices() const override;
	void renameDevices() const override;
	string serialize() const override;
private:
	string name;
	bool isOnOff;
	string schedule;
	time_t starttime; //Tracks how long the heating was on for
	time_t currenttime;
};
inline string Heating::getType() const { return "Heating"; }

