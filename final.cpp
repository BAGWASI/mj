/*
    Deltanix Systems Water Safety Calculator 1.0
    Author: Marion kiprotich
    Student ID: 5031001
    Date: 10/1/2026
*/

#include <iostream>   // For input and output
#include <fstream>    // For file operations
#include <string>     // For string operations
#include <vector>     // For dynamic arrays

using namespace std;  // Use standard namespace

// Write message to log file
void writeLog(string message, ofstream& logFile) {
    logFile << message << endl;  // Write message and newline
}

// Print to screen and write to log file
void printAndLog(string message, ofstream& logFile) {
    cout << message << endl;     // Display to screen
    logFile << message << endl;  // Write to log file
}

// Convert Celsius to Fahrenheit
double celsiusToFahrenheit(double celsius) {
    return (celsius * 9.0 / 5.0) + 32.0;  // Apply conversion formula
}

// Get date from timestamp (extracts "2024-01-01" from "2024-01-01T00:00:00")
string extractDate(string timestamp) {
    for (int i = 0; i < timestamp.length(); i++) {  // Loop through each character
        if (timestamp[i] == 'T') {                  // Find the 'T' separator
            return timestamp.substr(0, i);          // Return everything before 'T'
        }
    }
    return timestamp;  // Return whole string if no 'T' found
}

// Format number to 3 decimal places
string formatTo3Decimals(double value) {
    int wholePart = (int)value;                           // Get whole number part
    int decimalPart = (int)((value - wholePart) * 1000 + 0.5);  // Get 3 decimal digits
    
    // Convert to string manually
    string result = to_string(wholePart) + ".";  // Add whole part and decimal point
    
    if (decimalPart < 100) result += "0";  // Add leading zero if needed
    if (decimalPart < 10) result += "0";   // Add second leading zero if needed
    result += to_string(decimalPart);      // Add decimal digits
    
    return result;  // Return formatted string
}

// Read CSV file and extract data
bool readCSVFile(string filename, vector<double>& values, vector<string>& dates,
                 string& stationName, string& stationNumber, string& parameterType) {
    
    ifstream file(filename);  // Open file for reading
    if (!file.is_open()) {    // Check if file opened successfully
        return false;         // Return false if file not found
    }
    
    string line;  // Variable to store each line
    while (getline(file, line)) {  // Read file line by line
        
        if (line.length() > 0 && line[0] == '#') {  // Check if metadata line
            
            // Look for station long name
            bool foundStationName = false;
            for (int i = 0; i < line.length() - 18; i++) {
                if (line.substr(i, 18) == "#Station Long Name") {  // Check for exact match
                    foundStationName = true;
                    break;
                }
            }
            if (foundStationName) {
                for (int i = 0; i < line.length(); i++) {
                    if (line[i] == '\t') {              // Find tab character
                        stationName = line.substr(i + 1);  // Get text after tab
                        break;
                    }
                }
            }
            
            // Look for station number
            bool foundStationNum = false;
            for (int i = 0; i < line.length() - 15; i++) {
                if (line.substr(i, 15) == "#Station Number") {  // Check for exact match
                    foundStationNum = true;
                    break;
                }
            }
            if (foundStationNum) {
                for (int i = 0; i < line.length(); i++) {
                    if (line[i] == '\t') {                 // Find tab character
                        stationNumber = line.substr(i + 1);  // Get text after tab
                        break;
                    }
                }
            }
            
            // Look for parameter type
            bool foundParam = false;
            for (int i = 0; i < line.length() - 20; i++) {
                if (line.substr(i, 20) == "#Parameter Type Name") {  // Check for exact match
                    foundParam = true;
                    break;
                }
            }
            if (foundParam) {
                for (int i = 0; i < line.length(); i++) {
                    if (line[i] == '\t') {                   // Find tab character
                        parameterType = line.substr(i + 1);  // Get text after tab
                        break;
                    }
                }
            }
            
            continue;  // Skip to next line
        }
        
        if (line.length() == 0) {  // Check if empty line
            continue;              // Skip to next line
        }
        
        // Parse data line
        string timestamp = "";  // Store timestamp
        string valueString = "";  // Store value
        int tabCount = 0;  // Count tabs found
        int startPos = 0;  // Starting position for substring
        
        for (int i = 0; i < line.length(); i++) {  // Loop through line
            if (line[i] == '\t') {  // Found a tab
                if (tabCount == 0) {  // First tab - timestamp is before it
                    timestamp = line.substr(startPos, i - startPos);
                    startPos = i + 1;  // Next field starts after tab
                } else if (tabCount == 1) {  // Second tab - value is before it
                    valueString = line.substr(startPos, i - startPos);
                    break;  // We have what we need
                }
                tabCount++;  // Increment tab counter
            }
        }
        
        if (timestamp.length() > 0 && valueString.length() > 0) {  // Check if both have data
            string dateOnly = extractDate(timestamp);  // Extract date from timestamp
            dates.push_back(dateOnly);                 // Add date to vector
            
            try {
                double val = stod(valueString);  // Convert string to double
                values.push_back(val);           // Add value to vector
            } catch (...) {           // If conversion fails
                dates.pop_back();     // Remove the date we just added
            }
        }
    }
    
    file.close();  // Close the file
    return true;   // Return success
}

