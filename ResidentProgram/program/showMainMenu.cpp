#include "NeighborLog.h"
#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <fstream>
#include <sstream>

//external variable declare
extern int NEXT_AVAILABLE_ID;
//extern std::string DATA_FILENAME;

// Function declaration

/**
 * showMainMenu : Display the main menu options for the user
 * @param no param
 * @return void return
 */
void showWelcomeScreen()
{
    clearSystem();
    std::cout << "\n";
    std::cout << "    +==================================================================+\n";
    std::cout << "    |                                                                  |\n";
    std::cout << "    |  NN   NN EEEEEEE IIIIII  GGGGG  HH   HH BBBBBB   OOOOO  RRRRRR   |\n";
    std::cout << "    |  NNN  NN EE        II   GG      HH   HH BB   BB OO   OO RR   RR  |\n";
    std::cout << "    |  NN N NN EEEE      II   GG  GGG HHHHHHH BBBBBB  OO   OO RRRRRR   |\n";
    std::cout << "    |  NN  NNN EE        II   GG   GG HH   HH BB   BB OO   OO RR  RR   |\n";
    std::cout << "    |  NN   NN EEEEEEE IIIIII  GGGGGG HH   HH BBBBBB   OOOO0  RR   RR  |\n";
    std::cout << "    |                                                                  |\n";
    std::cout << "    |                     LL       OOOOO    GGGGG                      |\n";
    std::cout << "    |                     LL      OO   OO  GG                          |\n";
    std::cout << "    |                     LL      OO   OO  GG  GGG                     |\n";
    std::cout << "    |                     LL      OO   OO  GG   GG                     |\n";
    std::cout << "    |                     LLLLLLL  OOOO0    GGGGGG                     |\n";
    std::cout << "    |                                                                  |\n";
    std::cout << "    +==================================================================+\n";
    std::cout << "\n";
    std::cout << "             +--------------------------------------------+\n";
    std::cout << "             |  Community Issue Reporting & Tracking      |\n";
    std::cout << "             |  Making Our Neighborhood Better Together   |\n";
    std::cout << "             +--------------------------------------------+\n";
    std::cout << "\n";
    std::cout << "                    Welcome to NeighborLog!\n";
    std::cout << "\n";
    std::cout << "    ============================================================\n";
    std::cout << "     >> Report issues like trash, noise, or lighting problems\n";
    std::cout << "     >> Track community concerns with our interactive grid map\n";
    std::cout << "     >> Help create a better living environment for everyone\n";
    std::cout << "    ============================================================\n";
    std::cout << "\n";
    std::cout << "                  Press ENTER to continue...";
    std::cin.get(); //takes users enter to continue
    std::cout << "\n";
}


/**
 * getValidIntInput : Prompt the user for integer input and valid it
 * @param no param
 * @return int the valid integer entered by the user
 */
int getValidIntInput()
{
    int value;
    std::cout << "\nPlease enter choice: ";

    while(true)
    {
        

        if (std::cin >> value)
        {
            std::cin.ignore(100000000, '\n');
            return value;
            
        }
        else
        {
            std::cin.clear();
            std::cin.ignore(1000000, '\n');
            std::cout << "Invalid input, please enter an integer: \n";
        
        }
    }
    
}


/**
 * Display the main menu and handle user selection
 */
void displayAdminResident()
{
    std::cout << "  ===============================================================\n";
    std::cout << "                                                                 \n";
    std::cout << "                   Please select your role:                      \n";
    std::cout << "                                                                 \n";
    std::cout << "                                                                 \n";
    std::cout << "      [1]   Resident                                            \n";
    std::cout << "                                                                 \n";
    std::cout << "      [2]   Admin                                              \n";
    std::cout << "                                                                 \n";
    std::cout << "      [0]   Exit                                                \n";
    std::cout << "                                                                 \n";
    std::cout << "                                                                 \n";
    std::cout << "  ===============================================================\n";
}


