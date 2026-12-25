#include <stdio.h>
#include <string.h>

// Maximum limits
#define MAX_USERS 100
#define MAX_RIDES 100
#define MAX_BOOKINGS 200

// Shared Area Names (used by Bareera, Hudda, Misbah, and Nadia)
char areas[8][20] = {
    "Gulshan",
    "Saddar",
    "Clifton",
    "DHA",
    "North Nazimabad",
    "Johar",
    "Malir",
    "Korangi"
};

// ============================================================
//                     DATA STRUCTURES
// ============================================================

struct User
{
    char name[50];
    char contact[20];
    char emergencyContact[20];
    char username[30];
    char password[30];
    int role; // 1 = Driver, 2 = Passenger

    // Driver details
    char license[30];
    char carPlate[20];
    char carModel[30];
    int carCapacity;
};

struct Ride
{
    int rideID;
    int driverID; // Index in users[]
    int pickupArea;
    int destinationArea;
    char date[20];
    char departureTime[20];
    int totalSeats;
    int availableSeats;
    float farePerSeat;
    int womenOnly; // 1 = Yes, 0 = No
    int active;    // 1 = Active, 0 = Cancelled (from Hudda's module)
};

struct Booking
{
    int bookingID;
    int rideID;
    int passengerID; // Index in users[]
    int seatsBooked;
    float totalFare;
    int status; // 1 = Active, 0 = Cancelled
};

// Global Arrays & Counters
struct User users[MAX_USERS];
int userCount = 0;

struct Ride rides[MAX_RIDES];
int rideCount = 0;

struct Booking bookings[MAX_BOOKINGS];
int bookingCount = 0;

// ============================================================
//                  FUNCTION DECLARATIONS
// ============================================================

// --- Nadia Khalid: Core, Admin & Reusable Validation/File Helpers ---
void clearInputBuffer();
int getValidatedInt(const char prompt[], int min, int max);
float getValidatedFloat(const char prompt[], float min);
void getNonEmptyString(const char prompt[], char dest[], int maxLen);
void loadUsers();
void saveUsers();
void loadRides();
void saveRides();
void adminMenu();
void viewAllUsers();
void viewAllRides();
void viewAllBookings();

// --- Bareera Samra: Main Menu, Users & Auth ---
void mainMenu();
void displayAreas();
void registerUser();
void loginUser();
void driverMenu(int userIndex);
void passengerMenu(int userIndex);

// --- Hudda Saqib: Drivers & Rides ---
void postRide(int userIndex);
void viewMyRides(int userIndex);
void editRide(int userIndex);
void cancelRide(int userIndex);
void viewPassengers(int userIndex);
void calculateFare(int userIndex);

// --- Misbah Irfan: Passengers & Bookings ---
void loadBookings();
void saveBookings();
void areaOverview();
void searchRidesFiltered();
void showPreBookingInfo(int rideIndex);
void bookSeat(int userIndex);
void cancelBooking(int userIndex);
void viewRideHistory(int userIndex);

// ============================================================
//     NADIA KHALID - CORE, ADMIN & VALIDATION MODULE
// ============================================================

int main()
{
    printf("\n====================================\n");
    printf("       WELCOME TO RIDEMATE!\n");
    printf("     CARPOOL MANAGEMENT SYSTEM\n");
    printf("====================================\n");

    // Load all saved data at program start (Nadia's responsibility)
    loadUsers();
    loadRides();
    loadBookings();

    // Run main menu flow
    mainMenu();

    // Save all data at program exit (Nadia's responsibility)
    saveUsers();
    saveRides();
    saveBookings();

    return 0;
}

// Reusable helper: clears leftover characters from input buffer
void clearInputBuffer()
{
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF)
    {
    }
}

// Reusable validation: safely reads an integer within [min, max]
int getValidatedInt(const char prompt[], int min, int max)
{
    int value;
    while (1)
    {
        printf("%s", prompt);
        if (scanf("%d", &value) != 1)
        {
            clearInputBuffer();
            printf("Invalid input! Please enter a valid number.\n");
            continue;
        }
        clearInputBuffer();

        if (value < min || value > max)
        {
            printf("Out of range! Please enter a value between %d and %d.\n", min, max);
            continue;
        }
        return value;
    }
}

// Reusable validation: safely reads a positive float >= min
float getValidatedFloat(const char prompt[], float min)
{
    float value;
    while (1)
    {
        printf("%s", prompt);
        if (scanf("%f", &value) != 1)
        {
            clearInputBuffer();
            printf("Invalid input! Please enter a valid amount.\n");
            continue;
        }
        clearInputBuffer();

        if (value < min)
        {
            printf("Amount must be at least %.2f!\n", min);
            continue;
        }
        return value;
    }
}

