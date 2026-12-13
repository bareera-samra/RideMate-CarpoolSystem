#include <stdio.h>
#include <string.h>

#define MAX_RIDES 100

struct Ride
{
    int id;
    char driverName[50];
    char pickup[30];
    char destination[30];
    char date[15];
    char time[10];

    int carCapacity;
    int seatsOffered;
    int seatsAvailable;

    double farePerSeat;
    int womenOnly;
    int active;
};

struct Ride rides[MAX_RIDES];
int rideCount = 0;

char areas[3][4][20] =
{
    {"Gulshan", "Johar", "Saddar", "Clifton"},
    {"DHA", "Nazimabad", "North Karachi", "Malir"},
    {"Gulistan-e-Johar", "PECHS", "Korangi", "Gulberg"}
};

void loadRides();
void saveRides();
void showAreas();
void postRide();
void viewRides();
void editRide();
void cancelRide();
void viewPassengers();
void calculateFare();

void clearInputBuffer();
int isLeapYear(int year);
int isValidDate(const char date[]);
int isValidTime(const char time[]);
int getAreaChoice(char message[]);
int findRide(int id);
int getBookedSeats(int index);

void clearInputBuffer()
{
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF)
    {
    }
}

int isLeapYear(int year)
{
    if (year % 400 == 0)
    {
        return 1;
    }
    if (year % 100 == 0)
    {
        return 0;
    }
    return (year % 4 == 0) ? 1 : 0;
}

int isValidDate(const char date[])
{
    int day, month, year;
    int trailing;
    int daysInMonth[] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    if (strlen(date) != 10)
    {
        return 0;
    }

    if (date[2] != '-' || date[5] != '-')
    {
        return 0;
    }

    for (int i = 0; i < 10; i++)
    {
        if (i == 2 || i == 5)
        {
            continue;
        }
        if (date[i] < '0' || date[i] > '9')
        {
            return 0;
        }
    }

    if (sscanf(date, "%2d-%2d-%4d%n", &day, &month, &year, &trailing) != 3 ||
        trailing != 10)
    {
        return 0;
    }

    if (year < 2024 || year > 2100)
    {
        return 0;
    }

    if (month < 1 || month > 12)
    {
        return 0;
    }

    if (month == 2 && isLeapYear(year))
    {
        daysInMonth[2] = 29;
    }

    if (day < 1 || day > daysInMonth[month])
    {
        return 0;
    }

    return 1;
}

int isValidTime(const char time[])
{
    int hour, minute;
    int trailing;

    if (strlen(time) != 5 || time[2] != ':')
    {
        return 0;
    }

    for (int i = 0; i < 5; i++)
    {
        if (i == 2)
        {
            continue;
        }
        if (time[i] < '0' || time[i] > '9')
        {
            return 0;
        }
    }

    if (sscanf(time, "%2d:%2d%n", &hour, &minute, &trailing) != 2 ||
        trailing != 5)
    {
        return 0;
    }

    if (hour < 0 || hour > 23 || minute < 0 || minute > 59)
    {
        return 0;
    }

    return 1;
}

void loadRides()
{
    FILE *file;
    char line[300];

    file = fopen("rides.txt", "r");

    if (file == NULL)
    {
        return;
    }

    rideCount = 0;

    while (fgets(line, sizeof(line), file) != NULL)
    {
        if (rideCount < MAX_RIDES)
        {
            sscanf(line,
                "%d|%49[^|]|%29[^|]|%29[^|]|%14[^|]|%9[^|]|%d|%d|%d|%lf|%d|%d",
                &rides[rideCount].id,
                rides[rideCount].driverName,
                rides[rideCount].pickup,
                rides[rideCount].destination,
                rides[rideCount].date,
                rides[rideCount].time,
                &rides[rideCount].carCapacity,
                &rides[rideCount].seatsOffered,
                &rides[rideCount].seatsAvailable,
                &rides[rideCount].farePerSeat,
                &rides[rideCount].womenOnly,
                &rides[rideCount].active
            );

            rideCount++;
        }
    }

    fclose(file);
}

void saveRides()
{
    FILE *file;

    file = fopen("rides.txt", "w");

    if (file == NULL)
    {
        printf("Error saving rides!\n");
        return;
    }

    for (int i = 0; i < rideCount; i++)
    {
        fprintf(file,
            "%d|%s|%s|%s|%s|%s|%d|%d|%d|%.2lf|%d|%d\n",
            rides[i].id,
            rides[i].driverName,
            rides[i].pickup,
            rides[i].destination,
            rides[i].date,
            rides[i].time,
            rides[i].carCapacity,
            rides[i].seatsOffered,
            rides[i].seatsAvailable,
            rides[i].farePerSeat,
            rides[i].womenOnly,
            rides[i].active
        );
    }

    fclose(file);
}