/**
 * Display the main menu and handle user selection
 * Acts the central control hub for the program
 * mainMenu: Control the main menu loop and call submenus
 * @return void return
 */
void mainMenu()
{
    // Make place to storage data
    IssueReport reports[MAX_REPORTS];
    int reportCount = 0;


    std::vector<Service> services;
    std::vector<UserService>users;
    int ID = 1;
    
    while (true)
    {
        clearSystem();

        displayAdminResident();

        int choice = getValidIntInput();

        switch(choice)
        {
            case 1:
                
                showResidentMenu(services, users, reports, reportCount, MAX_REPORTS, ID);
                break;
            case 2:
                if (adminVerify())
                {
                    
                    // Send in 'reports' and 'reportCount'
                    showAdminMenu(reports, reportCount, services, ID);
                }
                else
                {
                    std::cout << "Admin verification failed. Returning to main menu...\n";
                }
                break;
            case 0:
                std::cout << "Exiting program...\n";
                return;
            default:
                std::cout << "Invalid choice. Please try again.\n";
                break;
        
        }
    }
}


void clearSystem()
{
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}


/**
 * admin have to verify password to entry the admin menu page
 * prompts the user to enter the admin password
 * allows retrying on failure
 * allows the user to return to the previous menu
 * 
 * @return bool
 */
bool adminVerify()
{
    std::string password;

    while(true)
    {
        
        std::cout << "Enter admin password (or 'q' to quit): ";
        std::cin >> password;

        //user want to quit varification
        if (password == "q")
        {
            return false; //go back to the main menu
        }

        //user pass the varification
        if (password == ADMIN_PASSWORD)
        {
            return true; //go to the admin menu
        }

        std::cin.ignore(10000,'\n');
        std::cout << "Incorrect password. Press ENTER to try again.\n";
        std::cin.get();
        clearSystem();
    }

}


/**
 * Display admin menu and handle user selection
 * View all the issues filtered by zone
 * display heatmap statistics
 * change password
 * update report status
 * save and exit
 */
void showAdminMenu(IssueReport reports[], int& reportCount, std::vector<Service>& services, int& ID)
{
   while(true)
   {
        clearSystem();
        std::cout << "\n--- ADMIN MENU ---\n";
        std::cout << "[1] View all Reports \n";
        std::cout << "[2] Manage/Update issue Report\n";
        std::cout << "[3] Manage Services\n";
        std::cout << "[0] Return to Main Menu \n";

        int choice = getValidIntInput();

        switch(choice)
        {
            case 1:
                clearSystem();
                viewAllReports(reports, reportCount);
                
                break; 
            case 2:
                clearSystem();
                updateReportStatus(reports, reportCount);
                break;
            case 3:
                clearSystem();
                adminServiceMenu(services,ID);
                break;
            case 0:
                return;
            default:
                std::cin.ignore(100000,'\n');
                std::cout << "Invalid choice. PLease try again.\n";
                std::cout << "Press ENTER to continue...\n";
                std::cin.get();
                break;
        }
        
    }



}


/**
 * Display all submitted issue reports
 * @param IssueReport reports[] Array storing All the issue reports
 * @param reportCount Current number of report in the array
 * @return void return
 */
void viewAllReports(IssueReport reports[], int reportCount)
{
    
    
    
    std::cout << "\n==========================================================================\n";
    std::cout << "                          VIEW ALL ISSUE REPORTS        ";
    std::cout << "\n==========================================================================\n";
    std::cout << "| ID |   Date   | Loc |                     Description                    |\n";

    if (reportCount == 0)
    {
        std::cout << "Not issue reports submitted yet. Press ENTER to return.\n";
        std::cin.get();
        
        return;
    }

    for (int i = 0; i < reportCount; i++)
    {
        std::cout << "| " << std::setw(2) << std::left << reports[i].getID() 
                  << " | " << std::setw(8) << reports[i].getDate() 
                  << " | " << std::setw(3) << reports[i].getLoc() 
                  << " | " ;
                  std::cout << std::setw(50) << std::left << reports[i].getDes();
                  std::cout << " | " << reports[i].getSta() << '\n';
    }

    std::cout << "----------------------------------------------------------------------------\n";
    std::cout << "Total reports: " << reportCount << "\n";
    //Pause and prompt the user to press ENTER return to the Menu
    std::cout << "Press ENTER to return Admin Menu. \n";
    std::cin.get();
    
}


