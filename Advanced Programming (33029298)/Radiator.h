#pragma once
#include<iostream>
#include "Device.h"
class Radiator : public Device
{
public:
	Radiator(const string& name);
	~Radiator();
	string getName() const;
	virtual string getType() const override;
	void setName(const string& name) override;
	void displayradiatorMenu() const;
	void performOneclickaction() override;
	string quickview() const override;
	void interact() override;
	void deleteDevices() const override;
	void renameDevices() const override;
	string serialize() const override;
private:
	string name;
	bool isOnOff;
	int currenttemperature;
	string schedule;
};
inline string Radiator::getType() const { return "Radiator"; }
