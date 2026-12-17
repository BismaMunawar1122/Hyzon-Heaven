#include <iostream>  // Allows using cout and cin for screen output and keyboard input
#include <fstream>   // Allows reading from and writing to text files
#include <string>    // Allows using the string data type for text
#include <vector>    // Allows using dynamic arrays (vectors) that grow automatically
#include <iomanip>   // Allows formatting output neatly (like setw)
#include <cctype>    // Allows converting lowercase letters to uppercase (toupper)

using namespace std; // Lets us write cout and string instead of std::cout and std::string

const int BLOOD_TYPE_COUNT = 8; // Total number of blood groups

// List of all 8 valid blood types
const string BLOOD_TYPES[BLOOD_TYPE_COUNT] = 
{
    "A+", "A-", "B+", "B-", "AB+", "AB-", "O+", "O-"
};

// Compatibility chart: 1 means compatible, 0 means incompatible
// Rows = Donor blood type, Columns = Patient blood type
const bool CAN_DONATE[BLOOD_TYPE_COUNT][BLOOD_TYPE_COUNT] = 
{
    { 1, 0, 0, 0, 1, 0, 0, 0 }, // A+ can donate to A+, AB+
    { 1, 1, 0, 0, 1, 1, 0, 0 }, // A- can donate to A+, A-, AB+, AB-
    { 0, 0, 1, 0, 1, 0, 0, 0 }, // B+ can donate to B+, AB+
    { 0, 0, 1, 1, 1, 1, 0, 0 }, // B- can donate to B+, B-, AB+, AB-
    { 0, 0, 0, 0, 1, 0, 0, 0 }, // AB+ can donate only to AB+
    { 0, 0, 0, 0, 1, 1, 0, 0 }, // AB- can donate to AB+, AB-
    { 1, 0, 1, 0, 1, 0, 1, 0 }, // O+ can donate to all positive types
    { 1, 1, 1, 1, 1, 1, 1, 1 }  // O- is the universal donor (can donate to everyone)
};

// Blueprint for storing a date
struct Date {
    int day;   // Day of the month (1-31)
    int month; // Month of the year (1-12)
    int year;  // Four-digit year
};

// Blueprint for storing all information about one donor
struct Donor 
{
    int id;               // Unique ID number for the donor
    string fullName;      // Donor's full name
    int bloodIndex;       // Position in BLOOD_TYPES array (0 to 7)
    int age;              // Donor's age in years
    double weight;        // Donor's weight in kilograms
    string address;       // Donor's home address
    string phone;         // Donor's contact phone number
    Date lastDonation;    // Date of their most recent blood donation
    int totalDonations;   // Total number of times they have donated
    bool isActive;        // True if available to donate, false if inactive
};

// Global variables accessible throughout the program
vector<Donor> donorList;       // Dynamic list storing all registered donors
Date currentDate = { 1, 1, 1 }; // Stores today's date

// Helper function: Converts any string to ALL UPPERCASE
string toUpperCase(string text)
{
    for (int i = 0; i < text.length(); i++) // Loop through every character
    { 
        text[i] = toupper(text[i]);           // Convert character to uppercase
    }
    return text;                              // Return the uppercase string
}

// Helper function: Finds the index (0-7) of a blood type string, or -1 if invalid
int getBloodIndex(string bloodType)
{
    bloodType = toUpperCase(bloodType);       // Convert input like "a+" to "A+"
    for (int i = 0; i < BLOOD_TYPE_COUNT; i++)  // Check all 8 blood types
    {
        if (BLOOD_TYPES[i] == bloodType) // If a match is found
        {   
            return i;                         // Return its index position
        }
    }
    return -1;                                // Return -1 if not found
}

// Helper function: Simple date check (ensures day, month, and year are reasonable)
bool isValidDate(Date d) 
{
    if (d.day < 1 || d.day > 31) return false;       // Day must be 1 to 31
    if (d.month < 1 || d.month > 12) return false;   // Month must be 1 to 12
    if (d.year < 1 || d.year > 9999) return false;// Year must be 1 to 9999
    return true;                                     // Date passed all checks
}