/**
 * updateReportStatus: Prompt Admin to input the issue ID and change its status
 * @param IssueReport reports[] Array stores all the Issues
 * @param int& reportCount Current report count
 * @return void return
 */
void updateReportStatus(IssueReport reports[], int& reportCount)
{
    

    
    while (true)
    {
        clearSystem();
        
        //Check report count isn't 0
        if (reportCount == 0)
        {
            std::cout << "No reports available to manage.\n" << "Press ENTER to return. \n";
            std::cin.get();
            return;
        }
        
        //Print List Header
        std::cout << "======================================\n";
        std::cout << "         MANAGE ISSUE REPORTS\n";
        std::cout << "======================================\n";

        //prompt user to enter a valid issue ID
        std::cout << "Total reports: " << reportCount 
        << ". Enter report ID to manage, or '0' to return: ";
        
        int inputID = getValidIntInput();

        //Check input to return
        if (inputID == 0)
        {
            bool id0Exists = false;
            for (int i = 0; i < reportCount; i++)
            {
                if (reports[i].getID() == 0)
                {
                    id0Exists = true;
                    break;
                }
            }
            
            if (id0Exists)
            {
                std::cout << "ID 0 exist. Do you want to EXIT ( y ) or manage ID 0 ( n )? ";
                char confirm;
                std::cin >> confirm;
                
                
                if (confirm == 'y')
                {
                    std::cout << "Exiting Report manager... \n";
                    std::cout << "Press ENTER to return to Admin Menu...";
                    std::cin.get();
                    return;
                }
                
            }
            else
            {
                std::cout << "Exiting Report manager...\n" 
                        << "Press ENTER to return to Admin Menu.";
                std::cin.get();
                return;
            }
            
        }

        //Check Issue ID exist or not!
        int targetIndex = -1; // '-1' represents not found
        
        // traverses the whole array that stores all the Reports
        for (int i = 0; i < reportCount; i++) 
        {
            if (reports[i].getID() == inputID)
            {
                targetIndex = i; // find and record this ID
                break;
            }
        }
        //if the input ID not found
        if (targetIndex == -1)
        {
            std::cout << "Report ID " << inputID << " not found. (it may have been deleted)\n";
            std::cout << "Press ENTER to continue.\n";
            std::cin.ignore(1000,'\n');
            std::cin.get();
            continue;
        }


        //ID valid, display child Menu
        IssueReport& report = reports[targetIndex];

        std::cout << "\n -----Report ID " << report.getID() << "-----\n";
        std::cout << "Location: " << report.getLoc() << " | Current Status: " << report.getSta() << '\n';
        std::cout << "Description: " << report.getDes() << '\n';
        
        std::cout << "\nSelect Action for ID " << report.getID() << ": \n";
        std::cout << "[1] Switch Status (Pending <-> Completed)\n";
        std::cout << "[2] DELETE Report\n";
        std::cout << "[0] Back to ID input\n";
        std::cout << "Enter choice: ";
        int actionChoice = getValidIntInput();

        //execute choices
        

        if (actionChoice == 1)
        {
            std::string currentStatus = report.getSta();
            std::string newStatus;

            //little switch cases
            if (currentStatus == "pending")
            {
                newStatus = "completed";
            }
            else if (currentStatus == "completed")
            {
                newStatus = "pending";
            }
            else newStatus = "pending";

            //update new Issue status
            report.setIssueReport(report.getID(), report.getDate(), report.getLoc(), 
                                report.getDes(), newStatus);
            std::cout << "Success, Status of ID " << report.getID() << " switched to: " 
                    << newStatus << '\n';
        }

        else if (actionChoice == 2)
        {
            std::cout << "\nConfirm to delete report ID " << report.getID() << "? 'y' to confirm. \n";
            std::string confirmation;
            std::getline(std::cin, confirmation);

            if (confirmation == "y")
            {
                //move all the issue IDs after inputID one place foward
                for (int i = targetIndex; i < reportCount - 1; i++)
                {
                    reports[i].setIssueReport(reports[i+1].getID(), reports[i+1].getDate(), reports[i+1].getLoc(),
                                            reports[i+1].getDes(), reports[i+1].getSta());
                }
                //fix the total report number !!!!!
                reportCount --;

                //
                                

                std::cout << "Success, Report ID " << inputID << " has been DELETED.\n";

            }
            else 
            {
                std::cout << "DELETE cancelled.\n";
            }
        }
        else
        {
            std::cout << "Invalid action choice. Going back to ID input.. \n";
        }

        std::cout << "Press ENTER to continue...";
        std::cin.get();
    }
    
}