// Reusable validation: prevents empty/whitespace-only strings
void getNonEmptyString(const char prompt[], char dest[], int maxLen)
{
    while (1)
    {
        printf("%s", prompt);
        if (fgets(dest, maxLen, stdin) == NULL)
        {
            dest[0] = '\0';
            continue;
        }

        // Remove trailing newline
        size_t len = strlen(dest);
        if (len > 0 && dest[len - 1] == '\n')
        {
            dest[len - 1] = '\0';
            len--;
        }

        // Check if string has at least one non-space character
        int hasChar = 0;
        for (size_t i = 0; i < len; i++)
        {
            if (dest[i] != ' ' && dest[i] != '\t')
            {
                hasChar = 1;
                break;
            }
        }

        if (hasChar)
        {
            return;
        }
        printf("Field cannot be empty! Please try again.\n");
    }
}

// Load users from users.txt
void loadUsers()
{
    FILE *fp = fopen("users.txt", "r");
    char line[300];
    userCount = 0;

    if (fp == NULL)
    {
        return;
    }

    while (userCount < MAX_USERS && fgets(line, sizeof(line), fp) != NULL)
    {
        if (sscanf(line, "%49[^|]|%19[^|]|%19[^|]|%29[^|]|%29[^|]|%d|%29[^|]|%19[^|]|%29[^|]|%d",
                   users[userCount].name,
                   users[userCount].contact,
                   users[userCount].emergencyContact,
                   users[userCount].username,
                   users[userCount].password,
                   &users[userCount].role,
                   users[userCount].license,
                   users[userCount].carPlate,
                   users[userCount].carModel,
                   &users[userCount].carCapacity) == 10)
        {
            userCount++;
        }
    }

    fclose(fp);
}

// Save users to users.txt
void saveUsers()
{
    FILE *fp = fopen("users.txt", "w");
    if (fp == NULL)
    {
        printf("\nError: Could not save users.txt.\n");
        return;
    }

    for (int i = 0; i < userCount; i++)
    {
        fprintf(fp, "%s|%s|%s|%s|%s|%d|%s|%s|%s|%d\n",
                users[i].name,
                users[i].contact,
                users[i].emergencyContact,
                users[i].username,
                users[i].password,
                users[i].role,
                users[i].role == 1 ? users[i].license : "N/A",
                users[i].role == 1 ? users[i].carPlate : "N/A",
                users[i].role == 1 ? users[i].carModel : "N/A",
                users[i].role == 1 ? users[i].carCapacity : 0);
    }

    fclose(fp);
}

// Load rides from rides.txt
void loadRides()
{
    FILE *fp = fopen("rides.txt", "r");
    char line[300];
    rideCount = 0;

    if (fp == NULL)
    {
        return;
    }

    while (rideCount < MAX_RIDES && fgets(line, sizeof(line), fp) != NULL)
    {
        if (sscanf(line, "%d|%d|%d|%d|%19[^|]|%19[^|]|%d|%d|%f|%d|%d",
                   &rides[rideCount].rideID,
                   &rides[rideCount].driverID,
                   &rides[rideCount].pickupArea,
                   &rides[rideCount].destinationArea,
                   rides[rideCount].date,
                   rides[rideCount].departureTime,
                   &rides[rideCount].totalSeats,
                   &rides[rideCount].availableSeats,
                   &rides[rideCount].farePerSeat,
                   &rides[rideCount].womenOnly,
                   &rides[rideCount].active) == 11)
        {
            rideCount++;
        }
    }

    fclose(fp);
}

// Save rides to rides.txt
void saveRides()
{
    FILE *fp = fopen("rides.txt", "w");
    if (fp == NULL)
    {
        printf("\nError: Could not save rides.txt.\n");
        return;
    }

    for (int i = 0; i < rideCount; i++)
    {
        fprintf(fp, "%d|%d|%d|%d|%s|%s|%d|%d|%.2f|%d|%d\n",
                rides[i].rideID,
                rides[i].driverID,
                rides[i].pickupArea,
                rides[i].destinationArea,
                rides[i].date,
                rides[i].departureTime,
                rides[i].totalSeats,
                rides[i].availableSeats,
                rides[i].farePerSeat,
                rides[i].womenOnly,
                rides[i].active);
    }

    fclose(fp);
}

// Admin Panel Menu (Nadia's responsibility)
void adminMenu()
{
    char adminPass[30];
    getNonEmptyString("\nEnter Admin Password (default: admin123): ", adminPass, 30);

    if (strcmp(adminPass, "admin123") != 0)
    {
        printf("\nAccess Denied! Incorrect admin password.\n");
        return;
    }

    int choice;
    do
    {
        printf("\n================================\n");
        printf("          ADMIN PANEL\n");
        printf("================================\n");
        printf("1. View All Registered Users (%d)\n", userCount);
        printf("2. View All Rides (%d)\n", rideCount);
        printf("3. View All Bookings (%d)\n", bookingCount);
        printf("4. Back to Main Menu\n");

        choice = getValidatedInt("\nEnter your choice: ", 1, 4);

        switch (choice)
        {
        case 1:
            viewAllUsers();
            break;
        case 2:
            viewAllRides();
            break;
        case 3:
            viewAllBookings();
            break;
        case 4:
            printf("\nExiting Admin Panel...\n");
            break;
        }
    } while (choice != 4);
}