// Helper function: Converts a date into an approximate total number of days
int dateToTotalDays(Date d) 
{
    return (d.year * 365) + (d.month * 30) + d.day; // Simple formula to compare dates
}

// Helper function: Checks if 90 days have passed since the donor's last donation
bool isCooldownDone(Donor d)
{
    if (d.totalDonations == 0) return true; // First-time donors have no cooldown
    int daysPassed = dateToTotalDays(currentDate) - dateToTotalDays(d.lastDonation); // Calculate days since last donation
    return daysPassed >= 90;                // True if at least 90 days have passed
}

// Helper function: Returns a title badge based on total donations
string getDonorBadge(int donations) 
{
    if (donations >= 6) return "Platinum Hero";   // 6 or more donations
    if (donations >= 3) return "Life Saver";      // 3 to 5 donations
    if (donations >= 1) return "First Responder"; // 1 or 2 donations
    return "New Member";                          // 0 donations
}

// Helper function: Saves all donors from donorList into "donors.txt"
void saveDatabase() 
{
    ofstream outFile("donors.txt"); // Open file for writing
    if (!outFile)// Check if file failed to open
    {                 
        cout << "Error: Could not save to donors.txt.\n";
        return;                     // Exit function early
    }

    outFile << donorList.size() << '\n'; // Write total number of donors on line 1
    for (int i = 0; i < donorList.size(); i++)// Loop through every donor in vector
    { 
        outFile << donorList[i].id << '\n';                 // Save ID
        outFile << donorList[i].fullName << '\n';           // Save Name
        outFile << donorList[i].bloodIndex << '\n';         // Save Blood Index
        outFile << donorList[i].age << '\n';                // Save Age
        outFile << donorList[i].weight << '\n';             // Save Weight
        outFile << donorList[i].address << '\n';            // Save Address
        outFile << donorList[i].phone << '\n';              // Save Phone
        outFile << donorList[i].lastDonation.day << '\n';   // Save Last Donation Day
        outFile << donorList[i].lastDonation.month << '\n'; // Save Last Donation Month
        outFile << donorList[i].lastDonation.year << '\n';  // Save Last Donation Year
        outFile << donorList[i].totalDonations << '\n';     // Save Total Donations
        outFile << donorList[i].isActive << '\n';           // Save Active Status (1 or 0)
    }
    outFile.close(); // Close the file when done
}

// Helper function: Loads saved donors from "donors.txt" into donorList
void loadDatabase()
{
    ifstream inFile("donors.txt"); // Open file for reading
    if (!inFile)  // If file does not exist yet
    {                
        cout << "No saved database found. Starting fresh.\n";
        return;                    // Exit function early
    }

    donorList.clear();             // Clear current vector before loading
    string line;                   // Temporary variable to hold each line read from file

    if (!getline(inFile, line)) return; // Read first line (number of donors)
    int count = stoi(line);        // Convert string to integer

    for (int i = 0; i < count; i++)// Loop once for each saved donor
    { 
        Donor tempDonor;           // Create a temporary Donor struct

        getline(inFile, line); tempDonor.id = stoi(line);                 // Read ID
        getline(inFile, tempDonor.fullName);                              // Read Full Name
        getline(inFile, line); tempDonor.bloodIndex = stoi(line);         // Read Blood Index
        getline(inFile, line); tempDonor.age = stoi(line);                // Read Age
        getline(inFile, line); tempDonor.weight = stod(line);             // Read Weight
        getline(inFile, tempDonor.address);                               // Read Address
        getline(inFile, tempDonor.phone);                                 // Read Phone
        getline(inFile, line); tempDonor.lastDonation.day = stoi(line);   // Read Day
        getline(inFile, line); tempDonor.lastDonation.month = stoi(line); // Read Month
        getline(inFile, line); tempDonor.lastDonation.year = stoi(line);  // Read Year
        getline(inFile, line); tempDonor.totalDonations = stoi(line);     // Read Total Donations
        getline(inFile, line); tempDonor.isActive = (stoi(line) == 1);    // Read Active Status

        donorList.push_back(tempDonor); // Add loaded donor into the vector
    }
    inFile.close(); // Close the file
    cout << "Loaded " << donorList.size() << " donor(s) from database.\n";
}

