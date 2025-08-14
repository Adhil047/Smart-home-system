#pragma once
#include<iostream>
#include "Device.h"
class Speaker : public Device
{
public:
	Speaker(const string& name);
	~Speaker();
	string getName() const;
	virtual string getType() const override;
	void setName(const string& name) override;
	void displayVolumeMenu() const;
	void performOneclickaction() override;
	string quickview() const override;
	void interact() override;
	void deleteDevices() const override;
	void renameDevices() const override;
	string serialize() const override;
private:
	string name;
	int volume;
	bool isPlaying;

};
inline string Speaker::getType() const { return "Speaker"; }