void viewAllUsers()
{
    printf("\n========== ALL REGISTERED USERS ==========\n");
    if (userCount == 0)
    {
        printf("No users registered yet.\n");
        return;
    }

    for (int i = 0; i < userCount; i++)
    {
        printf("\n----------------------------\n");
        printf("User ID           : %d\n", i + 1);
        printf("Name              : %s\n", users[i].name);
        printf("Username          : %s\n", users[i].username);
        printf("Role              : %s\n", users[i].role == 1 ? "Driver" : "Passenger");
        printf("Contact           : %s\n", users[i].contact);
        printf("Emergency Contact : %s\n", users[i].emergencyContact);

        if (users[i].role == 1)
        {
            printf("License           : %s\n", users[i].license);
            printf("Car Details       : %s (%s) - Capacity: %d\n",
                   users[i].carModel, users[i].carPlate, users[i].carCapacity);
        }
    }
    printf("\n==========================================\n");
}

void viewAllRides()
{
    printf("\n========== ALL SYSTEM RIDES ==========\n");
    if (rideCount == 0)
    {
        printf("No rides posted yet.\n");
        return;
    }

    for (int i = 0; i < rideCount; i++)
    {
        printf("\n----------------------------\n");
        printf("Ride ID         : %d\n", rides[i].rideID);
        printf("Driver          : %s\n", users[rides[i].driverID].name);
        printf("Route           : %s -> %s\n",
               areas[rides[i].pickupArea - 1],
               areas[rides[i].destinationArea - 1]);
        printf("Date & Time     : %s at %s\n", rides[i].date, rides[i].departureTime);
        printf("Seats           : %d available / %d total\n",
               rides[i].availableSeats, rides[i].totalSeats);
        printf("Fare per Seat   : Rs. %.2f\n", rides[i].farePerSeat);
        printf("Women Only      : %s\n", rides[i].womenOnly == 1 ? "Yes" : "No");
        printf("Status          : %s\n", rides[i].active == 1 ? "Active" : "Cancelled");
    }
    printf("\n======================================\n");
}

void viewAllBookings()
{
    printf("\n========== ALL SYSTEM BOOKINGS ==========\n");
    if (bookingCount == 0)
    {
        printf("No bookings recorded yet.\n");
        return;
    }

    for (int i = 0; i < bookingCount; i++)
    {
        printf("\n----------------------------\n");
        printf("Booking ID   : %d\n", bookings[i].bookingID);
        printf("Ride ID      : %d\n", bookings[i].rideID);
        printf("Passenger    : %s\n", users[bookings[i].passengerID].name);
        printf("Seats Booked : %d\n", bookings[i].seatsBooked);
        printf("Total Fare   : Rs. %.2f\n", bookings[i].totalFare);
        printf("Status       : %s\n", bookings[i].status == 1 ? "Active" : "Cancelled");
    }
    printf("\n=========================================\n");
}

// ============================================================
//       BAREERA SAMRA - MAIN MENU, AUTH & DASHBOARDS
// ============================================================

void mainMenu()
{
    int choice;

    do
    {
        printf("\n========== MAIN MENU ==========\n");
        printf("1. View Available Areas\n");
        printf("2. Register\n");
        printf("3. Login\n");
        printf("4. Admin Panel\n");
        printf("5. Exit\n");

        choice = getValidatedInt("\nEnter your choice: ", 1, 5);

        switch (choice)
        {
        case 1:
            displayAreas();
            break;
        case 2:
            registerUser();
            break;
        case 3:
            loginUser();
            break;
        case 4:
            adminMenu();
            break;
        case 5:
            printf("\nThank you for using RideMate!\n");
            break;
        }

    } while (choice != 5);
}

void displayAreas()
{
    printf("\n========== AVAILABLE AREAS ==========\n");
    for (int i = 0; i < 8; i++)
    {
        printf("%d. %s\n", i + 1, areas[i]);
    }
}

