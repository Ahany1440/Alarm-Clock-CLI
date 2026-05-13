#define _CRT_SECURE_NO_WARNINGS // Tell the compiler to allow 'unsafe' functions like localtime
#include <iostream>             // Include for standard console input/output (cin/cout)
#include <ctime>                // Include for accessing and manipulating system time
#include <thread>               // Include for thread functions like putting the loop to sleep
#include <chrono>               // Include for time duration units (seconds/milliseconds)
#include <iomanip>              // Include for formatting output (setfill/setw)
#include <windows.h>            // Include for Windows-specific features like Beep() and system()
#include <conio.h>              // Include for _kbhit() and _getch() to detect keypresses
using namespace std;            // Use standard namespace to avoid typing std:: before commands

/**
 * CONCEPT: ENCAPSULATION
 * This class wraps all data and logic into one object to keep code organized.
 */
class AlarmSystem {             // Start of the AlarmSystem class definition
private:                        // Private section: Data here cannot be touched from main()
    int targetHour;             // Integer variable to store the alarm's target hour
    int targetMinute;           // Integer variable to store the alarm's target minute
    bool isActive;              // Boolean variable to track if the alarm is currently running

    /**
     * triggerAlert() - Handles the alarm sound and the visual interface
     */
    void triggerAlert() {       // Start of triggerAlert function
        system("color 0C");     // Changes the console text to bright Red
        cout << "\n\n  ###########################################" << endl; // UI line
        cout << "  # [!] ALERT: TIME PARAMETERS REACHED      #" << endl; // UI message
        cout << "  ###########################################" << endl; // UI line
        cout << "\n  >> PRESS ANY KEY TO STOP..." << endl;              // Instruction line

        while (!_kbhit()) {     // Keep looping the sound as long as NO key is pressed
            for (int i = 0; i < 3; i++) {       // Start a loop for frequency shifts
                Beep(2000 + (i * 300), 50);     // Play a rising frequency beep
                Beep(3000 - (i * 300), 50);     // Play a falling frequency beep
            }                                   // End of frequency loop
            for (int i = 0; i < 2; i++) {       // Start a loop for steady rhythmic beeps
                Beep(1500, 60);                 // Play a high-pitched beep
                Sleep(20);                      // Windows-specific short sleep delay
            }                                   // End of rhythmic loop
            Sleep(200);                         // Wait 200ms between sound patterns
        }                                       // End of the while loop (key was pressed)

        _getch();               // Read and discard the keypress from the keyboard buffer
        system("color 0A");     // Reset the console color to green
        cout << "\n  [SUCCESS] Alarm Stopped. System Standby." << endl; // Completion message
        
        Beep(1000, 100);        // Play a short success note (1000Hz)
        Beep(1500, 100);        // Play a medium success note (1500Hz)
        Beep(2500, 400);        // Play a final long high success note (2500Hz)
        
        isActive = false;       // Set the flag to false so the monitoring loop ends
    }                           // End of triggerAlert function

public:                         // Public section: These methods can be called from main()
    /**
     * THE CONSTRUCTOR
     * Initializes the object with safe default values immediately.
     */
    AlarmSystem() : targetHour(0), targetMinute(0), isActive(false) {} // Member initializer list
    /**
     * configureSchedule() - The user interface for setting the alarm
     */
    void configureSchedule() {  // Start of configuration function
        system("cls");          // Clear the console screen for a fresh start
        cout << "  ________________________________________________" << endl; // UI Header
        cout << " |            ALARM CLOCK CLI (CLASS)             |" << endl; // UI Title
        cout << " |________________________________________________|" << endl; // UI Footer
        cout << "\n  [CONFIG] Enter Target Hour (0-23): "; // Ask for hour input
        cin >> targetHour;                                 // Read hour from user
        cout << "  [CONFIG] Enter Target Minute (0-59): "; // Ask for minute input
        cin >> targetMinute;                               // Read minute from user
        isActive = true;        // Set alarm to true so it is ready to monitor
        system("cls");          // Clear the screen again before monitoring starts
    }                           // End of configureSchedule function
    /**
     * monitor() - The loop that watches the clock
     */
    void monitor() {            // Start of monitor function
        while (isActive) {      // Keep running as long as isActive is true
            time_t now = time(0);       // Get the current Unix Epoch time (total seconds)
            tm *ltm = localtime(&now);  // Convert seconds into local time struct (tm)
            // UI Refresh: \r moves cursor to start of line to update time in place
            cout << "\r  [ MONITORING ]  TIME: " << setfill('0') // Print leading zero if needed
                 << setw(2) << ltm->tm_hour << ":"               // Print 2-digit hour
                 << setw(2) << ltm->tm_min << ":"                // Print 2-digit minute
                 << setw(2) << ltm->tm_sec                       // Print 2-digit second
                 << "  |  TARGET: " << setw(2) << targetHour << ":" // Print target hour
                 << setw(2) << targetMinute << flush;            // Print target min and flush buffer
            // LOGIC: Check if current system time matches the user's alarm time
            if (ltm->tm_hour == targetHour && ltm->tm_min == targetMinute) { // Comparison check
                triggerAlert(); // Call the alarm sound if times match
            }                   // End of if check
            // RESOURCE MANAGEMENT: Keep CPU usage low on modern processors
            this_thread::sleep_for(chrono::seconds(1)); // Pause for exactly 1 second
        }                       // End of monitoring loop
    }                           // End of monitor function
};                              // End of class definition

int main() {                    // Start of main program
    system("color 0B");         // Set initial console color theme to light Cyan
    AlarmSystem scheduler;      // Create an object of AlarmSystem in memory
    scheduler.configureSchedule(); // Run the setup routine
    scheduler.monitor();           // Start the real-time clock monitoring
    return 0;                   // Return 0 to indicate program finished successfully
}                               // End of main program
