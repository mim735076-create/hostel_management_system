#include <stdio.h>
#include <string.h>
#include <time.h>

#define SIZE 100
#define DESC 200
#define ADMIN_SETUP_CODE "DIU_HOSTEL_SETUP_2026"

/* Structures */
typedef struct {
    char username[SIZE];
    char password[SIZE];
    char role[SIZE];
    char fullName[SIZE];
    char status[SIZE];
} User;

typedef struct {
    char username[SIZE];
    char name[SIZE];
    int roomNo;
    float feeDue;
} Student;

typedef struct {
    int roomNo;
    int totalBeds;
    int occupiedBeds;
} Room;

typedef struct {
    char username[SIZE];
    int roomNo;
    char status[SIZE];
} Application;

typedef struct {
    char username[SIZE];
    float amount;
} Payment;

/* Function declarations */
void createFiles(void);
void readText(const char prompt[], char text[], int size);
int readInt(int *value);
int readFloat(float *value);
void registerUser(void);
void createAdminByAdmin(void);
void approveAccountant(void);
int hasRegisteredUsers(void);
int hasApprovedAdmin(void);
int parseUserLine(char line[], User *u);
int usernameExists(char username[]);
int login(char username[], char role[]);
void loginMenu(void);
void studentMenu(char username[]);
void adminMenu(void);
void accountantMenu(char username[]);
void addRoom(void);
void viewRooms(void);
void recordSystemVisit(char username[], char role[]);
void viewSystemVisits(void);
void applyForRoom(char username[]);
void viewMyApplication(char username[]);
void viewApplications(void);
void approveApplication(void);
void reassignRoom(void);
void viewStudents(void);
void payRoomFee(char username[]);
void recordStudentPayment(void);
void viewPayments(void);
void viewFeeStatus(void);
void submitComplaint(char username[]);
void viewComplaints(void);
void submitServiceRequest(char username[]);
void viewServiceRequests(void);
void generateReport(void);
int readStudent(char username[], Student *s);
int updateStudent(Student s);
int updateRoom(Room r);
int findRoom(int roomNo, Room *r);
int replaceFile(char oldName[], char tempName[]);

void readText(const char prompt[], char text[], int size) {
    int length;
    int ch;

    printf("%s", prompt);
    if (fgets(text, size, stdin) == NULL) {
        text[0] = '\0';
        return;
    }

    length = (int)strlen(text);
    if (length > 0 && text[length - 1] == '\n') {
        text[length - 1] = '\0';
    } else {
        while ((ch = getchar()) != '\n' && ch != EOF) {

        }
    }
}

int readInt(int *value) {
    char line[SIZE];
    char extra;

    if (fgets(line, sizeof(line), stdin) == NULL)
        return 0;
    return sscanf(line, "%d %c", value, &extra) == 1;
}

int readFloat(float *value) {
    char line[SIZE];
    char extra;

    if (fgets(line, sizeof(line), stdin) == NULL)
        return 0;
    return sscanf(line, "%f %c", value, &extra) == 1;
}

int main(void) {
    int choice;
    createFiles();

    do {
        printf("\nHOSTEL MANAGEMENT SYSTEM\n");
        if (!hasRegisteredUsers()) {
            printf("1. Registration\n");
            printf("0. Exit\n");
            printf("Please register first.\n");
        } else {
            printf("1. Registration\n");
            printf("2. Login\n");
            printf("0. Exit\n");
        }
        printf("Enter choice: ");
        if (readInt(&choice) != 1) {
            printf("Invalid input.\n");
            return 0;
        }

        if (choice == 1) {
            registerUser();
        } else if (choice == 2) {
            if (hasRegisteredUsers())
                loginMenu();
            else
                printf("Please register before login.\n");
        } else if (choice != 0) {
            printf("Invalid choice!\n");
        }
    } while (choice != 0);

    printf("Thank you!\n");
    return 0;
}

void createFiles(void) {
    const char *names[] = {
        "users.txt", "students.txt", "rooms.txt", "applications.txt",
        "payments.txt", "complaints.txt", "requests.txt", "system_visits.txt"
    };
    FILE *fp;
    int i;

    for (i = 0; i < 8; i++) {
        fp = fopen(names[i], "a");
        if (fp == NULL) {
            printf("Could not open %s.\n", names[i]);
        } else {
            fclose(fp);
        }
    }
}