void showAreas()
{
    int number = 1;

    printf("\n========== AVAILABLE AREAS ==========\n");

    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 4; j++)
        {
            printf("%2d. %-20s", number, areas[i][j]);
            number++;

            if ((j + 1) % 2 == 0)
            {
                printf("\n");
            }
        }
    }
}

int getAreaChoice(char message[])
{
    int choice;

    printf("\nSelect your %s area:\n", message);

    showAreas();

    printf("\nEnter %s area number: ", message);
    if (scanf("%d", &choice) != 1)
    {
        clearInputBuffer();
        printf("Invalid area number!\n");
        return -1;
    }

    if (choice < 1 || choice > 12)
    {
        printf("Invalid area number!\n");
        return -1;
    }

    return choice;
}

int findRide(int id)
{
    for (int i = 0; i < rideCount; i++)
    {
        if (rides[i].id == id && rides[i].active == 1)
        {
            return i;
        }
    }

    return -1;
}

int getBookedSeats(int index)
{
    return rides[index].seatsOffered -
           rides[index].seatsAvailable;
}

void postRide()
{
    int pickupChoice, destinationChoice;
    int capacity, seats;
    int nextID = 1;
    int newIndex;
    double totalFare;
    char dateInput[15];
    char timeInput[10];

    if (rideCount >= MAX_RIDES)
    {
        printf("Ride limit reached!\n");
        return;
    }

    printf("\n========== POST A RIDE ==========\n");

    for (int i = 0; i < rideCount; i++)
    {
        if (rides[i].id >= nextID)
        {
            nextID = rides[i].id + 1;
        }
    }

    rides[rideCount].id = nextID;

    printf("Enter your name: ");
    scanf(" %49[^\n]", rides[rideCount].driverName);

    pickupChoice = getAreaChoice("pickup");

    if (pickupChoice == -1)
    {
        return;
    }

    destinationChoice = getAreaChoice("destination");

    if (destinationChoice == -1)
    {
        return;
    }

    if (pickupChoice == destinationChoice)
    {
        printf("Pickup and destination cannot be the same!\n");
        return;
    }

    int pRow = (pickupChoice - 1) / 4;
    int pCol = (pickupChoice - 1) % 4;

    int dRow = (destinationChoice - 1) / 4;
    int dCol = (destinationChoice - 1) % 4;

    strcpy(rides[rideCount].pickup,
           areas[pRow][pCol]);

    strcpy(rides[rideCount].destination,
           areas[dRow][dCol]);

    printf("Enter date (DD-MM-YYYY): ");
    if (scanf("%14s", dateInput) != 1 || !isValidDate(dateInput))
    {
        clearInputBuffer();
        printf("Invalid date! Use DD-MM-YYYY with a valid calendar date.\n");
        return;
    }
    strcpy(rides[rideCount].date, dateInput);

    printf("Enter time (HH:MM, 24-hour): ");
    if (scanf("%9s", timeInput) != 1 || !isValidTime(timeInput))
    {
        clearInputBuffer();
        printf("Invalid time! Use HH:MM between 00:00 and 23:59.\n");
        return;
    }
    strcpy(rides[rideCount].time, timeInput);

    printf("Enter your car's total seat capacity: ");
    if (scanf("%d", &capacity) != 1)
    {
        clearInputBuffer();
        printf("Invalid car capacity! Enter a number.\n");
        return;
    }

    if (capacity < 1 || capacity > 20)
    {
        printf("Invalid car capacity! Must be between 1 and 20.\n");
        return;
    }

    printf("How many seats do you want to offer? ");
    if (scanf("%d", &seats) != 1)
    {
        clearInputBuffer();
        printf("Invalid seat count! Enter a number.\n");
        return;
    }

    if (seats < 1 || seats > capacity)
    {
        printf("Seats cannot exceed car capacity!\n");
        return;
    }

    rides[rideCount].carCapacity = capacity;
    rides[rideCount].seatsOffered = seats;
    rides[rideCount].seatsAvailable = seats;

    printf("Enter fare per seat (Rs.): ");
    if (scanf("%lf", &rides[rideCount].farePerSeat) != 1)
    {
        clearInputBuffer();
        printf("Invalid fare! Enter a valid number.\n");
        return;
    }

    if (rides[rideCount].farePerSeat <= 0)
    {
        printf("Fare must be greater than zero!\n");
        return;
    }

    printf("\nIs this a women-only ride?\n");
    printf("1. Yes\n");
    printf("2. No\n");
    printf("Enter choice: ");
    if (scanf("%d", &rides[rideCount].womenOnly) != 1)
    {
        clearInputBuffer();
        printf("Invalid choice!\n");
        return;
    }

    if (rides[rideCount].womenOnly != 1 &&
        rides[rideCount].womenOnly != 2)
    {
        printf("Invalid choice!\n");
        return;
    }

    rides[rideCount].active = 1;

    printf("\nRide posted successfully!\n");
    printf("Your Ride ID is: %d\n", rides[rideCount].id);

    newIndex = rideCount;
    rideCount++;
    saveRides();

    totalFare = rides[newIndex].farePerSeat *
                rides[newIndex].seatsOffered;

    printf("\n========== FARE DETAILS ==========\n");
    printf("Fare per passenger: Rs. %.2lf\n",
           rides[newIndex].farePerSeat);
    printf("Total seats offered: %d\n",
           rides[newIndex].seatsOffered);
    printf("Total ride fare: Rs. %.2lf\n",
           totalFare);
    printf("Available seats: %d\n",
           rides[newIndex].seatsAvailable);
    printf("==================================\n");
}

