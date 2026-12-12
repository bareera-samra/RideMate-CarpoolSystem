
#include <stdio.h>
#include <string.h>

// Maximum number of users and rides
#define MAX_USERS 100
#define MAX_RIDES 100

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

int main()
{
    printf("\n====================================\n");
    printf("       WELCOME TO RIDEMATE!\n");
    printf("     CARPOOL MANAGEMENT SYSTEM\n");
    printf("====================================\n");

    mainMenu();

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
            ;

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

        printf("\n1. Search for Rides\n");
        printf("2. Book a Seat\n");
        printf("3. Cancel Booking\n");
        printf("4. View Ride History\n");
        printf("5. Logout\n");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            searchRides();
            break;

        case 2:
            printf("\nBooking feature will be added next.\n");
            break;

        case 3:
            printf("\nBooking cancellation will be added next.\n");
            break;

        case 4:
            printf("\nYour ride history will appear here.\n");
            break;

        case 5:
            printf("\nLogging out...\n");
            break;

        default:
            printf("\nInvalid choice! Try again.\n");
        }

    } while (choice != 5);
}

void postRide(int userIndex)
{
    int i;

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

            printf("Available Seats: %d\n",rides[i].availableSeats);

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