int hasRegisteredUsers(void) {
    char line[500];
    FILE *fp = fopen("users.txt", "r");
    if (fp == NULL)
        return 0;

    while (fgets(line, sizeof(line), fp) != NULL) {
        if (line[0] != '\n' && line[0] != '\0') {
            fclose(fp);
            return 1;
        }
    }
    fclose(fp);
    return 0;
}


int parseUserLine(char line[], User *u) {
    int fields;
    u->status[0] = '\0';
    fields = sscanf(line, "%99[^|]|%99[^|]|%99[^|]|%99[^|]|%99[^\n]",
                    u->username, u->password, u->role, u->fullName, u->status);
    if (fields == 5)
        return 1;

    fields = sscanf(line, "%99[^|]|%99[^|]|%99[^|]|%99[^\n]",
                    u->username, u->password, u->role, u->fullName);
    if (fields == 4) {

        if (strcmp(u->role, "student") == 0)
            strcpy(u->status, "APPROVED");
        else
            strcpy(u->status, "PENDING");
        return 1;
    }
    return 0;
}

int usernameExists(char username[]) {
    char line[500];
    User u;
    FILE *fp = fopen("users.txt", "r");
    if (fp == NULL)
        return 0;

    while (fgets(line, sizeof(line), fp) != NULL) {
        if (parseUserLine(line, &u) && strcmp(u.username, username) == 0) {
            fclose(fp);
            return 1;
        }
    }
    fclose(fp);
    return 0;
}

int hasApprovedAdmin(void) {
    char line[500];
    User u;
    FILE *fp = fopen("users.txt", "r");
    if (fp == NULL)
        return 0;

    while (fgets(line, sizeof(line), fp) != NULL) {
        if (parseUserLine(line, &u) && strcmp(u.role, "admin") == 0 &&
            strcmp(u.status, "APPROVED") == 0) {
            fclose(fp);
            return 1;
        }
    }
    fclose(fp);
    return 0;
}

void registerUser(void) {
    User u;
    Student s;
    char setupCode[SIZE];
    FILE *fp;
    int choice;

    printf("\nREGISTRATION\n");
    printf("1. Student\n2. Accountant\n");
    printf("3. Main Administrator\n0. Back\n");
    printf("Select role: ");
    if (readInt(&choice) != 1) {
        printf("Invalid role.\n");
        return;
    }

    if (choice == 0)
        return;
    if (choice == 1) {
        strcpy(u.role, "student");
        strcpy(u.status, "APPROVED");
    } else if (choice == 2) {
        strcpy(u.role, "accountant");
        strcpy(u.status, "PENDING");
    } else if (choice == 3) {
        if (hasApprovedAdmin()) {
            printf("An administrator already exists. Ask an existing administrator to create another admin account.\n");
            return;
        }
        readText("Enter one-time administrator setup code: ", setupCode, SIZE);
        if (strcmp(setupCode, ADMIN_SETUP_CODE) != 0) {
            printf("Incorrect setup code. Administrator registration denied.\n");
            return;
        }
        strcpy(u.role, "admin");
        strcpy(u.status, "APPROVED");
    } else {
        printf("Invalid role!\n");
        return;
    }

    readText("Enter your full name: ", u.fullName, SIZE);
    readText("Create username : ", u.username, SIZE);
    readText("Create password : ", u.password, SIZE);

    if (strchr(u.fullName, '|') != NULL || strchr(u.username, '|') != NULL ||
        strchr(u.password, '|') != NULL || u.fullName[0] == '\0' ||
        u.username[0] == '\0' || u.password[0] == '\0') {
        printf("Fields cannot be empty and the | character cannot be used.\n");
        return;
    }

    if (usernameExists(u.username)) {
        printf("Username already exists. Choose another one.\n");
        return;
    }

    if (strcmp(u.role, "student") == 0) {
        FILE *studentFile;
        strcpy(s.username, u.username);
        strcpy(s.name, u.fullName);
        s.roomNo = 0;
        s.feeDue = 0.0f;
        studentFile = fopen("students.txt", "a");
        if (studentFile == NULL) {
            printf("Cannot open students.txt. Registration was not completed.\n");
            return;
        }
        if (fprintf(studentFile, "%s|%s|%d|%.2f\n", s.username, s.name,
                    s.roomNo, s.feeDue) < 0) {
            fclose(studentFile);
            printf("Could not save student record.\n");
            return;
        }
        fclose(studentFile);
    }

    fp = fopen("users.txt", "a");
    if (fp == NULL) {
        printf("Cannot open users.txt.\n");
        return;
    }
    if (fprintf(fp, "%s|%s|%s|%s|%s\n", u.username, u.password,
                u.role, u.fullName, u.status) < 0) {
        fclose(fp);
        printf("Could not save user account.\n");
        return;
    }
    fclose(fp);

    if (strcmp(u.role, "accountant") == 0)
        printf("Registration request submitted. You can login only after administrator approval.\n");
    else
        printf("Registration successful! You can now login.\n");
}