void viewRides()
{
    int found = 0;

    printf("\n========== YOUR RIDES ==========\n");

    for (int i = 0; i < rideCount; i++)
    {
        if (rides[i].active == 1)
        {
            found = 1;

            printf("\nRide ID: %d\n", rides[i].id);
            printf("Driver: %s\n", rides[i].driverName);
            printf("Pickup: %s\n", rides[i].pickup);
            printf("Destination: %s\n", rides[i].destination);
            printf("Date: %s\n", rides[i].date);
            printf("Time: %s\n", rides[i].time);

            printf("Car capacity: %d\n",
                   rides[i].carCapacity);

            printf("Seats offered: %d\n",
                   rides[i].seatsOffered);

            printf("Available seats: %d\n",
                   rides[i].seatsAvailable);

            printf("Fare per passenger: Rs. %.2lf\n",
                   rides[i].farePerSeat);

            if (rides[i].womenOnly == 1)
            {
                printf("Women-only ride: Yes\n");
            }
            else
            {
                printf("Women-only ride: No\n");
            }

            printf("--------------------------------\n");
        }
    }

    if (found == 0)
    {
        printf("You have not posted any rides yet.\n");
    }
}

void editRide()
{
    int id, index;
    int newCapacity, newSeats;
    int bookedSeats;
    char timeInput[10];

    printf("\nEnter Ride ID to edit: ");
    if (scanf("%d", &id) != 1)
    {
        clearInputBuffer();
        printf("Invalid Ride ID!\n");
        return;
    }

    index = findRide(id);

    if (index == -1)
    {
        printf("Ride not found!\n");
        return;
    }

    bookedSeats = getBookedSeats(index);

    printf("\nEnter new time (HH:MM, 24-hour): ");
    if (scanf("%9s", timeInput) != 1 || !isValidTime(timeInput))
    {
        clearInputBuffer();
        printf("Invalid time! Use HH:MM between 00:00 and 23:59.\n");
        return;
    }

    printf("Enter new car capacity: ");
    if (scanf("%d", &newCapacity) != 1)
    {
        clearInputBuffer();
        printf("Invalid capacity! Enter a number.\n");
        return;
    }

    if (newCapacity < 1 || newCapacity > 20 ||
        newCapacity < bookedSeats)
    {
        printf("Invalid capacity! Must be 1-20 and not less than booked seats.\n");
        return;
    }

    printf("Enter new number of seats to offer: ");
    if (scanf("%d", &newSeats) != 1)
    {
        clearInputBuffer();
        printf("Invalid number of seats! Enter a number.\n");
        return;
    }

    if (newSeats < bookedSeats || newSeats > newCapacity)
    {
        printf("Invalid number of seats!\n");
        return;
    }

    strcpy(rides[index].time, timeInput);
    rides[index].carCapacity = newCapacity;
    rides[index].seatsOffered = newSeats;

    rides[index].seatsAvailable = newSeats - bookedSeats;

    printf("Enter new fare per seat: ");
    if (scanf("%lf", &rides[index].farePerSeat) != 1)
    {
        clearInputBuffer();
        printf("Invalid fare!\n");
        return;
    }

    if (rides[index].farePerSeat <= 0)
    {
        printf("Invalid fare!\n");
        return;
    }

    printf("Women-only ride? (1 = Yes, 2 = No): ");
    if (scanf("%d", &rides[index].womenOnly) != 1)
    {
        clearInputBuffer();
        printf("Invalid choice!\n");
        return;
    }

    if (rides[index].womenOnly != 1 &&
        rides[index].womenOnly != 2)
    {
        printf("Invalid choice!\n");
        return;
    }

    saveRides();

    printf("Ride updated successfully!\n");
}

