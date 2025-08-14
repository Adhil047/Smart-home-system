#include <iostream>
#include "Menu.h"
//Just used to display Menu for main menu and device menu
void Menu:: displayMainMenu() const{
	cout << ">>>>>>>>>>>>>>>>> SMART HOME SYSTEM MENU <<<<<<<<<<<<<<<<<<<<<<<\n";
	cout << " 1. List devices\n 2. Sort by name\n 3. Sort by device type\n 4. [device name]: Select device to interact with its full feature set\n 5. Add device\n 6. Delete device\n 7. Rename device\n 8. Perform OneclickAction \n 9. QuickView of devices \n 10. Save devices to a file \n 11. Load devices from the file \n 12. Exit\n";
}
void Menu:: showdeviceMenu() const {
	cout << " 1. Light\n 2. Tempearture and Humidity\n 3. Speaker\n 4. Heating Thermostat\n 5. Sockets and Plugs\n 6. Radiator valves\n";
}