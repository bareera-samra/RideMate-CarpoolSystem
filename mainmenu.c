#include <stdio.h>
#include <string.h>

// Maximum number of users, rides, and bookings
#define MAX_USERS 100
#define MAX_RIDES 100
#define MAX_BOOKINGS 200

// Area names used in RideMate
char areas[8][20] = {
    "Gulshan",
    "Saddar",
    "Clifton",
    "DHA",
    "North Nazimabad",
    "Johar",
    "Malir",
    "Korangi"};

// Structure to store user information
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
struct User users[MAX_USERS];
int userCount = 0;

struct Ride
{
    int rideID;

    int driverID;

    int pickupArea;
    int destinationArea;

    char date[20];
    char departureTime[20];

    int totalSeats;
    int availableSeats;

    float farePerSeat;

    int womenOnly;
};

struct Ride rides[MAX_RIDES];
int rideCount = 0;

// Structure to store passenger bookings (Misbah's module)
struct Booking
{
    int bookingID;
    int rideID;
    int passengerID; // Index in users[]
    int seatsBooked;
    float totalFare;
    int status; // 1 = Active, 0 = Cancelled
};

struct Booking bookings[MAX_BOOKINGS];
int bookingCount = 0;

// Function declarations
void mainMenu();
void displayAreas();
void registerUser();
void loginUser();
void driverMenu(int userIndex);
void passengerMenu(int userIndex);
void postRide(int userIndex);
void viewMyRides(int userIndex);
void searchRides();

// Misbah's Passengers & Bookings declarations
void loadBookings();
void saveBookings();
void areaOverview();
void searchRidesFiltered();
void showPreBookingInfo(int rideIndex);
void bookSeat(int userIndex);
void cancelBooking(int userIndex);
void viewRideHistory(int userIndex);

int main()
{
    printf("\n====================================\n");
    printf("       WELCOME TO RIDEMATE!\n");
    printf("     CARPOOL MANAGEMENT SYSTEM\n");
    printf("====================================\n");

    loadBookings();
    mainMenu();
    saveBookings();

    return 0;
}

// Main menu function
void mainMenu()
{
    int choice;

    do
    {
        printf("\n========== MAIN MENU ==========\n");
        printf("1. View Available Areas\n");
        printf("2. Register\n");
        printf("3. Login\n");
        printf("4. Exit\n");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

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
            printf("\nThank you for using RideMate!\n");
            break;

        default:
            printf("\nInvalid choice! Please try again.\n");
        }

    } while (choice != 4);
}

// Display available areas
void displayAreas()
{
    int i;

    printf("\n========== AVAILABLE AREAS ==========\n");

    for (i = 0; i < 8; i++)
    {
        printf("%d. %s\n", i + 1, areas[i]);
    }
}

// User Registration Function
void registerUser()
{
    int i;
    int duplicate = 0;

    if (userCount >= MAX_USERS)
    {
        printf("\nRegistration limit reached!\n");
        return;
    }

    printf("\n========== USER REGISTRATION ==========\n");

    // Enter name
    printf("Enter your full name: ");
    scanf(" %49[^\n]", users[userCount].name);

    // Enter contact number
    printf("Enter your contact number: ");
    scanf(" %19s", users[userCount].contact);

    // Enter emergency contact
    printf("Enter emergency contact number: ");
    scanf(" %19s", users[userCount].emergencyContact);

    // Enter username
    printf("Choose a username: ");
    scanf(" %29s", users[userCount].username);

    // Check for duplicate username
    for (i = 0; i < userCount; i++)
    {
        if (strcmp(users[i].username,
                   users[userCount].username) == 0)
        {
            duplicate = 1;
            break;
        }
    }

    if (duplicate == 1)
    {
        printf("\nUsername already exists! Try again.\n");
        return;
    }

    // Enter password
    printf("Create a password: ");
    scanf(" %29s", users[userCount].password);

    // Choose role
    printf("\nSelect your role:\n");
    printf("1. Driver\n");
    printf("2. Passenger\n");

    printf("Enter your choice: ");
    scanf("%d", &users[userCount].role);

    if (users[userCount].role != 1 &&
        users[userCount].role != 2)
    {
        printf("\nInvalid role selected!\n");
        return;
    }

    // If user is a driver, collect car details
    if (users[userCount].role == 1)
    {
        printf("\n========== DRIVER DETAILS ==========\n");

        printf("Enter driving license number: ");
        scanf(" %29s", users[userCount].license);

        printf("Enter car plate number: ");
        scanf(" %19s", users[userCount].carPlate);

        printf("Enter car model: ");
        scanf(" %29[^\n]", users[userCount].carModel);

        printf("Enter car seating capacity: ");
        scanf("%d", &users[userCount].carCapacity);

        if (users[userCount].carCapacity <= 0)
        {
            printf("\nInvalid car capacity!\n");
            return;
        }
    }

    // Registration successful
    userCount++;

    printf("\n====================================\n");
    printf("     REGISTRATION SUCCESSFUL!\n");
    printf("====================================\n");

    printf("Welcome to RideMate!\n");
}