void cancelRide()
{
    int id, index;

    printf("\nEnter Ride ID to cancel: ");
    if (scanf("%d", &id) != 1)
    {
        clearInputBuffer();
        printf("Invalid Ride ID!\n");
        return;
    }

    index = findRide(id);

    if (index == -1)
    {
        printf("Ride not found!\n");
        return;
    }

    rides[index].active = 0;

    saveRides();

    printf("Ride cancelled successfully!\n");
}

void viewPassengers()
{
    FILE *file;
    char line[200];
    char passengerName[50];

    int id, index;
    int bookingRideID;
    int bookedSeats;
    int found = 0;

    printf("\nEnter Ride ID: ");
    if (scanf("%d", &id) != 1)
    {
        clearInputBuffer();
        printf("Invalid Ride ID!\n");
        return;
    }

    index = findRide(id);

    if (index == -1)
    {
        printf("Ride not found!\n");
        return;
    }

    file = fopen("bookings.txt", "r");

    if (file == NULL)
    {
        printf("No booking file found yet.\n");
        return;
    }

    printf("\nPassengers for Ride ID %d\n", id);

    while (fgets(line, sizeof(line), file) != NULL)
    {
        if (sscanf(line, "%d|%49[^|]|%d",
                   &bookingRideID,
                   passengerName,
                   &bookedSeats) == 3)
        {
            if (bookingRideID == id)
            {
                printf("Passenger: %s\n", passengerName);
                printf("Seats booked: %d\n", bookedSeats);
                printf("-------------------------\n");

                found = 1;
            }
        }
    }

    if (found == 0)
    {
        printf("No passengers have booked this ride yet.\n");
    }

    fclose(file);
}

void calculateFare()
{
    int id, index;
    double totalFare;

    printf("\nEnter Ride ID for fare calculation: ");
    if (scanf("%d", &id) != 1)
    {
        clearInputBuffer();
        printf("Invalid Ride ID!\n");
        return;
    }

    index = findRide(id);

    if (index == -1)
    {
        printf("Ride not found!\n");
        return;
    }

    totalFare = rides[index].farePerSeat *
                rides[index].seatsOffered;

    printf("\n========== FARE DETAILS ==========\n");

    printf("Fare per passenger: Rs. %.2lf\n",
           rides[index].farePerSeat);

    printf("Total seats offered: %d\n",
           rides[index].seatsOffered);

    printf("Total ride fare: Rs. %.2lf\n",
           totalFare);

    printf("Available seats: %d\n",
           rides[index].seatsAvailable);

    printf("==================================\n");
}

void driverMenu()
{
    int choice;

    loadRides();

    do
    {
        printf("\n========== DRIVER MENU ==========\n");

        printf("1. Post a Ride\n");
        printf("2. View My Rides\n");
        printf("3. Edit a Ride\n");
        printf("4. Cancel a Ride\n");
        printf("5. View Passengers\n");
        printf("6. Calculate Fare\n");
        printf("7. Exit Driver Menu\n");

        printf("\nEnter your choice: ");
        if (scanf("%d", &choice) != 1)
        {
            clearInputBuffer();
            printf("Invalid choice! Try again.\n");
            choice = 0;
            continue;
        }

        switch (choice)
        {
            case 1:
                postRide();
                break;

            case 2:
                viewRides();
                break;

            case 3:
                editRide();
                break;

            case 4:
                cancelRide();
                break;

            case 5:
                viewPassengers();
                break;

            case 6:
                calculateFare();
                break;

            case 7:
                printf("Returning to main menu...\n");
                break;

            default:
                printf("Invalid choice! Try again.\n");
        }

    } while (choice != 7);
}

int main()
{
    driverMenu();

    return 0;
}