void registerUser()
{
    if (userCount >= MAX_USERS)
    {
        printf("\nRegistration limit reached!\n");
        return;
    }

    printf("\n========== USER REGISTRATION ==========\n");

    getNonEmptyString("Enter your full name: ", users[userCount].name, 50);
    getNonEmptyString("Enter your contact number: ", users[userCount].contact, 20);
    getNonEmptyString("Enter emergency contact number: ", users[userCount].emergencyContact, 20);
    getNonEmptyString("Choose a username: ", users[userCount].username, 30);

    // Check for duplicate username
    for (int i = 0; i < userCount; i++)
    {
        if (strcmp(users[i].username, users[userCount].username) == 0)
        {
            printf("\nUsername already exists! Try again.\n");
            return;
        }
    }

    getNonEmptyString("Create a password: ", users[userCount].password, 30);

    printf("\nSelect your role:\n");
    printf("1. Driver\n");
    printf("2. Passenger\n");
    users[userCount].role = getValidatedInt("Enter your choice: ", 1, 2);

    if (users[userCount].role == 1)
    {
        printf("\n========== DRIVER DETAILS ==========\n");
        getNonEmptyString("Enter driving license number: ", users[userCount].license, 30);
        getNonEmptyString("Enter car plate number: ", users[userCount].carPlate, 20);
        getNonEmptyString("Enter car model: ", users[userCount].carModel, 30);
        users[userCount].carCapacity = getValidatedInt("Enter car seating capacity (1-20): ", 1, 20);
    }
    else
    {
        strcpy(users[userCount].license, "N/A");
        strcpy(users[userCount].carPlate, "N/A");
        strcpy(users[userCount].carModel, "N/A");
        users[userCount].carCapacity = 0;
    }

    userCount++;
    saveUsers();

    printf("\n====================================\n");
    printf("     REGISTRATION SUCCESSFUL!\n");
    printf("====================================\n");
    printf("Welcome to RideMate!\n");
}

void loginUser()
{
    char enteredUsername[30];
    char enteredPassword[30];
    int found = 0;

    printf("\n========== USER LOGIN ==========\n");
    getNonEmptyString("Enter username: ", enteredUsername, 30);
    getNonEmptyString("Enter password: ", enteredPassword, 30);

    for (int i = 0; i < userCount; i++)
    {
        if (strcmp(users[i].username, enteredUsername) == 0)
        {
            found = 1;
            if (strcmp(users[i].password, enteredPassword) == 0)
            {
                printf("\nLogin Successful! Welcome, %s!\n", users[i].name);
                if (users[i].role == 1)
                {
                    printf("You are logged in as a DRIVER.\n");
                    driverMenu(i);
                }
                else
                {
                    printf("You are logged in as a PASSENGER.\n");
                    passengerMenu(i);
                }
            }
            else
            {
                printf("\nIncorrect password!\n");
            }
            break;
        }
    }

    if (found == 0)
    {
        printf("\nUsername not found! Please register first.\n");
    }
}

void driverMenu(int userIndex)
{
    int choice;

    do
    {
        printf("\n================================\n");
        printf("       DRIVER DASHBOARD\n");
        printf("================================\n");
        printf("Welcome, %s!\n", users[userIndex].name);

        printf("\n1. Post a Ride\n");
        printf("2. View My Rides\n");
        printf("3. Edit a Ride\n");
        printf("4. Cancel a Ride\n");
        printf("5. View Passengers on My Ride\n");
        printf("6. Calculate Ride Fare\n");
        printf("7. Logout\n");

        choice = getValidatedInt("\nEnter your choice: ", 1, 7);

        switch (choice)
        {
        case 1:
            postRide(userIndex);
            break;
        case 2:
            viewMyRides(userIndex);
            break;
        case 3:
            editRide(userIndex);
            break;
        case 4:
            cancelRide(userIndex);
            break;
        case 5:
            viewPassengers(userIndex);
            break;
        case 6:
            calculateFare(userIndex);
            break;
        case 7:
            printf("\nLogging out...\n");
            break;
        }

    } while (choice != 7);
}

void passengerMenu(int userIndex)
{
    int choice;

    do
    {
        printf("\n================================\n");
        printf("      PASSENGER DASHBOARD\n");
        printf("================================\n");
        printf("Welcome, %s!\n", users[userIndex].name);

        printf("\n1. Search for Rides (Pickup, Destination, Date & Women-Only)\n");
        printf("2. Area-Based Ride Overview\n");
        printf("3. Book a Seat\n");
        printf("4. Cancel Booking\n");
        printf("5. View My Bookings / Ride History\n");
        printf("6. Logout\n");

        choice = getValidatedInt("\nEnter your choice: ", 1, 6);

        switch (choice)
        {
        case 1:
            searchRidesFiltered();
            break;
        case 2:
            areaOverview();
            break;
        case 3:
            bookSeat(userIndex);
            break;
        case 4:
            cancelBooking(userIndex);
            break;
        case 5:
            viewRideHistory(userIndex);
            break;
        case 6:
            printf("\nLogging out...\n");
            break;
        }

    } while (choice != 6);
}

// ============================================================
//           HUDDA SAQIB - DRIVERS AND RIDES MODULE
// ============================================================

