
#include <iostream>
#include <string>

#include "DispatchCenter.hpp"
#include "Emergency.hpp"
#include "RescueUnit.hpp"
#include "FireTruck.hpp"
#include "RescueBoat.hpp"

using namespace std;

int main()
{
    // Creating our DispatchCenter object
    // This object will manage all emergencies and rescue units

    DispatchCenter center;

    int choice;

    // Main menu will keep running until user enters 0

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
        cin >> choice;
        if (cin.fail())
        {
            cout << "Invalid number. Program closed." << endl;
            return 0;
        }

        // OPTION 1: Reporting an emergency

        if (choice == 1)
        {
            cout << "\n1. Fire" << endl;
            cout << "2. Flood" << endl;

            int type;
            cout << "Enter emergency type: ";
            cin >> type;
            if (cin.fail())
            {
                cout << "Invalid number. Program closed." << endl;
                return 0;
            }

            if (type != 1 && type != 2)
            {
                cout << "Invalid emergency type." << endl;
                continue;
            }

            int id;
            cout << "Enter Emergency ID: ";
            cin >> id;
            if (cin.fail())
            {
                cout << "Invalid number. Program closed." << endl;
                return 0;
            }

            string location;
            cout << "Enter Location: ";
            cin >> ws;
            getline(cin, location);

            int severity;
            cout << "Enter Severity (1-5): ";
            cin >> severity;
            if (cin.fail())
            {
                cout << "Invalid number. Program closed." << endl;
                return 0;
            }

            bool added = false;

            // If the emergency is Fire
            if (type == 1)
            {
                int trapped;
                cout << "Number of people trapped: ";
                cin >> trapped;
                if (cin.fail())
                {
                    cout << "Invalid number. Program closed." << endl;
                    return 0;
                }

                // Calling our DispatchCenter function
                added = center.reportFire(id, location,
                                          severity, trapped);
            }

            // If the emergency is Flood
            else
            {
                int water;
                cout << "Water level in cm: ";
                cin >> water;
                if (cin.fail())
                {
                    cout << "Invalid number. Program closed." << endl;
                    return 0;
                }

                added = center.reportFlood(id, location,
                                           severity, water);
            }

            // Checking if emergency was successfully added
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
            cin >> type;
            if (cin.fail())
            {
                cout << "Invalid number. Program closed." << endl;
                return 0;
            }

            if (type != 1 && type != 2)
            {
                cout << "Invalid rescue unit type." << endl;
                continue;
            }

            int id;
            cout << "Enter Unit ID: ";
            cin >> id;
            if (cin.fail())
            {
                cout << "Invalid number. Program closed." << endl;
                return 0;
            }

            string name;
            cout << "Enter Unit Name: ";
            cin >> ws;
            getline(cin, name);

            // Parent class pointer for rescue units
            RescueUnit* unit = nullptr;

            // Creating the object according to selected type
            if (type == 1)
            {
                unit = new FireTruck(id, name);
            }
            else
            {
                unit = new RescueBoat(id, name);
            }

            // Registering the unit in DispatchCenter
            bool registered = center.registerUnit(unit);
            if (registered)
            {
                cout << "Rescue unit registered successfully." << endl;
            }
            else
            {
                // If registration fails, center has not stored it
                // So we have to delete the object ourselves
                delete unit;

                cout << "Could not register rescue unit." << endl;
                cout << "Check ID, name or storage limit." << endl;
            }
        }

        // OPTION 3: Viewing all records

        else if (choice == 3)
        {
            cout << "\n----- EMERGENCIES -----" << endl;

            // Displays all fire and flood emergencies
            center.viewEmergencies();

            cout << "\n----- RESCUE UNITS -----" << endl;

            // Displays all registered fire trucks and boats
            center.viewUnits();
        }

        // OPTION 4: Manually dispatching a rescue unit

        else if (choice == 4)
        {
            int incidentId;
            cout << "Enter Emergency ID: ";
            cin >> incidentId;
            if (cin.fail())
            {
                cout << "Invalid number. Program closed." << endl;
                return 0;
            }

            int unitId;
            cout << "Enter Rescue Unit ID: ";
            cin >> unitId;
            if (cin.fail())
            {
                cout << "Invalid number. Program closed." << endl;
                return 0;
            }

            // DispatchCenter will check:
            // Does the emergency exist?
            // Is the unit available?
            // Can the unit handle this emergency?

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
            cin >> searchType;
            if (cin.fail())
            {
                cout << "Invalid number. Program closed." << endl;
                return 0;
            }

            // Pointer to store the emergency we find
            Emergency* result = nullptr;

            if (searchType == 1)
            {
                int id;
                cout << "Enter Emergency ID: ";
                cin >> id;
                if (cin.fail())
                {
                    cout << "Invalid number. Program closed." << endl;
                    return 0;
                }

                result = center.findIncident(id);
            }

            else if (searchType == 2)
            {
                string location;
                cout << "Enter Location: ";
                cin >> ws;
                getline(cin, location);

                result = center.findIncident(location);
            }

            else
            {
                cout << "Invalid search choice." << endl;
                continue;
            }

            // If result is nullptr, no emergency was found
            if (result == nullptr)
            {
                cout << "Emergency not found." << endl;
            }
            else
            {
                // Calls Fire or Flood display automatically
                result->display();
            }
        }

        // OPTION 6: Updating severity of a pending emergency
        else if (choice == 6)
        {
            int id;
            cout << "Enter Emergency ID: ";
            cin >> id;
            if (cin.fail())
            {
                cout << "Invalid number. Program closed." << endl;
                return 0;
            }
            int severity;
            cout << "Enter new severity (1-5): ";
            cin >> severity;
            if (cin.fail())
            {
                cout << "Invalid number. Program closed." << endl;
                return 0;
            }

            bool updated = center.changeSeverity(id, severity);

            if (updated)
            {
                cout << "Severity updated successfully." << endl;
            }
            else
            {
                cout << "Update failed. Check ID, severity or status." << endl;
            }
        }

        // If user enters a number other than 0 to 6

        else if (choice != 0)
        {
            cout << "Invalid menu choice." << endl;
        }

    } while (choice != 0);

    cout << "Program closed." << endl;

    return 0;
}
