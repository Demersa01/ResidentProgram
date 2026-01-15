#include "NeighborLog.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>




/* Load Services from CSV File
 * @param Service, services, ID
 * @return void
 */
void loadServiceCSV(std::vector<Service>& services, int& ID);


/* add a service
 * @ param services, ID
 * @ return void
 */
void addService(std::vector<Service>& services, int& ID);



/* prints out all services
 * @param services
 * @return void
 */
void viewAllServices(std::vector<Service>& services);


/* delete service by selecting ID
 * @param services
 * @return void
 */
void deleteService(std::vector<Service>& services);

/* save service to csv File
 * @param services
 * @return void
 */
void saveServices(std::vector<Service>& services);


/* Combines functions in a Menu
 * @param services and ID
 * @return void
 */
void adminServiceMenu(std::vector<Service>& services, int ID);





void loadServiceCSV(std::vector<Service>& services, int& ID) {

    // Clear existing services before loading from CSV
    services.clear();


    //create csv file
    std::ifstream inputFile("services.csv");

    if (inputFile.is_open()) {
        std::string line;
        std::getline(inputFile, line);  // Skip header row

        while (std::getline(inputFile, line)) {
            std::istringstream templine(line);
            std::string service_id, name, description;

            //Get each value ID
            std::getline(templine, service_id, ',');
            // name
            std::getline(templine, name, ',');
            // description
            std::getline(templine, description);

            int id = std::stoi(service_id);

            //create a Service
            services.push_back({id, name, description});

            //create unique ID
            if (id >= ID) { ID = id + 1; }
        }

        inputFile.close();
    }
}

void showAddedMessage(std::string& name, int id)
{
    std::cout << "\n";
    std::cout << "    +---------------------------------------+\n";
    std::cout << "    |                                       |\n";
    std::cout << "    |          SERVICE ADDED!               |\n";
    std::cout << "    |                                       |\n";
    std::cout << "        " << name << " (ID: " << id << ")";
    std::cout << "    |                                       |\n";
    std::cout << "    |                                       |\n";
    std::cout << "    |            [  SUCCESS  ]              |\n";
    std::cout << "    |                                       |\n";
    std::cout << "    +---------------------------------------+\n";
    std::cout << "\n";
}

void addService(std::vector<Service>& services, int& ID)
{
    std::string name, description;

    // ask user for a service name
    std::cout << "Service name: ";
    std::getline(std::cin, name);

    // ask user for service description
    std::cout << "Service description: ";
    std::getline(std::cin, description);

    //creates a new service type
    services.push_back({ID, name, description});


    showAddedMessage(name, ID);

    // adds 1 to ID
    ID++;
}



void viewAllServices(std::vector<Service>& services) {
    //Checks if services is empty
    if (services.empty()) {
        std::cout << "No services available." << std::endl;
        return;
    }

    // print each service
    for (int i = 0; i < services.size(); i++) {
        std::cout << "ID: " << services[i].id << std::endl <<
                     "Name: " << services[i].name <<  std::endl <<
                     "Description: " << services[i].description << std::endl <<
                     "------------" << std::endl;
    }
}

void showDeletedMessage(int id)
{
    std::cout << "\n";
    std::cout << "    +---------------------------------------+\n";
    std::cout << "    |                                       |\n";
    std::cout << "    |         SERVICE DELETED!              |\n";
    std::cout << "    |                                       |\n";
    std::cout << "    |           ID: " << id << "            |\n";
    std::cout << "    |                                       |\n";
    std::cout << "    |                                       |\n";
    std::cout << "    |       [######################]        |\n";
    std::cout << "    |                                       |\n";
    std::cout << "    +---------------------------------------+\n";
    std::cout << "\n";
}

void deleteService(std::vector<Service>& services)
{
    //Checks if services is empty
    if (services.empty()) {
        std::cout << "No services available.";
        return;
    }

    // Display all services with ID
    for (int i = 0; i < services.size(); i++) {
        std::cout << "ID: " << services[i].id << " - " <<
                  services[i].name << ": " << services[i].description << std::endl;
    }

    // Ask user which ID to delete
    int id;
    std::cout << "Enter ID to delete: ";
    std::cin >> id;

    std::cin.ignore(10000, '\n');


    // Loop through the vector to find the service with matching ID
    for (int i = 0; i < services.size(); i++) {
        if (services[i].id == id)
        {
            //Remove selected service at position
            services.erase(services.begin() + i);
            showDeletedMessage(id);
            return;
        }
    }

    //ID not found
    std::cout << "Service with that ID not found.";
}

void showSavedMessage() {
    std::cout << "\n";
    std::cout << "    +---------------------------------------+\n";
    std::cout << "    |                                       |\n";
    std::cout << "    |            SERVICES SAVED!            |\n";
    std::cout << "    |                                       |\n";
    std::cout << "    |      All changes saved to CSV file    |\n";
    std::cout << "    |                                       |\n";
    std::cout << "    |      ** File Updated Successfully **  |\n";
    std::cout << "    |                                       |\n";
    std::cout << "    +---------------------------------------+\n";
    std::cout << "\n";
}

void saveServices(std::vector<Service>& services)
{

    std::ofstream outFile("services.csv", std::ios::trunc);

    if(outFile.is_open())
    {
        // output header row
        outFile << "id, name, description" << std::endl;

        for (int i = 0; i < services.size(); i++) {
            // output services
            outFile << services[i].id << "," << services[i].name << "," << services[i].description << std::endl;
        }


        outFile.flush();
        outFile.close();

        showSavedMessage();
    }
    else
    {

        std::cout << "Could not open services.csv !" << std::endl;
    }
}

void adminServiceMenu(std::vector<Service>& services, int ID)
{


    loadServiceCSV( services,ID);

    while(true)
    {
        //Admin Service Menu
        clearSystem();
        std::cout << "\n--- ADMIN SERVICE MENU ---\n";
        std::cout << "[1] View all Services \n";
        std::cout << "[2] Add Service\n";
        std::cout << "[3] Delete Service\n";
        std::cout << "[0] Return to Admin Menu \n";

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

                addService(services, ID);
                saveServices(services);

                std::cout << "\nPress ENTER to return to Service Menu...\n";
                std::cin.get();
                break;
            case 3:
                clearSystem();

                deleteService(services);
                saveServices(services);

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

void callcout()
{
    std::cout << "hello";
}