int main() 
{
    cout << "\n====== LIFELINE BLOOD DONOR SYSTEM ======\n";

    // Get today's date using a simple do-while loop
    do 
    {
        cout << "Enter today's date (DD MM YYYY): ";
        cin >> currentDate.day >> currentDate.month >> currentDate.year; // Read day, month, year
        if (!isValidDate(currentDate)) // Check if date is valid
        { 
            cout << "Invalid date. Please try again.\n";
        }
    } while (!isValidDate(currentDate)); // Repeat until a valid date is entered

    loadDatabase(); // Load existing donors from donors.txt

    int menuChoice = 0; // Variable to store user's menu selection

    // Main program loop: keeps showing the menu until user chooses 8 (Save and exit)
    do
    {
        cout << "\n------ MAIN MENU ------\n"
            << "1. Register a donor\n"
            << "2. Emergency donor search\n"
            << "3. Record completed donation\n"
            << "4. View donors and leaderboard\n"
            << "5. Ready donor counts\n"
            << "6. Update donor record\n"
            << "7. Delete donor record\n"
            << "8. Save and exit\n"
            << "Choice: ";
        cin >> menuChoice; // Read user's menu choice

        switch (menuChoice) 
        {
            // OPTION 1: REGISTER A NEW DONOR
        case 1: 
        {
            Donor newDonor; // Create a new Donor object to fill out

            // Ask for a unique positive ID
            bool idTaken;
            do 
            {
                idTaken = false; // Reset flag
                cout << "Donor ID: ";
                cin >> newDonor.id; // Read ID

                for (int i = 0; i < donorList.size(); i++) // Check if ID already exists
                { 
                    if (donorList[i].id == newDonor.id) 
                    {
                        idTaken = true;
                        cout << "That ID is already in use.\n";
                    }
                }
                if (newDonor.id <= 0) cout << "ID must be greater than 0.\n";
            } while (newDonor.id <= 0 || idTaken); // Repeat if ID is invalid or duplicate

            cin.ignore(); // Clear leftover newline character before using getline
            cout << "Full name: ";
            getline(cin, newDonor.fullName); // Read full name (allows spaces)

            // Ask for valid age (18 to 60)
            do 
            {
                cout << "Age (18 to 60): ";
                cin >> newDonor.age;
                if (newDonor.age < 18 || newDonor.age > 60)
                {
                    cout << "Donor must be between 18 and 60 years old.\n";
                }
            } while (newDonor.age < 18 || newDonor.age > 60);

            // Ask for valid weight (at least 50 kg)
            do 
            {
                cout << "Mass in kg (minimum 50 kg): ";
                cin >> newDonor.weight;
                if (newDonor.weight < 50.0) 
                {
                    cout << "Weight must be at least 50 kg.\n";
                }
            } while (newDonor.weight < 50.0);

            // Ask for valid blood group
            string bloodInput;
            do
            {
                cout << "Blood group (A+, A-, B+, B-, AB+, AB-, O+, O-): ";
                cin >> bloodInput;
                newDonor.bloodIndex = getBloodIndex(bloodInput); // Convert text to index (0-7)
                if (newDonor.bloodIndex == -1)
                {
                    cout << "Invalid blood group.\n";
                }
            } while (newDonor.bloodIndex == -1);

            // Ask for unique phone number
            bool phoneTaken;
            do 
            {
                phoneTaken = false;
                cout << "Phone number (no spaces): ";
                cin >> newDonor.phone;
                for (int i = 0; i < donorList.size(); i++) // Check for duplicate phone
                { 
                    if (donorList[i].phone == newDonor.phone) 
                    {
                        phoneTaken = true;
                        cout << "That phone number is already registered.\n";
                    }
                }
            } while (phoneTaken);

            cin.ignore(); // Clear newline before reading address
            cout << "Home Address: ";
            getline(cin, newDonor.address); // Read full address (allows spaces)

            // Ask if they have donated before (accepts 'Y', 'y', 'N', or 'n')
            char donatedBefore;
            do 
            {
                cout << "Has this person donated before? (Y/N): ";
                cin >> donatedBefore;
                if (donatedBefore != 'Y' && donatedBefore != 'y' &&
                    donatedBefore != 'N' && donatedBefore != 'n')
                {
                    cout << "Please enter Y or N.\n";
                }
            } while (donatedBefore != 'Y' && donatedBefore != 'y' &&
                donatedBefore != 'N' && donatedBefore != 'n');

            // Check if answer was Yes ('Y' or 'y')
            if (donatedBefore == 'Y' || donatedBefore == 'y') 
            {
                // Ask for last donation date
                do 
                {
                    cout << "Last donation date (DD MM YYYY): ";
                    cin >> newDonor.lastDonation.day >> newDonor.lastDonation.month >> newDonor.lastDonation.year;
                    if (!isValidDate(newDonor.lastDonation))
                    {
                        cout << "Invalid date.\n";
                    }
                } while (!isValidDate(newDonor.lastDonation));

                // Ask for number of past donations
                do 
                {
                    cout << "Number of past donations: ";
                    cin >> newDonor.totalDonations;
                } while (newDonor.totalDonations < 1);
            }
            else
            {
                newDonor.lastDonation = currentDate; // Set date to today
                newDonor.totalDonations = 0;         // Zero past donations
            }

            newDonor.isActive = true;       // Set donor as active by default
            donorList.push_back(newDonor);  // Add new donor to the vector
            saveDatabase();                 // Save updated list to file
            cout << "Donor registered successfully!\n";
            break;
        }

              // OPTION 2: EMERGENCY DONOR SEARCH
        case 2: 
        {
            cin.ignore(); // Clear newline character
            string patientName, hospitalName, hospitalAddress;
            cout << "Patient name: ";
            getline(cin, patientName);      // Read patient name
            cout << "Hospital name: ";
            getline(cin, hospitalName);     // Read hospital name
            cout << "Hospital address: ";
            getline(cin, hospitalAddress);  // Read hospital address

            int neededBloodIndex;
            string bloodInput;
            do 
            {
                cout << "Required blood group: ";
                cin >> bloodInput;
                neededBloodIndex = getBloodIndex(bloodInput); // Find blood type index
                if (neededBloodIndex == -1) cout << "Invalid blood group.\n";
            } while (neededBloodIndex == -1);

            vector<Donor> matchedDonors; // Temporary vector to hold compatible donors

            // Find all active, cooldown-complete donors with compatible blood
            for (int i = 0; i < donorList.size(); i++) {
                bool isCompatible = CAN_DONATE[donorList[i].bloodIndex][neededBloodIndex];
                if (isCompatible && donorList[i].isActive && isCooldownDone(donorList[i]))
                {
                    matchedDonors.push_back(donorList[i]); // Add to matches
                }
            }

            if (matchedDonors.empty())// Check if no matches were found
            { 
                cout << "No active, eligible donors found.\n";
            }
            else 
            {
                // Sort matches by totalDonations (highest first) using Bubble Sort
                for (int i = 0; i < matchedDonors.size() - 1; i++)
                {
                    for (int j = 0; j < matchedDonors.size() - i - 1; j++) 
                    {
                        if (matchedDonors[j + 1].totalDonations > matchedDonors[j].totalDonations)
                        {
                            Donor temp = matchedDonors[j];               // Swap donors
                            matchedDonors[j] = matchedDonors[j + 1];
                            matchedDonors[j + 1] = temp;
                        }
                    }
                }

                // Display matched donors on screen
                cout << "\n------ COMPATIBLE DONORS FOUND ------\n";
                for (int i = 0; i < matchedDonors.size(); i++)
                {
                    cout << i + 1 << ". " << matchedDonors[i].fullName
                        << " | Blood: " << BLOOD_TYPES[matchedDonors[i].bloodIndex]
                        << " | Phone: " << matchedDonors[i].phone
                        << " | Address: " << matchedDonors[i].address << '\n';
                }

                // Save top 3 matches to urgent_requests.txt
                ofstream slipFile("urgent_requests.txt", ios::app); // Open in append mode
                if (slipFile) {
                    slipFile << "====== URGENT BLOOD REQUEST ======\n";
                    slipFile << "Date: " << currentDate.day << "/" << currentDate.month << "/" << currentDate.year << '\n';
                    slipFile << "Patient: " << patientName << " | Hospital: " << hospitalName << " (" << hospitalAddress << ")\n";
                    slipFile << "Required Blood: " << BLOOD_TYPES[neededBloodIndex] << '\n';

                    int limit; // Variable to store how many donors to save
                    if (matchedDonors.size() < 3) // Check if fewer than 3 donors were found
                    {
                        limit = matchedDonors.size(); // Save all available matches
                    }
                    else // Otherwise (3 or more donors were found)
                    {
                        limit = 3; // Only save the top 3 matches
                    }

                    // Write the top contacts into urgent_requests.txt
                    for (int i = 0; i < limit; i++)
                    {
                        slipFile << i + 1 << ". " << matchedDonors[i].fullName
                            << " (" << BLOOD_TYPES[matchedDonors[i].bloodIndex] << ") - "
                            << matchedDonors[i].phone << " | " << matchedDonors[i].address << '\n';
                    }

                    slipFile << "============================\n\n"; // Print bottom border
                    slipFile.close(); // Close the file
                    cout << "Top contacts saved to urgent_requests.txt.\n";
                }
            }
            break;
        }

              // OPTION 3: RECORD COMPLETED DONATION
        case 3: 
        {
            int searchId;
            cout << "Enter Donor ID: ";
            cin >> searchId;

            bool found = false; // Flag to track if ID exists
            for (int i = 0; i < donorList.size(); i++)
            {
                if (donorList[i].id == searchId)
                {
                    found = true;
                    if (!isCooldownDone(donorList[i]))// Check if 90 days have passed
                    { 
                        int daysPassed = dateToTotalDays(currentDate) - dateToTotalDays(donorList[i].lastDonation);
                        cout << "Cooldown active. " << (90 - daysPassed) << " day(s) remaining.\n";
                    }
                    else
                    {
                        donorList[i].lastDonation = currentDate; // Update last donation date to today
                        donorList[i].totalDonations++;           // Add 1 to total donations
                        saveDatabase();                          // Save changes
                        cout << "Donation recorded for " << donorList[i].fullName << "!\n";
                        cout << "New Badge: " << getDonorBadge(donorList[i].totalDonations) << '\n';
                    }
                }
            }
            if (!found) cout << "Donor ID not found.\n";
            break;
        }

            
        case 4:   // OPTION 4: VIEW ALL DONORS AND LEADERBOARD
        {
            if (donorList.empty()) 
            {
                cout << "No donors registered yet.\n";
            }
            else 
            {
                vector<Donor> sortedList = donorList; // Copy list so original order isn't changed

                // Sort copied list by highest donations first
                for (int i = 0; i < sortedList.size() - 1; i++) 
                {
                    for (int j = 0; j < sortedList.size() - i - 1; j++) 
                    {
                        if (sortedList[j + 1].totalDonations > sortedList[j].totalDonations) 
                        {
                            Donor temp = sortedList[j];
                            sortedList[j] = sortedList[j + 1];
                            sortedList[j + 1] = temp;
                        }
                    }
                }

                cout << "\n------ DONOR LEADERBOARD ------\n";
                for (int i = 0; i < sortedList.size(); i++) 
                {
                    string status;
                    if (!sortedList[i].isActive)
                    {
                        status = "Inactive";
                    }
                    else if (isCooldownDone(sortedList[i]))
                    {
                        status = "Ready";
                    }
                    else
                    {
                        int daysLeft = 90 - (dateToTotalDays(currentDate) - dateToTotalDays(sortedList[i].lastDonation));
                        status = "Cooldown (" + to_string(daysLeft) + " days left)";
                    }

                    cout << "ID: " << sortedList[i].id
                        << " | " << sortedList[i].fullName
                        << " | " << BLOOD_TYPES[sortedList[i].bloodIndex]
                        << " | Address: " << sortedList[i].address
                        << " | Donations: " << sortedList[i].totalDonations
                        << " | Badge: " << getDonorBadge(sortedList[i].totalDonations)
                        << " | Status: " << status << '\n';
                }
            }
            break;
        }

              // OPTION 5: READY DONOR COUNTS DASHBOARD
        case 5:
        {
            int readyCounts[BLOOD_TYPE_COUNT] = { 0 }; // Array of 8 counters initialized to 0

            for (int i = 0; i < donorList.size(); i++) 
            {
                if (donorList[i].isActive && isCooldownDone(donorList[i])) 
                {
                    readyCounts[donorList[i].bloodIndex]++; // Increment count for that blood type
                }
            }

            cout << "\n------ READY DONOR COUNTS ------\n";
            for (int b = 0; b < BLOOD_TYPE_COUNT; b++)
            {
                cout << setw(4) << left << BLOOD_TYPES[b] << ": [";
                for (int bar = 0; bar < readyCounts[b]; bar++)
                {
                    cout << "|"; // Print one bar per ready donor
                }
                cout << "] " << readyCounts[b] << " ready";
                if (readyCounts[b] <= 2) cout << " <-- LOW STOCK"; // Warn if 2 or fewer
                cout << '\n';
            }
            break;
        }

              // OPTION 6: UPDATE DONOR RECORD
        case 6:
        {
            int searchId;
            cout << "Enter Donor ID to update: ";
            cin >> searchId;

            bool found = false;
            for (int i = 0; i < donorList.size(); i++) 
            {
                if (donorList[i].id == searchId) {
                    found = true;
                    int updateChoice;
                    cout << "1. Update phone number\n"
                        << "2. Update address\n"
                        << "3. Toggle active/inactive status\n"
                        << "Choice: ";
                    cin >> updateChoice;

                    if (updateChoice == 1)
                    {
                        cout << "New phone number: ";
                        cin >> donorList[i].phone;
                    }
                    else if (updateChoice == 2) 
                    {
                        cin.ignore(); // Clear newline
                        cout << "New address: ";
                        getline(cin, donorList[i].address);
                    }
                    else if (updateChoice == 3) 
                    {
                        donorList[i].isActive = !donorList[i].isActive; // Flip true/false
                        cout << "Status is now: " << (donorList[i].isActive ? "Active" : "Inactive") << '\n';
                    }
                    else 
                    {
                        cout << "Invalid choice.\n";
                    }
                    saveDatabase(); // Save updated record
                    cout << "Record updated.\n";
                }
            }
            if (!found) cout << "Donor ID not found.\n";
            break;
        }

              // OPTION 7: DELETE DONOR RECORD
        case 7: 
        {
            int searchId;
            cout << "Enter Donor ID to delete: ";
            cin >> searchId;

            bool found = false;
            for (int i = 0; i < donorList.size(); i++)
            {
                if (donorList[i].id == searchId)
                {
                    found = true;
                    char confirm;
                    cout << "Are you sure you want to delete " << donorList[i].fullName << "? (Y/N): ";
                    cin >> confirm;

                    // Check if user typed either 'Y' OR 'y'
                    if (confirm == 'Y' || confirm == 'y')
                    {
                        donorList.erase(donorList.begin() + i); // Remove element from vector
                        saveDatabase();                         // Save updated list
                        cout << "Donor deleted.\n";
                    }
                    else 
                    {
                        cout << "Deletion cancelled.\n";
                    }
                    break; // Stop loop after deleting so index doesn't shift
                }
            }
            if (!found) cout << "Donor ID not found.\n";
            break;
        }

              // OPTION 8: SAVE AND EXIT
        case 8: 
        {
            saveDatabase(); // Final save before closing
            cout << "Database saved. Goodbye!\n";
            break;
        }

              // INVALID MENU CHOICE
        default:
        {
            cout << "Please enter a number between 1 and 8.\n";
            break;
        }
        }

    } while (menuChoice != 8); // Loop continues until user selects 8

    return 0; // End of program
}