void loginUser()
{
    char enteredUsername[30];
    char enteredPassword[30];

    int i;
    int found = 0;

    printf("\n========== USER LOGIN ==========\n");

    printf("Enter username: ");
    scanf(" %29s", enteredUsername);

    printf("Enter password: ");
    scanf(" %29s", enteredPassword);

    // Search for the username
    for (i = 0; i < userCount; i++)
    {
        if (strcmp(users[i].username, enteredUsername) == 0)
        {
            found = 1;

            // Check password
            if (strcmp(users[i].password, enteredPassword) == 0)
            {
                printf("\nLogin Successful!\n");
                printf("Welcome, %s!\n", users[i].name);

                // Check user role
                if (users[i].role == 1)
                {
                    printf("\nYou are logged in as a DRIVER.\n");

                    driverMenu(i);
                }
                else
                {
                    printf("\nYou are logged in as a PASSENGER.\n");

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
        printf("3. Edit or Cancel a Ride\n");
        printf("4. View Passengers\n");
        printf("5. Logout\n");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            postRide(userIndex);
            break;

        case 2:
            viewMyRides(userIndex);
            break;

        case 3:
            printf("\nRide management will be added next.\n");
            break;

        case 4:
            printf("\nPassenger details will appear here.\n");
            break;

        case 5:
            printf("\nLogging out...\n");
            break;

        default:
            printf("\nInvalid choice! Try again.\n");
        }

    } while (choice != 5);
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

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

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

        default:
            printf("\nInvalid choice! Try again.\n");
        }

    } while (choice != 6);
}

void postRide(int userIndex)
{
    // Check if ride limit is reached
    if (rideCount >= MAX_RIDES)
    {
        printf("\nRide limit reached!\n");
        return;
    }

    printf("\n========== POST A RIDE ==========\n");

    // Display available areas
    displayAreas();

    // Enter pickup area
    printf("\nEnter pickup area number: ");
    scanf("%d", &rides[rideCount].pickupArea);

    // Enter destination area
    printf("Enter destination area number: ");
    scanf("%d", &rides[rideCount].destinationArea);

    // Validate areas
    if (rides[rideCount].pickupArea < 1 ||
        rides[rideCount].pickupArea > 8 ||
        rides[rideCount].destinationArea < 1 ||
        rides[rideCount].destinationArea > 8)
    {
        printf("\nInvalid area selected!\n");
        return;
    }

    // Pickup and destination cannot be the same
    if (rides[rideCount].pickupArea ==
        rides[rideCount].destinationArea)
    {
        printf("\nPickup and destination cannot be the same!\n");
        return;
    }

    // Enter date and time
    printf("Enter ride date (DD/MM/YYYY): ");
    scanf(" %19s", rides[rideCount].date);

    printf("Enter departure time: ");
    scanf(" %19[^\n]", rides[rideCount].departureTime);

    // Enter number of seats
    printf("Enter number of seats offered: ");
    scanf("%d", &rides[rideCount].totalSeats);

    // Check car capacity
    if (rides[rideCount].totalSeats <= 0 ||
        rides[rideCount].totalSeats >
            users[userIndex].carCapacity)
    {
        printf("\nInvalid seats! Check your car capacity.\n");
        return;
    }

    // Initially all offered seats are available
    rides[rideCount].availableSeats =
        rides[rideCount].totalSeats;

    // Enter fare
    printf("Enter fare per seat (Rs.): ");
    scanf("%f", &rides[rideCount].farePerSeat);

    if (rides[rideCount].farePerSeat <= 0)
    {
        printf("\nInvalid fare!\n");
        return;
    }

    // Women-only option
    printf("\nIs this a women-only ride?\n");
    printf("1. Yes\n");
    printf("0. No\n");

    printf("Enter choice: ");
    scanf("%d", &rides[rideCount].womenOnly);

    if (rides[rideCount].womenOnly != 0 &&
        rides[rideCount].womenOnly != 1)
    {
        printf("\nInvalid choice!\n");
        return;
    }

    // Assign ride ID and driver
    rides[rideCount].rideID = rideCount + 1;

    rides[rideCount].driverID = userIndex;

    // Increase ride count
    rideCount++;

    printf("\n================================\n");
    printf("       RIDE POSTED SUCCESSFULLY!\n");
    printf("================================\n");

    printf("Pickup: %s\n",
           areas[rides[rideCount - 1].pickupArea - 1]);

    printf("Destination: %s\n",
           areas[rides[rideCount - 1].destinationArea - 1]);

    printf("Available Seats: %d\n",
           rides[rideCount - 1].availableSeats);

    printf("Fare per Seat: Rs. %.2f\n",
           rides[rideCount - 1].farePerSeat);
}