void createAdminByAdmin(void) {
    User u;
    FILE *fp;

    readText("Enter administrator full name: ", u.fullName, SIZE);
    readText("Create administrator username: ", u.username, SIZE);
    readText("Create administrator password: ", u.password, SIZE);

    if (u.fullName[0] == '\0' || u.username[0] == '\0' || u.password[0] == '\0' ||
        strchr(u.fullName, '|') || strchr(u.username, '|') || strchr(u.password, '|')) {
        printf("Invalid or empty information.\n");
        return;
    }
    if (usernameExists(u.username)) {
        printf("Username already exists.\n");
        return;
    }

    strcpy(u.role, "admin");
    strcpy(u.status, "APPROVED");
    fp = fopen("users.txt", "a");
    if (fp == NULL) {
        printf("Cannot open users.txt.\n");
        return;
    }
    if (fprintf(fp, "%s|%s|%s|%s|%s\n", u.username, u.password,
                u.role, u.fullName, u.status) < 0)
        printf("Could not save administrator account.\n");
    else
        printf("New administrator account created successfully.\n");
    fclose(fp);
}

void approveAccountant(void) {
    char line[500], username[SIZE];
    User u;
    FILE *fp, *out;
    int found = 0, writeError = 0;

    readText("Enter accountant username to approve: ", username, SIZE);
    fp = fopen("users.txt", "r");
    if (fp == NULL) {
        printf("No user records found.\n");
        return;
    }
    out = fopen("users.tmp", "w");
    if (out == NULL) {
        fclose(fp);
        printf("Could not create temporary user file.\n");
        return;
    }

    while (fgets(line, sizeof(line), fp) != NULL) {
        char original[500];
        strcpy(original, line);
        if (parseUserLine(line, &u)) {
            if (strcmp(u.username, username) == 0 &&
                strcmp(u.role, "accountant") == 0 &&
                strcmp(u.status, "PENDING") == 0) {
                strcpy(u.status, "APPROVED");
                found = 1;
            }
            if (fprintf(out, "%s|%s|%s|%s|%s\n", u.username, u.password,
                        u.role, u.fullName, u.status) < 0)
                writeError = 1;
        } else if (fprintf(out, "%s", original) < 0) {
            writeError = 1;
        }
    }
    fclose(fp);
    if (fclose(out) != 0) writeError = 1;

    if (writeError) {
        remove("users.tmp");
        printf("Could not write user records.\n");
        return;
    }
    if (!found) {
        remove("users.tmp");
        printf("No pending accountant request found for that username.\n");
        return;
    }
    if (replaceFile("users.txt", "users.tmp"))
        printf("Accountant approved successfully. They can now login.\n");
}

void loginMenu(void) {
    char username[SIZE], role[SIZE];
    if (login(username, role)) {
        if (strcmp(role, "student") == 0)
            studentMenu(username);
        else if (strcmp(role, "admin") == 0)
            adminMenu();
        else if (strcmp(role, "accountant") == 0)
            accountantMenu(username);
        else
            printf("Unknown user role.\n");
    }
}

int login(char loggedUsername[], char loggedRole[]) {
    User u;
    char username[SIZE], password[SIZE], line[400];
    FILE *fp;

    printf("\nLOGIN\n");
    readText("Username: ", username, SIZE);
    readText("Password: ", password, SIZE);

    fp = fopen("users.txt", "r");
    if (fp == NULL) {
        printf("No registered account. Please register first.\n");
        return 0;
    }

    while (fgets(line, sizeof(line), fp) != NULL) {
        if (parseUserLine(line, &u)) {
            if (strcmp(username, u.username) == 0 && strcmp(password, u.password) == 0) {
                if (strcmp(u.status, "APPROVED") != 0) {
                    printf("Your accountant account is waiting for administrator approval.\n");
                    fclose(fp);
                    return 0;
                }
                strcpy(loggedUsername, u.username);
                strcpy(loggedRole, u.role);
                printf("Login successful. Welcome, %s!\n", u.fullName);
                fclose(fp);
                if (strcmp(u.role, "student") == 0 || strcmp(u.role, "accountant") == 0)
                    recordSystemVisit(u.username, u.role);
                return 1;
            }
        }
    }
    fclose(fp);
    printf("Incorrect username or password.\n");
    return 0;
}

