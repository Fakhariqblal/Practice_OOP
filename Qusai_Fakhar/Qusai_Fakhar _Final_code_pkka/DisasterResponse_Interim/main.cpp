#include <iostream>
#include <string>

#include "DispatchCenter.hpp"
#include "Emergency.hpp"
#include "RescueUnit.hpp"
#include "FireTruck.hpp"
#include "RescueBoat.hpp"

using namespace std;

// Takes text input including spaces
string readText(const string& message)
{
    string value;

    cout << message;
    getline(cin >> ws, value);

    return value;
}


int main()
{
    // Object which manages emergencies and rescue units
    DispatchCenter center;

    int choice;

    // Menu runs until user enters 0
    do
    {
        cout << "\n===== CITY DISASTER RESPONSE SYSTEM =====" << endl;

        cout << "1. Report Emergency" << endl;
        cout << "2. Register Rescue Unit" << endl;
        cout << "3. View Records" << endl;
        cout << "4. Dispatch Rescue Unit" << endl;
        cout << "5. Search Emergency" << endl;
        cout << "6. Update Emergency Severity" << endl;
        cout << "0. Exit" << endl;

        cout << "Enter your choice: ";
        if (!(cin >> choice)) return 0;


        // OPTION 1: Reporting an emergency
        if (choice == 1)
        {
            cout << "\n1. Fire" << endl;
            cout << "2. Flood" << endl;

            int type;

            cout << "Enter emergency type: ";
            if (!(cin >> type)) return 0;

            // Checking emergency type
            if (type != 1 && type != 2)
            {
                cout << "Invalid emergency type." << endl;
                continue;
            }

            int id;

            cout << "Enter Emergency ID: ";
            if (!(cin >> id)) return 0;

            string location = readText("Enter Location: ");

            int severity;

            cout << "Enter Severity (1-5): ";
            if (!(cin >> severity)) return 0;

            bool added = false;


            // Reporting fire emergency
            if (type == 1)
            {
                int trapped;

                cout << "Number of people trapped: ";
                if (!(cin >> trapped)) return 0;

                added = center.reportFire(id, location,
                                          severity, trapped);
            }

            // Reporting flood emergency
            else
            {
                int water;

                cout << "Water level in cm: ";
                if (!(cin >> water)) return 0;

                added = center.reportFlood(id, location,
                                           severity, water);
            }


            // Checking if emergency was added
            if (added)
            {
                cout << "Emergency reported successfully." << endl;
            }
            else
            {
                cout << "Could not report emergency." << endl;
                cout << "Check ID, values or storage limit." << endl;
            }
        }


        // OPTION 2: Registering a rescue unit
        else if (choice == 2)
        {
            cout << "\n1. Fire Truck" << endl;
            cout << "2. Rescue Boat" << endl;

            int type;

            cout << "Enter rescue unit type: ";
            if (!(cin >> type)) return 0;

            if (type != 1 && type != 2)
            {
                cout << "Invalid rescue unit type." << endl;
                continue;
            }

            int id;

            cout << "Enter Unit ID: ";
            if (!(cin >> id)) return 0;

            string name = readText("Enter Unit Name: ");


            // Parent class pointer
            RescueUnit* unit = nullptr;


            // Creating rescue unit according to its type
            if (type == 1)
            {
                unit = new FireTruck(id, name);
            }
            else
            {
                unit = new RescueBoat(id, name);
            }


            // Registering the unit in DispatchCenter
            if (center.registerUnit(unit))
            {
                cout << "Rescue unit registered successfully." << endl;
            }
            else
            {
                // Delete object if registration fails
                delete unit;

                cout << "Could not register rescue unit." << endl;
                cout << "Check ID, name or storage limit." << endl;
            }
        }


        // OPTION 3: Viewing all records
        else if (choice == 3)
        {
            cout << "\n----- EMERGENCIES -----" << endl;

            // Display all emergencies
            center.viewEmergencies();

            cout << "\n----- RESCUE UNITS -----" << endl;

            // Display all rescue units
            center.viewUnits();
        }


        // OPTION 4: Manually dispatching a rescue unit
        else if (choice == 4)
        {
            int incidentId;

            cout << "Enter Emergency ID: ";
            if (!(cin >> incidentId)) return 0;

            int unitId;

            cout << "Enter Rescue Unit ID: ";
            if (!(cin >> unitId)) return 0;


            // Checks ID, availability and compatibility
            bool dispatched = center.dispatch(incidentId, unitId);

            if (dispatched)
            {
                cout << "Rescue unit dispatched successfully." << endl;
            }
            else
            {
                cout << "Dispatch failed." << endl;
                cout << "Check IDs, availability or unit type." << endl;
            }
        }


        // OPTION 5: Searching for an emergency
        else if (choice == 5)
        {
            cout << "\n1. Search by ID" << endl;
            cout << "2. Search by Location" << endl;

            int searchType;

            cout << "Enter search type: ";
            if (!(cin >> searchType)) return 0;


            // Pointer to store the emergency we find
            Emergency* result = nullptr;


            // Searching by ID
            if (searchType == 1)
            {
                int id;

                cout << "Enter Emergency ID: ";
                if (!(cin >> id)) return 0;

                result = center.findIncident(id);
            }

            // Searching by location
            else if (searchType == 2)
            {
                string location = readText("Enter Location: ");

                result = center.findIncident(location);
            }

            else
            {
                cout << "Invalid search choice." << endl;
                continue;
            }


            // Checking if emergency was found
            if (result == nullptr)
            {
                cout << "Emergency not found." << endl;
            }
            else
            {
                // Calls display of the respective child class
                result->display();
            }
        }


        // OPTION 6: Updating emergency severity
        else if (choice == 6)
        {
            int id;

            cout << "Enter Emergency ID: ";
            if (!(cin >> id)) return 0;

            int severity;

            cout << "Enter new severity (1-5): ";
            if (!(cin >> severity)) return 0;


            // Only pending emergencies can be updated
            if (center.changeSeverity(id, severity))
            {
                cout << "Severity updated successfully." << endl;
            }
            else
            {
                cout << "Update failed." << endl;
                cout << "Check ID, severity or status." << endl;
            }
        }


        // Invalid menu choice
        else if (choice != 0)
        {
            cout << "Invalid menu choice." << endl;
        }

    } while (choice != 0);


    cout << "Program closed." << endl;

    return 0;
}
