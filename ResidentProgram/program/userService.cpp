#include "NeighborLog.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>



//user service appointment
void userAppointment(std::vector<UserService>& users, std::vector<Service>& services)
{
    auto wantsToExit = [](const std::string& input) {
        return input == "e" || input == "E";
    };

    //Create user appointment
    std::cout << "\n";
    std::cout << "             +--------------------------------------------+\n";
    std::cout << "             |            Create an Appointment           |\n";
    std::cout << "             |             Enter the following:           |\n";
    std::cout << "             +--------------------------------------------+\n";
    std::cout << "\n";

    for (int i = 0; i < services.size(); i++)
    {
        std::cout << "+--------------------------------------------+\n";
        std::cout << "\n";
        std::cout << i + 1 << ". ";
        std::cout << services[i].name << ": " << services[i].description << std::endl;
        std::cout << "\n";
    }

    std::cout << "Please choose which service you would like\n"
              << "Enter your choice: ";

    UserService newUser;

    newUser.id = users.size() + 1;

    std::getline(std::cin, newUser.serviceType);
    if (wantsToExit(newUser.serviceType))
    {
        std::cout << "Appointment creation cancelled.\n";
        return;
    }

    // Get description
    std::cout << "Enter description: ";
    std::getline(std::cin, newUser.description);
    if (wantsToExit(newUser.description))
    {
        std::cout << "Appointment creation cancelled.\n";
        return;
    }

    // Get name
    std::cout << "Enter your full name: ";
    std::getline(std::cin, newUser.name);
    if (wantsToExit(newUser.name))
    {
        std::cout << "Appointment creation cancelled.\n";
        return;
    }

    // Get date
    std::cout << "Enter date (month-date-year): ";
    std::getline(std::cin, newUser.date);
    if (wantsToExit(newUser.date))
    {
        std::cout << "Appointment creation cancelled.\n";
        return;
    }

    // Add the new user to the vector
    users.push_back(newUser);

    std::cout << "\n Appointment created successfully!\n";

}



//user service Menu
void userServiceMenu(std::vector<Service>& services, std::vector<UserService>& users, int& ID)
{
    while(true)
    {
        //Admin Service Menu
        clearSystem();
        std::cout << "\n";
        std::cout << "      +---------------------------------------------------+\n";
        std::cout << "      |          SERVICE APPOINTMENT SYSTEM               |\n";
        std::cout << "      +---------------------------------------------------+\n";
        std::cout << "      |  [1] View All Services                            |\n";
        std::cout << "      |  [2] Create New Appointment                       |\n";
        std::cout << "      |  [0] Exit                                         |\n";
        std::cout << "      +---------------------------------------------------+\n";
        std::cout << "      Enter your choice: ";

        loadServiceCSV( services, ID);

        int choice = getValidIntInput();

        switch(choice)
        {
            case 1:
                clearSystem();
                viewAllServices(services);

                std::cout << "\nPress ENTER to return to Service Menu...\n";
                std::cin.get();
                break;
            case 2:
                clearSystem();
                userAppointment(users, services);
                saveUserService(users);

                std::cout << "\nPress ENTER to return to Service Menu...\n";
                std::cin.get();
                break;
            case 0:
                return;
            default:
                std::cin.ignore(100000,'\n');
                std::cout << "Invalid choice. Please try again.\n";
                std::cout << "Press ENTER to continue...\n";
                std::cin.get();
                break;
        }
    }
}



//save user service in csv
void saveUserService(std::vector<UserService>& users)
{
    std::ofstream outFile("userService.csv", std::ios::trunc);


    if(outFile.is_open())
    {
        // output header row
        outFile << "id, name, serviceType, description, date" << std::endl;

        for (int i = 0; i < users.size(); i++)
        {
            outFile << users[i].id << "," << users[i].name <<
                    "," << users[i].serviceType <<
                    "," << users[i].description <<
                    "," <<users[i].date << std::endl;
        }



        outFile.flush();
        outFile.close();

        showSavedMessage();
    }
    else
    {

        std::cout << "Could not open userService.csv !" << std::endl;
    }
}