void postRide(int userIndex)
{
    if (rideCount >= MAX_RIDES)
    {
        printf("\nRide limit reached!\n");
        return;
    }

    printf("\n========== POST A RIDE ==========\n");
    displayAreas();

    int pickup = getValidatedInt("\nEnter pickup area number (1-8): ", 1, 8);
    int destination = getValidatedInt("Enter destination area number (1-8): ", 1, 8);

    if (pickup == destination)
    {
        printf("\nPickup and destination cannot be the same!\n");
        return;
    }

    rides[rideCount].pickupArea = pickup;
    rides[rideCount].destinationArea = destination;

    getNonEmptyString("Enter ride date (DD/MM/YYYY): ", rides[rideCount].date, 20);
    getNonEmptyString("Enter departure time (HH:MM): ", rides[rideCount].departureTime, 20);

    int seats = getValidatedInt("Enter number of seats offered: ", 1, users[userIndex].carCapacity);
    rides[rideCount].totalSeats = seats;
    rides[rideCount].availableSeats = seats;

    rides[rideCount].farePerSeat = getValidatedFloat("Enter fare per seat (Rs.): ", 1.0f);

    printf("\nIs this a women-only ride?\n1. Yes\n0. No\n");
    rides[rideCount].womenOnly = getValidatedInt("Enter choice: ", 0, 1);

    rides[rideCount].rideID = rideCount + 1;
    rides[rideCount].driverID = userIndex;
    rides[rideCount].active = 1;

    rideCount++;
    saveRides();

    printf("\n================================\n");
    printf("       RIDE POSTED SUCCESSFULLY!\n");
    printf("================================\n");
    printf("Ride ID         : %d\n", rides[rideCount - 1].rideID);
    printf("Route           : %s -> %s\n", areas[pickup - 1], areas[destination - 1]);
    printf("Available Seats : %d\n", seats);
    printf("Fare per Seat   : Rs. %.2f\n", rides[rideCount - 1].farePerSeat);
}

void viewMyRides(int userIndex)
{
    int found = 0;
    printf("\n========== MY RIDES ==========\n");

    for (int i = 0; i < rideCount; i++)
    {
        if (rides[i].driverID == userIndex)
        {
            found = 1;
            printf("\n----------------------------\n");
            printf("Ride ID         : %d\n", rides[i].rideID);
            printf("Route           : %s -> %s\n",
                   areas[rides[i].pickupArea - 1],
                   areas[rides[i].destinationArea - 1]);
            printf("Date & Time     : %s at %s\n", rides[i].date, rides[i].departureTime);
            printf("Seats           : %d available / %d total\n",
                   rides[i].availableSeats, rides[i].totalSeats);
            printf("Fare per Seat   : Rs. %.2f\n", rides[i].farePerSeat);
            printf("Women Only      : %s\n", rides[i].womenOnly == 1 ? "Yes" : "No");
            printf("Status          : %s\n", rides[i].active == 1 ? "Active" : "Cancelled");
        }
    }

    if (!found)
    {
        printf("\nYou have not posted any rides yet.\n");
    }
    printf("\n==============================\n");
}

void editRide(int userIndex)
{
    int id = getValidatedInt("\nEnter Ride ID to edit: ", 1, MAX_RIDES);
    int index = -1;

    for (int i = 0; i < rideCount; i++)
    {
        if (rides[i].rideID == id && rides[i].driverID == userIndex && rides[i].active == 1)
        {
            index = i;
            break;
        }
    }

    if (index == -1)
    {
        printf("\nActive ride not found under your account!\n");
        return;
    }

    int bookedSeats = rides[index].totalSeats - rides[index].availableSeats;

    getNonEmptyString("Enter new departure time: ", rides[index].departureTime, 20);
    int newSeats = getValidatedInt("Enter new total seats offered: ",
                                   bookedSeats > 0 ? bookedSeats : 1,
                                   users[userIndex].carCapacity);

    rides[index].totalSeats = newSeats;
    rides[index].availableSeats = newSeats - bookedSeats;
    rides[index].farePerSeat = getValidatedFloat("Enter new fare per seat (Rs.): ", 1.0f);

    printf("Women-only ride? (1 = Yes, 0 = No): ");
    rides[index].womenOnly = getValidatedInt("", 0, 1);

    saveRides();
    printf("\nRide #%d updated successfully!\n", id);
}

void cancelRide(int userIndex)
{
    int id = getValidatedInt("\nEnter Ride ID to cancel: ", 1, MAX_RIDES);
    int index = -1;

    for (int i = 0; i < rideCount; i++)
    {
        if (rides[i].rideID == id && rides[i].driverID == userIndex && rides[i].active == 1)
        {
            index = i;
            break;
        }
    }

    if (index == -1)
    {
        printf("\nActive ride not found under your account!\n");
        return;
    }

    rides[index].active = 0;
    rides[index].availableSeats = 0;
    saveRides();

    printf("\nRide #%d cancelled successfully!\n", id);
}