void studentMenu(char username[]) {
    int choice;
    do {
        printf("\nSTUDENT MENU\n");
        printf("1. View Available Rooms\n2. Apply for a Room\n3. View My Application\n");
        printf("4. Pay Room Fee\n5. Submit Complaint\n6. Submit Service Request\n0. Logout\n");
        printf("Enter choice: ");
        if (readInt(&choice) != 1) return;
        switch (choice) {
            case 1: viewRooms(); break;
            case 2: applyForRoom(username); break;
            case 3: viewMyApplication(username); break;
            case 4: payRoomFee(username); break;
            case 5: submitComplaint(username); break;
            case 6: submitServiceRequest(username); break;
            case 0: printf("Logged out.\n"); break;
            default: printf("Invalid choice!\n");
        }
    } while (choice != 0);
}

void adminMenu(void) {
    int choice;
    do {
        printf("\nADMINISTRATOR MENU\n");
        printf("1. Add Room\n2. View All Rooms\n3. View Student Records\n");
        printf("4. View Room Applications\n5. Approve Application\n6. View Complaints\n");
        printf("7. Reassign Room\n8. View Service Requests\n9. View System Visit Records\n");
        printf("10. Generate Report\n11. Approve Accountant\n12. Create Administrator Account\n0. Logout\nEnter choice: ");
        if (readInt(&choice) != 1) return;
        switch (choice) {
            case 1: addRoom(); break;
            case 2: viewRooms(); break;
            case 3: viewStudents(); break;
            case 4: viewApplications(); break;
            case 5: approveApplication(); break;
            case 6: viewComplaints(); break;
            case 7: reassignRoom(); break;
            case 8: viewServiceRequests(); break;
            case 9: viewSystemVisits(); break;
            case 10: generateReport(); break;
            case 11: approveAccountant(); break;
            case 12: createAdminByAdmin(); break;
            case 0: printf("Logged out.\n"); break;
            default: printf("Invalid choice!\n");
        }
    } while (choice != 0);
}

void accountantMenu(char username[]) {
    int choice;
    (void)username;
    do {
        printf("\nACCOUNTANT MENU\n");
        printf("1. View Rooms\n2. View Student Fee Status\n");
        printf("3. View Payment Records\n4. Record Student Payment\n0. Logout\n");
        printf("Enter choice: ");
        if (readInt(&choice) != 1) return;
        switch (choice) {
            case 1: viewRooms(); break;
            case 2: viewFeeStatus(); break;
            case 3: viewPayments(); break;
            case 4: recordStudentPayment(); break;
            case 0: printf("Logged out.\n"); break;
            default: printf("Invalid choice!\n");
        }
    } while (choice != 0);
}

void addRoom(void) {
    Room r, old;
    FILE *fp;
    printf("Enter room number: ");
    if (readInt(&r.roomNo) != 1) return;
    printf("Enter total beds: ");
    if (readInt(&r.totalBeds) != 1) return;
    if (r.roomNo <= 0 || r.totalBeds <= 0) {
        printf("Room number and total beds must be positive.\n");
        return;
    }
    if (findRoom(r.roomNo, &old)) {
        printf("This room number already exists.\n");
        return;
    }
    r.occupiedBeds = 0;
    fp = fopen("rooms.txt", "a");
    if (fp == NULL) {
        printf("Cannot open rooms.txt.\n");
        return;
    }
    if (fprintf(fp, "%d|%d|%d\n", r.roomNo, r.totalBeds, r.occupiedBeds) < 0)
        printf("Could not save room record.\n");
    else
        printf("Room added successfully.\n");
    fclose(fp);
}

int findRoom(int roomNo, Room *r) {
    FILE *fp = fopen("rooms.txt", "r");
    if (fp == NULL) return 0;
    while (fscanf(fp, "%d|%d|%d", &r->roomNo, &r->totalBeds, &r->occupiedBeds) == 3) {
        if (r->roomNo == roomNo) {
            fclose(fp);
            return 1;
        }
    }
    fclose(fp);
    return 0;
}

