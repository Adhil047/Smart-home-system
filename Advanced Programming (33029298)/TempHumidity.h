#pragma once
#include<iostream>
#include "Device.h"
#include<vector>
class TempHumidity : public Device
{
public:
	TempHumidity(const string& name);
	~TempHumidity();
	float getTemperature() const;
	float getHumidity() const;
	string getName() const override;
	virtual string getType() const override;
	void setName(const string& name) override;
	void displayTempsensor() const;
	void interact() override;
	void performOneclickaction() override;
	string quickview() const override;
	void deleteDevices() const override;
	void renameDevices() const override;
	string serialize() const override;
private:
	string name;
	float currenttemperature;
	float currenthumidity;
	vector<pair<float, float>>historicData;
};
inline string TempHumidity::getType() const { return "Tempsensor"; }