void viewPassengers(int userIndex)
{
    int id = getValidatedInt("\nEnter your Ride ID to view passengers: ", 1, MAX_RIDES);
    int rideValid = 0;

    for (int i = 0; i < rideCount; i++)
    {
        if (rides[i].rideID == id && rides[i].driverID == userIndex)
        {
            rideValid = 1;
            break;
        }
    }

    if (!rideValid)
    {
        printf("\nRide not found under your account!\n");
        return;
    }

    int found = 0;
    printf("\n========== PASSENGERS FOR RIDE #%d ==========\n", id);
    for (int i = 0; i < bookingCount; i++)
    {
        if (bookings[i].rideID == id && bookings[i].status == 1)
        {
            int pIdx = bookings[i].passengerID;
            printf("Passenger : %s | Contact: %s | Seats: %d\n",
                   users[pIdx].name, users[pIdx].contact, bookings[i].seatsBooked);
            found = 1;
        }
    }

    if (!found)
    {
        printf("No active passengers booked on this ride yet.\n");
    }
}

void calculateFare(int userIndex)
{
    int id = getValidatedInt("\nEnter Ride ID for fare calculation: ", 1, MAX_RIDES);
    int index = -1;

    for (int i = 0; i < rideCount; i++)
    {
        if (rides[i].rideID == id && rides[i].driverID == userIndex)
        {
            index = i;
            break;
        }
    }

    if (index == -1)
    {
        printf("\nRide not found under your account!\n");
        return;
    }

    int bookedSeats = rides[index].totalSeats - rides[index].availableSeats;
    float potentialTotal = rides[index].farePerSeat * rides[index].totalSeats;
    float earnedSoFar = rides[index].farePerSeat * bookedSeats;

    printf("\n========== FARE DETAILS ==========\n");
    printf("Fare per Passenger  : Rs. %.2f\n", rides[index].farePerSeat);
    printf("Total Seats Offered : %d\n", rides[index].totalSeats);
    printf("Booked Seats        : %d\n", bookedSeats);
    printf("Potential Full Fare : Rs. %.2f\n", potentialTotal);
    printf("Current Booked Fare : Rs. %.2f\n", earnedSoFar);
    printf("==================================\n");
}

// ============================================================
//        MISBAH IRFAN - PASSENGERS AND BOOKINGS MODULE
// ============================================================

void loadBookings()
{
    FILE *fp = fopen("bookings.txt", "r");
    bookingCount = 0;

    if (fp == NULL)
    {
        return;
    }

    while (bookingCount < MAX_BOOKINGS &&
           fscanf(fp, "%d|%d|%d|%d|%f|%d\n",
                  &bookings[bookingCount].bookingID,
                  &bookings[bookingCount].rideID,
                  &bookings[bookingCount].passengerID,
                  &bookings[bookingCount].seatsBooked,
                  &bookings[bookingCount].totalFare,
                  &bookings[bookingCount].status) == 6)
    {
        bookingCount++;
    }

    fclose(fp);
}

void saveBookings()
{
    FILE *fp = fopen("bookings.txt", "w");
    if (fp == NULL)
    {
        printf("\nError: Could not save bookings.txt.\n");
        return;
    }

    for (int i = 0; i < bookingCount; i++)
    {
        fprintf(fp, "%d|%d|%d|%d|%.2f|%d\n",
                bookings[i].bookingID,
                bookings[i].rideID,
                bookings[i].passengerID,
                bookings[i].seatsBooked,
                bookings[i].totalFare,
                bookings[i].status);
    }

    fclose(fp);
}