// Find maximum value and its date
void findMaximum(vector<double> values, vector<string> dates, double& maxValue, string& maxDate) {
    maxValue = values[0];  // Start with first value as max
    maxDate = dates[0];    // Start with first date
    
    for (int i = 1; i < values.size(); i++) {  // Loop through remaining values
        if (values[i] > maxValue) {            // If current value is bigger
            maxValue = values[i];              // Update max value
            maxDate = dates[i];                // Update max date
        }
    }
}

// Find minimum value and its date
void findMinimum(vector<double> values, vector<string> dates, double& minValue, string& minDate) {
    minValue = values[0];  // Start with first value as min
    minDate = dates[0];    // Start with first date
    
    for (int i = 1; i < values.size(); i++) {  // Loop through remaining values
        if (values[i] < minValue) {            // If current value is smaller
            minValue = values[i];              // Update min value
            minDate = dates[i];                // Update min date
        }
    }
}

// Calculate average
double calculateAverage(vector<double> values) {
    double sum = 0;  // Initialize sum to zero
    for (int i = 0; i < values.size(); i++) {  // Loop through all values
        sum = sum + values[i];                 // Add each value to sum
    }
    return sum / values.size();  // Return average
}

int main() {
    // Open log file
    ofstream logFile("log.txt");  // Create/open log file
    logFile << "=== Deltanix Systems Water Safety Calculator Log ===\n\n";  // Write header
    
    // Display welcome message
    printAndLog("Deltanix Systems Water Safety Calculator 1.0", logFile);
    printAndLog("Name: [Marion Kiprotich]", logFile);
    printAndLog("Student ID: [5031001]", logFile);
    printAndLog("Date Due: [10/01/2026]", logFile);
    printAndLog("Completed Up To: Part 1\n", logFile);
    
    // Main program loop
    while (true) {  // Infinite loop until user exits
        
        // Get temperature unit from user
        string userInput;         // Store user input
        char temperatureUnit;     // Store final unit choice
        bool validInput = false;  // Flag for valid input
        
        while (!validInput) {  // Keep asking until valid
            printAndLog("Would you like the temperature values in Celsius or Fahrenheit?", logFile);
            printAndLog("(Enter 'C' for Celsius or 'F' for Fahrenheit):", logFile);
            
            cin >> userInput;           // Get user input
            writeLog(userInput, logFile);  // Log the input
            
            if (userInput.length() > 0) {         // Check if input is not empty
                userInput[0] = toupper(userInput[0]);  // Convert to uppercase
            }
            
            if (userInput == "C" || userInput == "F") {  // Check if valid
                temperatureUnit = userInput[0];          // Store the unit
                validInput = true;                       // Set flag to exit loop
            } else {
                printAndLog("Error: Invalid input. Please enter 'C' or 'F'", logFile);  // Show error
            }
        }
        
        // Process temperature file
        printAndLog("\nProcessing Water_Temperature.csv...", logFile);
        
        vector<double> temperatureValues;    // Store temperature values
        vector<string> temperatureDates;     // Store corresponding dates
        string tempStationName, tempStationNumber, tempParameterType;  // Store metadata
        
        bool tempFileRead = readCSVFile("Water_Temperature.csv", temperatureValues, temperatureDates,
                                        tempStationName, tempStationNumber, tempParameterType);
        
        if (tempFileRead) {  // Check if file was read successfully
            // Display station information
            printAndLog("\nParameter Type: " + tempParameterType, logFile);
            printAndLog("BARWON RIVER @GEELONG: " + tempStationName, logFile);
            printAndLog("233217: " + tempStationNumber, logFile);
            
            // Calculate statistics
            double maxValue, minValue, avgValue;  // Variables for results
            string maxDate, minDate;               // Variables for dates
            
            findMaximum(temperatureValues, temperatureDates, maxValue, maxDate);  // Find max
            findMinimum(temperatureValues, temperatureDates, minValue, minDate);  // Find min
            avgValue = calculateAverage(temperatureValues);                       // Calculate average
            
            // Convert if user chose Fahrenheit
            string unitLabel;  // Label for display
            if (temperatureUnit == 'F') {      // If Fahrenheit chosen
                maxValue = celsiusToFahrenheit(maxValue);  // Convert max
                minValue = celsiusToFahrenheit(minValue);  // Convert min
                avgValue = celsiusToFahrenheit(avgValue);  // Convert average
                unitLabel = "°F";  // Set label
            } else {
                unitLabel = "°C";  // Set Celsius label
            }
            
            // Display results
            printAndLog("\nMaximum Value: " + formatTo3Decimals(maxValue) + " " + unitLabel + ", Date: " + maxDate, logFile);
            printAndLog("Minimum Value: " + formatTo3Decimals(minValue) + " " + unitLabel + ", Date: " + minDate, logFile);
            printAndLog("Average Value: " + formatTo3Decimals(avgValue) + " " + unitLabel, logFile);
        }
        
        // Process water level file
        printAndLog("\nProcessing Water_Course_Level.csv...", logFile);
        
        vector<double> levelValues;      // Store level values
        vector<string> levelDates;       // Store corresponding dates
        string levelStationName, levelStationNumber, levelParameterType;  // Store metadata
        
        bool levelFileRead = readCSVFile("Water_Course_Level.csv", levelValues, levelDates,
                                         levelStationName, levelStationNumber, levelParameterType);
        
        if (levelFileRead) {  // Check if file was read successfully
            // Display station information
            printAndLog("\nParameter Type: " + levelParameterType, logFile);
            printAndLog("BARWON GEELON: " + levelStationName, logFile);
            printAndLog("Station Number: " + levelStationNumber, logFile);
            
            // Calculate statistics
            double maxValue, minValue, avgValue;  // Variables for results
            string maxDate, minDate;               // Variables for dates
            
            findMaximum(levelValues, levelDates, maxValue, maxDate);  // Find max
            findMinimum(levelValues, levelDates, minValue, minDate);  // Find min
            avgValue = calculateAverage(levelValues);                 // Calculate average
            
            // Display results
            printAndLog("\nMaximum Value: " + formatTo3Decimals(maxValue) + ", Date: " + maxDate, logFile);
            printAndLog("Minimum Value: " + formatTo3Decimals(minValue) + ", Date: " + minDate, logFile);
            printAndLog("Average Value: " + formatTo3Decimals(avgValue), logFile);
        }
        
        // Ask user if they want to exit
        char exitChoice;      // Store exit choice
        validInput = false;   // Reset validation flag
        
        while (!validInput) {  // Keep asking until valid
            printAndLog("\nDo you wish to exit? (Enter 'Y' for Yes or 'N' for No):", logFile);
            
            cin >> userInput;           // Get user input
            writeLog(userInput, logFile);  // Log the input
            
            if (userInput.length() > 0) {         // Check if input is not empty
                userInput[0] = toupper(userInput[0]);  // Convert to uppercase
            }
            
            if (userInput == "Y" || userInput == "N") {  // Check if valid
                exitChoice = userInput[0];               // Store the choice
                validInput = true;                       // Set flag to exit loop
            } else {
                printAndLog("Error: Invalid input. Please enter 'Y' or 'N'", logFile);  // Show error
            }
        }
        
        // Exit or restart
        if (exitChoice == 'Y') {  // If user wants to exit
            printAndLog("\nThank you for using the Deltanix Systems Water Safety Calculator!", logFile);
            break;  // Exit the main loop
        }
        
        printAndLog("\nRestarting program...\n", logFile);  // Show restart message
    }
    
    // Close log file
    logFile.close();  // Close the file
    
    return 0;  // End program
}