void viewRooms(void) {
    Room r;
    FILE *fp = fopen("rooms.txt", "r");
    int found = 0;
    if (fp == NULL) {
        printf("No room records found.\n");
        return;
    }
    printf("\nRoom No\tTotal Beds\tOccupied Beds\tAvailable Beds\n");
    while (fscanf(fp, "%d|%d|%d", &r.roomNo, &r.totalBeds, &r.occupiedBeds) == 3) {
        printf("%d\t%d\t\t%d\t\t%d\n", r.roomNo, r.totalBeds,
               r.occupiedBeds, r.totalBeds - r.occupiedBeds);
        found = 1;
    }
    if (!found) printf("No room records found.\n");
    fclose(fp);
}

void recordSystemVisit(char username[], char role[]) {
    FILE *fp;
    time_t now;
    struct tm *timeInfo;
    char dateTime[SIZE];

    now = time(NULL);
    timeInfo = localtime(&now);
    if (timeInfo == NULL) {
        printf("System visit time could not be recorded.\n");
        return;
    }

    if (strftime(dateTime, sizeof(dateTime), "%Y-%m-%d %H:%M:%S", timeInfo) == 0) {
        printf("System visit time could not be recorded.\n");
        return;
    }

    fp = fopen("system_visits.txt", "a");
    if (fp == NULL) {
        printf("System visit could not be recorded.\n");
        return;
    }

    if (fprintf(fp, "%s|%s|%s\n", username, role, dateTime) < 0)
        printf("Could not save system visit record.\n");
    fclose(fp);
}

void viewSystemVisits(void) {
    char line[400];
    char usernames[500][SIZE];
    char roles[500][SIZE];
    int counts[500] = {0};
    int userCount = 0;
    int i, found = 0;
    char username[SIZE], role[SIZE], dateTime[SIZE];
    FILE *fp = fopen("system_visits.txt", "r");

    if (fp == NULL) {
        printf("No system visit records found.\n");
        return;
    }

    printf("\SYSTEM VISIT HISTORY\n");
    printf("Username\tRole\t\tDate and Time\n");


    while (fgets(line, sizeof(line), fp) != NULL) {
        if (sscanf(line, "%99[^|]|%99[^|]|%99[^\n]", username, role, dateTime) == 3) {
            printf("%s\t%s\t%s\n", username, role, dateTime);
            found = 1;

            for (i = 0; i < userCount; i++) {
                if (strcmp(usernames[i], username) == 0 && strcmp(roles[i], role) == 0)
                    break;
            }
            if (i < userCount) {
                counts[i]++;
            } else if (userCount < 500) {
                strcpy(usernames[userCount], username);
                strcpy(roles[userCount], role);
                counts[userCount] = 1;
                userCount++;
            }
        }
    }
    fclose(fp);

    if (!found) {
        printf("No system visit records found.\n");
        return;
    }

    printf("\nTOTAL VISITS BY USER\n");
    printf("Username\tRole\t\tTotal Visits\n");

    for (i = 0; i < userCount; i++)
        printf("%s\t%s\t%d\n", usernames[i], roles[i], counts[i]);
}

int readStudent(char username[], Student *s) {
    FILE *fp = fopen("students.txt", "r");
    if (fp == NULL) return 0;
    while (fscanf(fp, " %99[^|]|%99[^|]|%d|%f", s->username, s->name,
                  &s->roomNo, &s->feeDue) == 4) {
        if (strcmp(s->username, username) == 0) {
            fclose(fp);
            return 1;
        }
    }
    fclose(fp);
    return 0;
}

int replaceFile(char oldName[], char tempName[]) {
    char backupName[SIZE];
    sprintf(backupName, "%s.bak", oldName);
    remove(backupName);
    if (rename(oldName, backupName) != 0) {
        printf("Could not create backup of %s.\n", oldName);
        remove(tempName);
        return 0;
    }
    if (rename(tempName, oldName) != 0) {
        rename(backupName, oldName);
        printf("Could not replace %s. Original file restored.\n", oldName);
        remove(tempName);
        return 0;
    }
    remove(backupName);
    return 1;
}