void areaOverview()
{
    int anyFound = 0;

    printf("\n========== AREA-BASED RIDE OVERVIEW ==========\n");
    displayAreas();

    int pickup = getValidatedInt("\nSelect your Pickup Area number (1-8): ", 1, 8);
    printf("\n--- Available Cars From %s ---\n", areas[pickup - 1]);

    for (int d = 1; d <= 8; d++)
    {
        if (d == pickup)
        {
            continue;
        }

        int carCount = 0;
        for (int i = 0; i < rideCount; i++)
        {
            if (rides[i].active == 1 &&
                rides[i].pickupArea == pickup &&
                rides[i].destinationArea == d &&
                rides[i].availableSeats > 0)
            {
                carCount++;
            }
        }

        if (carCount > 0)
        {
            printf("%d. %s to %s: %d %s\n",
                   d, areas[pickup - 1], areas[d - 1],
                   carCount, carCount == 1 ? "car" : "cars");
            anyFound = 1;
        }
    }

    if (!anyFound)
    {
        printf("\nNo active cars available from %s right now.\n", areas[pickup - 1]);
        return;
    }

    int destChoice = getValidatedInt("\nEnter Destination Area number to view rides (or 0 to go back): ", 0, 8);
    if (destChoice == 0)
    {
        return;
    }
    if (destChoice == pickup)
    {
        printf("\nInvalid destination area!\n");
        return;
    }

    printf("\n--- Rides from %s to %s ---\n", areas[pickup - 1], areas[destChoice - 1]);
    int rideFound = 0;

    for (int i = 0; i < rideCount; i++)
    {
        if (rides[i].active == 1 &&
            rides[i].pickupArea == pickup &&
            rides[i].destinationArea == destChoice &&
            rides[i].availableSeats > 0)
        {
            int dIdx = rides[i].driverID;
            rideFound = 1;

            printf("\n----------------------------\n");
            printf("Ride ID         : %d\n", rides[i].rideID);
            printf("Driver          : %s\n", users[dIdx].name);
            printf("Date & Time     : %s at %s\n", rides[i].date, rides[i].departureTime);
            printf("Available Seats : %d\n", rides[i].availableSeats);
            printf("Fare per Seat   : Rs. %.2f\n", rides[i].farePerSeat);
            printf("Women Only      : %s\n", rides[i].womenOnly == 1 ? "Yes" : "No");
        }
    }

    if (!rideFound)
    {
        printf("\nNo rides available on this route.\n");
    }
}

void searchRidesFiltered()
{
    char dateFilter[20];
    int found = 0;

    printf("\n========== SEARCH RIDES ==========\n");
    displayAreas();

    int pickup = getValidatedInt("\nEnter pickup area number (1-8, or 0 for any): ", 0, 8);
    int destination = getValidatedInt("Enter destination area number (1-8, or 0 for any): ", 0, 8);

    if (pickup != 0 && destination != 0 && pickup == destination)
    {
        printf("\nPickup and destination cannot be the same!\n");
        return;
    }

    getNonEmptyString("Enter date (DD/MM/YYYY) or '0' for any: ", dateFilter, 20);
    int womenFilter = getValidatedInt("Women-only rides only? (1 = Yes, 0 = All rides): ", 0, 1);

    printf("\n========== MATCHING RIDES ==========\n");

    for (int i = 0; i < rideCount; i++)
    {
        if (rides[i].active != 1 || rides[i].availableSeats <= 0)
        {
            continue;
        }
        if (pickup != 0 && rides[i].pickupArea != pickup)
        {
            continue;
        }
        if (destination != 0 && rides[i].destinationArea != destination)
        {
            continue;
        }
        if (strcmp(dateFilter, "0") != 0 && strcmp(rides[i].date, dateFilter) != 0)
        {
            continue;
        }
        if (womenFilter == 1 && rides[i].womenOnly != 1)
        {
            continue;
        }

        found = 1;
        int dIdx = rides[i].driverID;

        printf("\n----------------------------\n");
        printf("Ride ID         : %d\n", rides[i].rideID);
        printf("Driver          : %s\n", users[dIdx].name);
        printf("Route           : %s -> %s\n",
               areas[rides[i].pickupArea - 1],
               areas[rides[i].destinationArea - 1]);
        printf("Date            : %s\n", rides[i].date);
        printf("Departure Time  : %s\n", rides[i].departureTime);
        printf("Available Seats : %d\n", rides[i].availableSeats);
        printf("Fare per Seat   : Rs. %.2f\n", rides[i].farePerSeat);
        printf("Women Only      : %s\n", rides[i].womenOnly == 1 ? "Yes" : "No");
    }

    if (!found)
    {
        printf("\nSorry! No matching rides found.\n");
    }

    printf("\n====================================\n");
}

void showPreBookingInfo(int rideIndex)
{
    int dIdx = rides[rideIndex].driverID;
    int rideId = rides[rideIndex].rideID;
    int bookedPassengers = 0;
    int bookedSeatsTotal = 0;

    printf("\n========== PRE-BOOKING SAFETY INFO ==========\n");
    printf("Driver Name   : %s\n", users[dIdx].name);
    printf("Car Model     : %s\n", users[dIdx].carModel);
    printf("Car Plate     : %s\n", users[dIdx].carPlate);
    printf("Passengers Already Booked:\n");

    for (int i = 0; i < bookingCount; i++)
    {
        if (bookings[i].rideID == rideId && bookings[i].status == 1)
        {
            printf("  - %s (%d %s)\n",
                   users[bookings[i].passengerID].name,
                   bookings[i].seatsBooked,
                   bookings[i].seatsBooked == 1 ? "seat" : "seats");
            bookedPassengers++;
            bookedSeatsTotal += bookings[i].seatsBooked;
        }
    }

    if (bookedPassengers == 0)
    {
        printf("  None yet (0 passengers booked)\n");
    }
    else
    {
        printf("Total Already Booked: %d passenger(s) (%d seat(s))\n",
               bookedPassengers, bookedSeatsTotal);
    }

    printf("=============================================\n");
}