void viewMyRides(int userIndex)
{
    int i;
    int found = 0;

    printf("\n========== MY RIDES ==========\n");

    // Search through all posted rides
    for (i = 0; i < rideCount; i++)
    {
        // Check whether this ride belongs to the logged-in driver
        if (rides[i].driverID == userIndex)
        {
            found = 1;

            printf("\n----------------------------\n");

            printf("Ride ID: %d\n", rides[i].rideID);

            printf("Pickup: %s\n",
                   areas[rides[i].pickupArea - 1]);

            printf("Destination: %s\n",
                   areas[rides[i].destinationArea - 1]);

            printf("Date: %s\n", rides[i].date);

            printf("Departure Time: %s\n",
                   rides[i].departureTime);

            printf("Total Seats: %d\n",
                   rides[i].totalSeats);

            printf("Available Seats: %d\n",
                   rides[i].availableSeats);

            printf("Fare per Seat: Rs. %.2f\n",
                   rides[i].farePerSeat);

            if (rides[i].womenOnly == 1)
            {
                printf("Women Only: Yes\n");
            }
            else
            {
                printf("Women Only: No\n");
            }
        }
    }

    if (found == 0)
    {
        printf("\nYou have not posted any rides yet.\n");
    }

    printf("\n============================\n");
}

void searchRides()
{
    int pickup, destination;
    int i;
    int found = 0;

    printf("\n========== SEARCH RIDES ==========\n");

    // Display available areas
    displayAreas();

    // Ask passenger for pickup and destination
    printf("\nEnter pickup area number: ");
    scanf("%d", &pickup);

    printf("Enter destination area number: ");
    scanf("%d", &destination);

    // Validate area numbers
    if (pickup < 1 || pickup > 8 ||
        destination < 1 || destination > 8)
    {
        printf("\nInvalid area selection!\n");
        return;
    }

    // Check if pickup and destination are same
    if (pickup == destination)
    {
        printf("\nPickup and destination cannot be the same!\n");
        return;
    }

    printf("\n========== AVAILABLE RIDES ==========\n");

    // Search through all posted rides
    for (i = 0; i < rideCount; i++)
    {
        if (rides[i].pickupArea == pickup &&
            rides[i].destinationArea == destination &&
            rides[i].availableSeats > 0)
        {
            found = 1;

            printf("\n----------------------------\n");

            printf("Ride ID: %d\n", rides[i].rideID);

            printf("Driver: %s\n",
                   users[rides[i].driverID].name);

            printf("Pickup: %s\n",
                   areas[rides[i].pickupArea - 1]);

            printf("Destination: %s\n",
                   areas[rides[i].destinationArea - 1]);

            printf("Date: %s\n", rides[i].date);

            printf("Departure Time: %s\n",
                   rides[i].departureTime);

            printf("Available Seats: %d\n", rides[i].availableSeats);

            printf("Fare per Seat: Rs. %.2f\n",
                   rides[i].farePerSeat);

            if (rides[i].womenOnly == 1)
            {
                printf("Women Only: Yes\n");
            }
            else
            {
                printf("Women Only: No\n");
            }
        }
    }

    if (found == 0)
    {
        printf("\nSorry! No Matching Rides Available.\n");
    }

    printf("\n====================================\n");
}