int updateStudent(Student s) {
    Student t;
    FILE *fp = fopen("students.txt", "r");
    FILE *out = fopen("students.tmp", "w");
    int found = 0;
    if (out == NULL) {
        if (fp != NULL) fclose(fp);
        printf("Cannot create temporary student file.\n");
        return 0;
    }
    if (fp != NULL) {
        while (fscanf(fp, " %99[^|]|%99[^|]|%d|%f", t.username, t.name,
                      &t.roomNo, &t.feeDue) == 4) {
            if (strcmp(t.username, s.username) == 0) {
                t = s;
                found = 1;
            }
            if (fprintf(out, "%s|%s|%d|%.2f\n", t.username, t.name,
                        t.roomNo, t.feeDue) < 0) found = -1;
        }
        fclose(fp);
    }
    if (!found && found != -1) {
        if (fprintf(out, "%s|%s|%d|%.2f\n", s.username, s.name,
                    s.roomNo, s.feeDue) < 0) found = -1;
        else found = 1;
    }
    if (fclose(out) != 0) found = -1;
    if (found == -1) {
        remove("students.tmp");
        printf("Could not write student records.\n");
        return 0;
    }
    return replaceFile("students.txt", "students.tmp");
}

int updateRoom(Room r) {
    Room t;
    FILE *fp = fopen("rooms.txt", "r");
    FILE *out = fopen("rooms.tmp", "w");
    int found = 0;
    if (out == NULL) {
        if (fp != NULL) fclose(fp);
        printf("Cannot create temporary room file.\n");
        return 0;
    }
    if (fp != NULL) {
        while (fscanf(fp, "%d|%d|%d", &t.roomNo, &t.totalBeds, &t.occupiedBeds) == 3) {
            if (t.roomNo == r.roomNo) {
                t = r;
                found = 1;
            }
            if (fprintf(out, "%d|%d|%d\n", t.roomNo, t.totalBeds, t.occupiedBeds) < 0)
                found = -1;
        }
        fclose(fp);
    }
    if (!found && found != -1) {
        if (fprintf(out, "%d|%d|%d\n", r.roomNo, r.totalBeds, r.occupiedBeds) < 0)
            found = -1;
        else found = 1;
    }
    if (fclose(out) != 0) found = -1;
    if (found == -1) {
        remove("rooms.tmp");
        printf("Could not write room records.\n");
        return 0;
    }
    return replaceFile("rooms.txt", "rooms.tmp");
}

void applyForRoom(char username[]) {
    Student s;
    Room r;
    Application a;
    FILE *fp;
    int roomNo;
    char appUser[SIZE], appStatus[SIZE];
    int appRoom;

    if (!readStudent(username, &s)) {
        printf("Student record not found. Please contact the administrator.\n");
        return;
    }
    if (s.roomNo != 0) {
        printf("You already have an assigned room.\n");
        return;
    }

    printf("\nAvailable rooms:\n");
    viewRooms();
    printf("Enter room number you want to apply for: ");
    if (readInt(&roomNo) != 1) return;

    if (!findRoom(roomNo, &r) || r.occupiedBeds >= r.totalBeds) {
        printf("Sorry! This room has no available beds. Application not submitted.\n");
        return;
    }

    fp = fopen("applications.txt", "r");
    if (fp != NULL) {
        while (fscanf(fp, " %99[^|]|%d|%99[^\n]", appUser, &appRoom, appStatus) == 3) {
            if (strcmp(appUser, username) == 0 && strcmp(appStatus, "Pending") == 0) {
                fclose(fp);
                printf("You already have a pending room application.\n");
                return;
            }
        }
        fclose(fp);
    }

    strcpy(a.username, username);
    a.roomNo = roomNo;
    strcpy(a.status, "Pending");
    fp = fopen("applications.txt", "a");
    if (fp == NULL) {
        printf("Cannot open applications.txt.\n");
        return;
    }
    if (fprintf(fp, "%s|%d|%s\n", a.username, a.roomNo, a.status) < 0)
        printf("Could not save application.\n");
    else
        printf("Room application submitted successfully. Status: Pending.\n");
    fclose(fp);
}

void viewMyApplication(char username[]) {
    char appUser[SIZE], status[SIZE];
    int roomNo, found = 0;
    FILE *fp = fopen("applications.txt", "r");
    if (fp == NULL) {
        printf("No application records found.\n");
        return;
    }
    while (fscanf(fp, " %99[^|]|%d|%99[^\n]", appUser, &roomNo, status) == 3) {
        if (strcmp(appUser, username) == 0) {
            printf("Room: %d | Status: %s\n", roomNo, status);
            found = 1;
        }
    }
    fclose(fp);
    if (!found) printf("You have not applied for any room.\n");
}