/**
 * addIssueReport: Prompt the resident to create a new issue report and add it to the report list
 * @param IssueReport reports[] Array storing all issue reports
 * @param int& reportCount      Current number of reports in the array
 * @param int maxReports        Maximum capacity of the array  
 * @return void return
 */
void addIssueReport(IssueReport reports[], int& reportCount, int maxReports)
{
    // Prompt the user if the Report list if full
    if (reportCount >= maxReports)
    {
        std::cout << "Report list is full! Cannot add more issues. Press ENTER to return.\n";
        std::cin.get();
        return;
    }

    
    int date;
    std::string location;
    std::string description;
    

    
    std::cout << "Enter issue date(YYYYMMDD): \n";
    date = getValidIntInput();

    

    std::cout << "Enter issue location(Fl Num, e.g. A1): \n";
    std::getline(std::cin, location);

    const int MAX_DES_LENGTH = 50;
    do
    {
        std::cout << "Enter issue description (Max " << MAX_DES_LENGTH << " chars): \n";
        std::getline (std::cin, description);
        if (description.length() > MAX_DES_LENGTH)
        {
            std::cout << "Description too long, Please limit to " << MAX_DES_LENGTH << "chars. \n";
        }

    }
    while (description.length() > MAX_DES_LENGTH);

    std::string status = "pending";

    reports[reportCount].setIssueReport(NEXT_AVAILABLE_ID, date, location, description, status);

    std::cout << "Issue added successfully. ID: " << NEXT_AVAILABLE_ID << "\n";

    //The counter increases
    reportCount ++;
    NEXT_AVAILABLE_ID ++;

    std::cout << "Press ENTER to return.\n";
    std::cin.get();
}


void showResidentMenu(std::vector<Service>& services,
                      std::vector<UserService>& users,
                      IssueReport reports[],
                      int& reportCount,
                      int maxReports,
                      int& ID)
{
    while(true)
    {
        clearSystem();
        std::cout << "\n--- RESIDENT MENU ---\n";
        std::cout << "[1] Report an Issue\n";
        std::cout << "[2] View Service Menu\n";
        std::cout << "[0] Return to Main Menu\n";

        int choice = getValidIntInput();

        switch (choice)
        { 
            case 1:
                clearSystem();
                addIssueReport(reports, reportCount, maxReports);
                break;
            case 2:
                //Add User service Menu
                userServiceMenu(services, users, ID);

                break;
            case 0:
                return;
            default: 
                
                std::cout << "Invalid choice, Please try again...\n";
                std::cout << "Press ENTER to return. \n";
                std::cin.get();
                break;
            
        }   
    
    }
}


void LoadReportFromCSV(IssueReport reports[], int& reportCount, int maxReports)
{
    //First open the file
    std::ifstream infile(DATA_FILENAME);

    //initialization
    



}