void bookSeat(int userIndex)
{
    if (bookingCount >= MAX_BOOKINGS)
    {
        printf("\nBooking limit reached!\n");
        return;
    }

    printf("\n========== BOOK A SEAT ==========\n");
    int targetRideID = getValidatedInt("Enter Ride ID to book: ", 1, MAX_RIDES);
    int rideIndex = -1;

    for (int i = 0; i < rideCount; i++)
    {
        if (rides[i].rideID == targetRideID && rides[i].active == 1)
        {
            rideIndex = i;
            break;
        }
    }

    if (rideIndex == -1)
    {
        printf("\nActive Ride ID not found!\n");
        return;
    }

    if (rides[rideIndex].availableSeats <= 0)
    {
        printf("\nSorry! This ride is already full (0 seats left).\n");
        return;
    }

    showPreBookingInfo(rideIndex);

    printf("Available Seats : %d\n", rides[rideIndex].availableSeats);
    printf("Fare per Seat   : Rs. %.2f\n", rides[rideIndex].farePerSeat);
    int seatsWanted = getValidatedInt("\nHow many seats do you want to book? ",
                                      1, rides[rideIndex].availableSeats);

    float totalFare = seatsWanted * rides[rideIndex].farePerSeat;

    printf("\n--- Booking Summary ---\n");
    printf("Route             : %s -> %s\n",
           areas[rides[rideIndex].pickupArea - 1],
           areas[rides[rideIndex].destinationArea - 1]);
    printf("Seats Requested   : %d\n", seatsWanted);
    printf("Total Fare        : Rs. %.2f\n", totalFare);
    printf("Emergency Contact : %s\n", users[userIndex].emergencyContact);

    int confirm = getValidatedInt("\nConfirm booking? (1 = Yes, 0 = No): ", 0, 1);

    if (confirm != 1)
    {
        printf("\nBooking cancelled.\n");
        return;
    }

    rides[rideIndex].availableSeats -= seatsWanted;

    bookings[bookingCount].bookingID = bookingCount + 1;
    bookings[bookingCount].rideID = targetRideID;
    bookings[bookingCount].passengerID = userIndex;
    bookings[bookingCount].seatsBooked = seatsWanted;
    bookings[bookingCount].totalFare = totalFare;
    bookings[bookingCount].status = 1;
    bookingCount++;

    saveRides();
    saveBookings();

    printf("\n====================================\n");
    printf("        BOOKING CONFIRMED!\n");
    printf("====================================\n");
    printf("Booking ID        : %d\n", bookings[bookingCount - 1].bookingID);
    printf("Passenger Name    : %s\n", users[userIndex].name);
    printf("Emergency Contact : %s\n", users[userIndex].emergencyContact);
    printf("Seats Booked      : %d\n", seatsWanted);
    printf("Total Fare        : Rs. %.2f\n", totalFare);
    printf("====================================\n");
}

void cancelBooking(int userIndex)
{
    printf("\n========== CANCEL BOOKING ==========\n");
    int targetBookingID = getValidatedInt("Enter your Booking ID to cancel: ", 1, MAX_BOOKINGS);
    int found = -1;

    for (int i = 0; i < bookingCount; i++)
    {
        if (bookings[i].bookingID == targetBookingID &&
            bookings[i].passengerID == userIndex &&
            bookings[i].status == 1)
        {
            found = i;
            break;
        }
    }

    if (found == -1)
    {
        printf("\nActive booking not found under your account!\n");
        return;
    }

    bookings[found].status = 0;

    for (int i = 0; i < rideCount; i++)
    {
        if (rides[i].rideID == bookings[found].rideID)
        {
            rides[i].availableSeats += bookings[found].seatsBooked;
            break;
        }
    }

    saveRides();
    saveBookings();

    printf("\nBooking #%d cancelled successfully! %d seat(s) returned to the ride.\n",
           targetBookingID, bookings[found].seatsBooked);
}

void viewRideHistory(int userIndex)
{
    int found = 0;
    printf("\n========== MY BOOKINGS & RIDE HISTORY ==========\n");

    for (int i = 0; i < bookingCount; i++)
    {
        if (bookings[i].passengerID == userIndex)
        {
            found = 1;
            printf("\n----------------------------\n");
            printf("Booking ID : %d\n", bookings[i].bookingID);
            printf("Ride ID    : %d\n", bookings[i].rideID);
            printf("Seats      : %d\n", bookings[i].seatsBooked);
            printf("Total Fare : Rs. %.2f\n", bookings[i].totalFare);
            printf("Status     : %s\n", bookings[i].status == 1 ? "Active" : "Cancelled");
        }
    }

    if (!found)
    {
        printf("\nYou have no bookings yet.\n");
    }

    printf("\n================================================\n");
}
