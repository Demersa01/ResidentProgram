/*
 * Program: NeighborLog Community Reporter
 * On 11/23/2025
 * group member: Anikin Devin Selene
 * 
 * 
 */
// Guard lines
#ifndef NEIGHBORLOG_H
#define NEIGHBORLOG_H


#include <string>
#include <vector>
#include <iostream>

// Global variable
const int MAX_REPORTS = 100;
const std::string ADMIN_PASSWORD = "123";

const std::string DATA_FILENAME = "neighborlog_data.csv";




// class definition
class IssueReport
{
    public: 
    /**
     * Set date type for IssueReport
     * @param int id
     * @param int date
     * @param string location
     * @param string description
     * @param string status
     * @return void return nothing
     */
    void setIssueReport(int ID, int dat, 
                        std::string loc, 
                        std::string des, 
                        std::string sta)
    {
        id = ID;
        date = dat;
        location = loc;
        description = des;
        status = sta;
    }

    // Get value from id
    int getID() {return id;}

    // Get value from date
    int getDate() {return date;}

    // Get value from location
    std::string getLoc() {return location;}

    // Get value from description
    std::string getDes() {return description;}

    // Get value from status
    std::string getSta() {return status;}

    private:
    int id;
    int date;
    std::string location;
    std::string description;
    std::string status;
    
};

struct Service {
    int id;
    std::string name;
    std::string description;
};




struct UserService {
    int id;
    std::string serviceType;
    std::string description;
    std::string name;
    std::string date;

};


// Function Declarations 

// --UI and Input--

void showWelcomeScreen();

int getValidIntInput();

void displayAdminResident();

void mainMenu();

void clearSystem();



// --ADMIN Functions-- 
bool adminVerify();

void showAdminMenu(IssueReport reports[], int& reportCount, std::vector<Service>& services, int& ID);

void viewAllReports(IssueReport reports[], int reportCount);

void updateReportStatus(IssueReport reports[], int& reportCount);

// --Admin Function add / delete service 'edited by Anakin'
void addService(std::vector<Service>& services, int& ID);

void deleteService(std::vector<Service>& services);
// -- Admin Function view and save service  'edited by Anakin'
void viewAllServices(std::vector<Service>& services);

void saveServices(std::vector<Service>& services);

void loadServiceCSV(std::vector<Service>& services, int& ID);

//Admin Service Menu
void adminServiceMenu(std::vector<Service>& services, int ID);

void showSavedMessage();




// --Resident Fucntions-- 
void showResidentMenu(std::vector<Service>& services,
                      std::vector<UserService>& users,
                      IssueReport reports[],
                      int& reportCount,
                      int maxReports,
                      int& ID);

void addIssueReport(IssueReport reports[], int& reportCount, int maxReports);

// Input file & output
void LoadReportFromCSV(IssueReport reports[], int& reportCount, int maxReports);

void SaveReportFromCSV(IssueReport reports[], int& reportCount);

void userAppointment(std::vector<UserService>& users, std::vector<Service>& services);

void userServiceMenu(std::vector<Service>& services, std::vector<UserService>& users, int& ID);

void saveUserService(std::vector<UserService>& users);


// NEIGHBORLOG_H

#endif
