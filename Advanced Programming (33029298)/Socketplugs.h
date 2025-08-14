#pragma once
#include<iostream>
#include "Device.h"
#include <vector>
class Socketplugs : public Device
{
public:
	Socketplugs(const string& name);
	~Socketplugs();
	string getName() const;
	virtual string getType() const override;
	void setName(const string& name) override;
	void displaysocketMenu() const;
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
	int sleeptimer;
	float liveenergydata;
	vector<float>historicenergydata;
};
inline string Socketplugs::getType() const { return "Socketplugs"; }