void viewApplications(void) {
    char username[SIZE], status[SIZE];
    int roomNo, found = 0;
    FILE *fp = fopen("applications.txt", "r");
    if (fp == NULL) {
        printf("No applications found.\n");
        return;
    }
    printf("\nUsername\tRoom No\tStatus\n");
    while (fscanf(fp, " %99[^|]|%d|%99[^\n]", username, &roomNo, status) == 3) {
        printf("%s\t%d\t%s\n", username, roomNo, status);
        found = 1;
    }
    if (!found) printf("No applications found.\n");
    fclose(fp);
}

void approveApplication(void) {
    char username[SIZE], appUser[SIZE], status[SIZE];
    int roomNo, found = 0;
    FILE *fp, *out;
    Student s;
    Room r;

    readText("Enter student username to approve: ", username, SIZE);
    fp = fopen("applications.txt", "r");
    if (fp == NULL) {
        printf("No applications found.\n");
        return;
    }
    while (fscanf(fp, " %99[^|]|%d|%99[^\n]", appUser, &roomNo, status) == 3) {
        if (strcmp(appUser, username) == 0 && strcmp(status, "Pending") == 0) {
            found = 1;
            break;
        }
    }
    fclose(fp);
    if (!found) {
        printf("No pending application found for this student.\n");
        return;
    }
    if (!readStudent(username, &s) || s.roomNo != 0) {
        printf("Student record not found or student already has a room.\n");
        return;
    }
    if (!findRoom(roomNo, &r) || r.occupiedBeds >= r.totalBeds) {
        printf("No bed is currently available in that room.\n");
        return;
    }

    s.roomNo = roomNo;
    s.feeDue = 5000.0f;
    r.occupiedBeds++;
    if (!updateStudent(s)) return;
    if (!updateRoom(r)) {
        printf("Room update failed. Please check room records.\n");
        return;
    }

    fp = fopen("applications.txt", "r");
    out = fopen("applications.tmp", "w");
    if (fp == NULL || out == NULL) {
        if (fp != NULL) fclose(fp);
        if (out != NULL) fclose(out);
        printf("Could not update application status.\n");
        return;
    }
    while (fscanf(fp, " %99[^|]|%d|%99[^\n]", appUser, &roomNo, status) == 3) {
        if (strcmp(appUser, username) == 0 && strcmp(status, "Pending") == 0)
            strcpy(status, "Approved");
        fprintf(out, "%s|%d|%s\n", appUser, roomNo, status);
    }
    fclose(fp);
    fclose(out);
    if (replaceFile("applications.txt", "applications.tmp"))
        printf("Application approved. Room allocated. Fee due: 5000.\n");
}

void reassignRoom(void) {
    char username[SIZE];
    Student s;
    Room oldRoom, newRoom;
    int newRoomNo;

    readText("Enter student username: ", username, SIZE);
    if (!readStudent(username, &s) || s.roomNo == 0) {
        printf("Student not found or has no assigned room.\n");
        return;
    }
    printf("Enter new room number: ");
    if (readInt(&newRoomNo) != 1) return;
    if (newRoomNo == s.roomNo) {
        printf("Student is already assigned to this room.\n");
        return;
    }
    if (!findRoom(newRoomNo, &newRoom) || newRoom.occupiedBeds >= newRoom.totalBeds) {
        printf("New room is not available.\n");
        return;
    }
    if (!findRoom(s.roomNo, &oldRoom)) {
        printf("Previous room record not found.\n");
        return;
    }
    oldRoom.occupiedBeds--;
    if (oldRoom.occupiedBeds < 0) oldRoom.occupiedBeds = 0;
    newRoom.occupiedBeds++;
    s.roomNo = newRoomNo;
    if (updateStudent(s) && updateRoom(oldRoom) && updateRoom(newRoom))
        printf("Room reassigned successfully.\n");
}

void viewStudents(void) {
    Student s;
    FILE *fp = fopen("students.txt", "r");
    int found = 0;
    if (fp == NULL) {
        printf("No student records found.\n");
        return;
    }
    printf("\nUsername\tFull Name\tRoom No\tFee Due\n");
    while (fscanf(fp, " %99[^|]|%99[^|]|%d|%f", s.username, s.name,
                  &s.roomNo, &s.feeDue) == 4) {
        printf("%s\t%s\t%d\t%.2f\n", s.username, s.name, s.roomNo, s.feeDue);
        found = 1;
    }
    if (!found) printf("No student records found.\n");
    fclose(fp);
}