// ============================================================
//        MISBAH IRFAN - PASSENGERS AND BOOKINGS MODULE
// ============================================================

// 1. Load bookings from bookings.txt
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

// 2. Save bookings to bookings.txt
void saveBookings()
{
    FILE *fp = fopen("bookings.txt", "w");
    int i;

    if (fp == NULL)
    {
        printf("\nError: Could not save bookings.txt.\n");
        return;
    }

    for (i = 0; i < bookingCount; i++)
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

// 3. Area-based ride overview (Pickup -> Destination counts -> View rides)
void areaOverview()
{
    int pickup, destChoice;
    int i, d;
    int anyFound = 0;

    printf("\n========== AREA-BASED RIDE OVERVIEW ==========\n");
    displayAreas();

    printf("\nSelect your Pickup Area number (1-8): ");
    scanf("%d", &pickup);

    if (pickup < 1 || pickup > 8)
    {
        printf("\nInvalid area selected!\n");
        return;
    }

    printf("\n--- Available Cars From %s ---\n", areas[pickup - 1]);

    for (d = 1; d <= 8; d++)
    {
        if (d == pickup)
        {
            continue;
        }

        int carCount = 0;
        for (i = 0; i < rideCount; i++)
        {
            if (rides[i].pickupArea == pickup &&
                rides[i].destinationArea == d &&
                rides[i].availableSeats > 0)
            {
                carCount++;
            }
        }

        if (carCount > 0)
        {
            printf("%d. %s to %s: %d %s\n",
                   d,
                   areas[pickup - 1],
                   areas[d - 1],
                   carCount,
                   carCount == 1 ? "car" : "cars");
            anyFound = 1;
        }
    }

    if (anyFound == 0)
    {
        printf("\nNo active cars available from %s right now.\n", areas[pickup - 1]);
        return;
    }

    printf("\nEnter Destination Area number to view rides (or 0 to go back): ");
    scanf("%d", &destChoice);

    if (destChoice == 0)
    {
        return;
    }

    if (destChoice < 1 || destChoice > 8 || destChoice == pickup)
    {
        printf("\nInvalid destination area!\n");
        return;
    }

    printf("\n--- Rides from %s to %s ---\n", areas[pickup - 1], areas[destChoice - 1]);
    int rideFound = 0;

    for (i = 0; i < rideCount; i++)
    {
        if (rides[i].pickupArea == pickup &&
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

    if (rideFound == 0)
    {
        printf("\nNo rides available on this route.\n");
    }
}

// 4. Search rides by pickup, destination, date, and women-only filter
void searchRidesFiltered()
{
    int pickup, destination, womenFilter;
    char dateFilter[20];
    int i;
    int found = 0;

    printf("\n========== SEARCH RIDES ==========\n");
    displayAreas();

    printf("\nEnter pickup area number (1-8, or 0 for any): ");
    scanf("%d", &pickup);

    printf("Enter destination area number (1-8, or 0 for any): ");
    scanf("%d", &destination);

    printf("Enter date (DD/MM/YYYY) or '0' for any: ");
    scanf(" %19s", dateFilter);

    printf("Women-only rides only? (1 = Yes, 0 = All rides): ");
    scanf("%d", &womenFilter);

    if ((pickup != 0 && (pickup < 1 || pickup > 8)) ||
        (destination != 0 && (destination < 1 || destination > 8)))
    {
        printf("\nInvalid area number selected!\n");
        return;
    }

    if (pickup != 0 && destination != 0 && pickup == destination)
    {
        printf("\nPickup and destination cannot be the same!\n");
        return;
    }

    if (womenFilter != 0 && womenFilter != 1)
    {
        printf("\nInvalid women-only filter choice!\n");
        return;
    }

    printf("\n========== MATCHING RIDES ==========\n");

    for (i = 0; i < rideCount; i++)
    {
        if (rides[i].availableSeats <= 0)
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

    if (found == 0)
    {
        printf("\nSorry! No matching rides found.\n");
    }

    printf("\n====================================\n");
}

// 5. Pre-booking safety info (driver name, car model, plate, booked passengers)
void showPreBookingInfo(int rideIndex)
{
    int dIdx = rides[rideIndex].driverID;
    int rideId = rides[rideIndex].rideID;
    int i;
    int bookedPassengers = 0;
    int bookedSeatsTotal = 0;

    printf("\n========== PRE-BOOKING SAFETY INFO ==========\n");
    printf("Driver Name   : %s\n", users[dIdx].name);
    printf("Car Model     : %s\n", users[dIdx].carModel);
    printf("Car Plate     : %s\n", users[dIdx].carPlate);
    printf("Passengers Already Booked:\n");

    for (i = 0; i < bookingCount; i++)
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

// 6. Book seats (prevents overbooking, confirms with emergency contact)
void bookSeat(int userIndex)
{
    int targetRideID, seatsWanted, confirm;
    int i;
    int rideIndex = -1;

    if (bookingCount >= MAX_BOOKINGS)
    {
        printf("\nBooking limit reached!\n");
        return;
    }

    printf("\n========== BOOK A SEAT ==========\n");
    printf("Enter Ride ID to book: ");
    scanf("%d", &targetRideID);

    for (i = 0; i < rideCount; i++)
    {
        if (rides[i].rideID == targetRideID)
        {
            rideIndex = i;
            break;
        }
    }

    if (rideIndex == -1)
    {
        printf("\nRide ID not found!\n");
        return;
    }

    if (rides[rideIndex].availableSeats <= 0)
    {
        printf("\nSorry! This ride is already full (0 seats left).\n");
        return;
    }

    // Show safety details before booking
    showPreBookingInfo(rideIndex);

    printf("Available Seats : %d\n", rides[rideIndex].availableSeats);
    printf("Fare per Seat   : Rs. %.2f\n", rides[rideIndex].farePerSeat);
    printf("\nHow many seats do you want to book? ");
    scanf("%d", &seatsWanted);

    if (seatsWanted <= 0 || seatsWanted > rides[rideIndex].availableSeats)
    {
        printf("\nInvalid seat count! You can book between 1 and %d seat(s).\n",
               rides[rideIndex].availableSeats);
        return;
    }

    float totalFare = seatsWanted * rides[rideIndex].farePerSeat;

    printf("\n--- Booking Summary ---\n");
    printf("Route             : %s -> %s\n",
           areas[rides[rideIndex].pickupArea - 1],
           areas[rides[rideIndex].destinationArea - 1]);
    printf("Seats Requested   : %d\n", seatsWanted);
    printf("Total Fare        : Rs. %.2f\n", totalFare);
    printf("Emergency Contact : %s\n", users[userIndex].emergencyContact);

    printf("\nConfirm booking? (1 = Yes, 0 = No): ");
    scanf("%d", &confirm);

    if (confirm != 1)
    {
        printf("\nBooking cancelled.\n");
        return;
    }

    // Deduct seats and save booking
    rides[rideIndex].availableSeats -= seatsWanted;

    bookings[bookingCount].bookingID = bookingCount + 1;
    bookings[bookingCount].rideID = targetRideID;
    bookings[bookingCount].passengerID = userIndex;
    bookings[bookingCount].seatsBooked = seatsWanted;
    bookings[bookingCount].totalFare = totalFare;
    bookings[bookingCount].status = 1;
    bookingCount++;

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

// 7. Cancel booking and restore seats to the ride
void cancelBooking(int userIndex)
{
    int targetBookingID;
    int i;
    int found = -1;

    printf("\n========== CANCEL BOOKING ==========\n");
    printf("Enter your Booking ID to cancel: ");
    scanf("%d", &targetBookingID);

    for (i = 0; i < bookingCount; i++)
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

    // Return booked seats back to the ride
    for (i = 0; i < rideCount; i++)
    {
        if (rides[i].rideID == bookings[found].rideID)
        {
            rides[i].availableSeats += bookings[found].seatsBooked;
            break;
        }
    }

    saveBookings();

    printf("\nBooking #%d cancelled successfully! %d seat(s) returned to the ride.\n",
           targetBookingID, bookings[found].seatsBooked);
}

// 8. View passenger's booking history
void viewRideHistory(int userIndex)
{
    int i;
    int found = 0;

    printf("\n========== MY BOOKINGS & RIDE HISTORY ==========\n");

    for (i = 0; i < bookingCount; i++)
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

    if (found == 0)
    {
        printf("\nYou have no bookings yet.\n");
    }

    printf("\n================================================\n");
}