void payRoomFee(char username[]) {
    Student s;
    Payment p;
    FILE *fp;
    if (!readStudent(username, &s) || s.roomNo == 0) {
        printf("You must have an assigned room before paying room fees.\n");
        return;
    }
    printf("Current fee due: %.2f\nEnter payment amount: ", s.feeDue);
    if (readFloat(&p.amount) != 1 || p.amount <= 0) {
        printf("Invalid payment amount.\n");
        return;
    }
    strcpy(p.username, username);
    fp = fopen("payments.txt", "a");
    if (fp == NULL) {
        printf("Cannot open payments.txt.\n");
        return;
    }
    if (fprintf(fp, "%s|%.2f\n", p.username, p.amount) < 0) {
        fclose(fp);
        printf("Could not save payment.\n");
        return;
    }
    fclose(fp);
    s.feeDue -= p.amount;
    if (s.feeDue < 0) s.feeDue = 0;
    if (updateStudent(s))
        printf("Payment recorded. Remaining fee: %.2f\n", s.feeDue);
}

void recordStudentPayment(void) {
    char username[SIZE];
    Student s;
    Payment p;
    FILE *fp;
    readText("Enter student username: ", username, SIZE);
    if (!readStudent(username, &s)) {
        printf("Student not found.\n");
        return;
    }
    printf("Current fee due: %.2f\nEnter payment amount: ", s.feeDue);
    if (readFloat(&p.amount) != 1 || p.amount <= 0) {
        printf("Invalid payment amount.\n");
        return;
    }
    strcpy(p.username, username);
    fp = fopen("payments.txt", "a");
    if (fp == NULL) {
        printf("Cannot open payments.txt.\n");
        return;
    }
    if (fprintf(fp, "%s|%.2f\n", p.username, p.amount) < 0) {
        fclose(fp);
        printf("Could not save payment.\n");
        return;
    }
    fclose(fp);
    s.feeDue -= p.amount;
    if (s.feeDue < 0) s.feeDue = 0;
    if (updateStudent(s))
        printf("Payment recorded. Remaining fee: %.2f\n", s.feeDue);
}

void viewPayments(void) {
    Payment p;
    FILE *fp = fopen("payments.txt", "r");
    int found = 0;
    if (fp == NULL) {
        printf("No payment records found.\n");
        return;
    }
    printf("\nUsername\tAmount\n");
    while (fscanf(fp, " %99[^|]|%f", p.username, &p.amount) == 2) {
        printf("%s\t%.2f\n", p.username, p.amount);
        found = 1;
    }
    if (!found) printf("No payment records found.\n");
    fclose(fp);
}

void viewFeeStatus(void) {
    viewStudents();
}

void submitComplaint(char username[]) {
    char description[DESC];
    FILE *fp;
    readText("Enter complaint: ", description, DESC);
    fp = fopen("complaints.txt", "a");
    if (fp == NULL) {
        printf("Cannot open complaints.txt.\n");
        return;
    }
    if (fprintf(fp, "%s|%s|Pending\n", username, description) < 0)
        printf("Could not save complaint.\n");
    else
        printf("Complaint submitted successfully.\n");
    fclose(fp);
}

void viewComplaints(void) {
    char line[400];
    FILE *fp = fopen("complaints.txt", "r");
    if (fp == NULL) {
        printf("No complaints found.\n");
        return;
    }
    printf("\nComplaint Records:\n");
    while (fgets(line, sizeof(line), fp) != NULL) printf("%s", line);
    fclose(fp);
}

void submitServiceRequest(char username[]) {
    char description[DESC];
    FILE *fp;
    readText("Enter service request: ", description, DESC);
    fp = fopen("requests.txt", "a");
    if (fp == NULL) {
        printf("Cannot open requests.txt.\n");
        return;
    }
    if (fprintf(fp, "%s|%s|Pending\n", username, description) < 0)
        printf("Could not save service request.\n");
    else
        printf("Service request submitted successfully.\n");
    fclose(fp);
}

void viewServiceRequests(void) {
    char line[400];
    FILE *fp = fopen("requests.txt", "r");
    if (fp == NULL) {
        printf("No service requests found.\n");
        return;
    }
    printf("\nService Request Records:\n");
    while (fgets(line, sizeof(line), fp) != NULL) printf("%s", line);
    fclose(fp);
}

void generateReport(void) {
    printf("\n HOSTEL REPORT\n");
    printf("\n Student Records \n");
    viewStudents();
    printf("\nRoom Records\n");
    viewRooms();
    printf("\n Payment Records \n");
    viewPayments();
    printf("\nSystem Visit History\n");
    viewSystemVisits();
}
