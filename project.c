#include <stdio.h>
#include <string.h>

struct Hostel {
    int room_no;
    int floor;
    char mentor[100];
    int no_of_students;
};

void initialdata() {
    struct Hostel s[10] = {
        {101, 1, "anand kumar", 5},
        {105, 1, "harsha", 6},
        {107, 1, "madhav", 7},
        {110, 2, "venu", 6},
        {115, 2, "raghu", 7},
        {130, 3, "bhadra", 6},
        {133, 3, "gopi", 7},
        {150, 4, "deekshith", 5},
        {114, 4, "akhil", 7},
        {145, 10, "sai", 7}
    };

    FILE *fp = fopen("data.txt", "w");
    if (!fp) {
        printf("Unable to open file for writing.\n");
        return;
    }

    for (int i = 0; i < 10; i++) {
        fprintf(fp, "%d,%d,%s,%d\n", s[i].room_no, s[i].floor, s[i].mentor, s[i].no_of_students);
    }

    fclose(fp);
}

void displayall() {
    struct Hostel s;
    FILE *fp = fopen("data.txt", "r");
    if (!fp) {
        printf("Unable to open file for reading.\n");
        return;
    }

    printf("--------- HOSTEL DETAILS ----------\n");

    while (fscanf(fp, "%d,%d,%99[^,],%d\n", &s.room_no, &s.floor, s.mentor, &s.no_of_students) == 4) {
        printf("Room Number       : %d\n", s.room_no);
        printf("Floor Number      : %d\n", s.floor);
        printf("Mentor Name       : %s\n", s.mentor);
        printf("No. of Students   : %d\n", s.no_of_students);
        printf("-----------------------------------\n");
    }

    fclose(fp);
}

void deleteRecord() {
    struct Hostel s;
    int delete_id, found = 0;
    printf("Enter the room number you want to remove: ");
    scanf("%d", &delete_id);

    FILE *fp = fopen("data.txt", "r");
    FILE *fp1 = fopen("temp.txt", "w");
    if (!fp || !fp1) {
        printf("Unable to open files.\n");
        return;
    }

    while (fscanf(fp, "%d,%d,%99[^,],%d\n", &s.room_no, &s.floor, s.mentor, &s.no_of_students) == 4) {
        if (s.room_no != delete_id) {
            fprintf(fp1, "%d,%d,%s,%d\n", s.room_no, s.floor, s.mentor, s.no_of_students);
        } else {
            found = 1;
        }
    }

    fclose(fp);
    fclose(fp1);
    remove("data.txt");
    rename("temp.txt", "data.txt");

    if (found)
        printf("Data of room number %d deleted successfully.\n", delete_id);
    else
        printf("No data found for room number %d.\n", delete_id);
}

void searchById() {
    struct Hostel s;
    int search_id, found = 0;
    printf("Enter the room number to find: ");
    scanf("%d", &search_id);

    FILE *fp = fopen("data.txt", "r");
    if (!fp) {
        printf("Unable to open file.\n");
        return;
    }

    while (fscanf(fp, "%d,%d,%99[^,],%d\n", &s.room_no, &s.floor, s.mentor, &s.no_of_students) == 4) {
        if (s.room_no == search_id) {
            printf("Record Found!\n");
            printf("Room Number     : %d\n", s.room_no);
            printf("Floor Number    : %d\n", s.floor);
            printf("Mentor          : %s\n", s.mentor);
            printf("No. of Students : %d\n", s.no_of_students);
            found = 1;
            break;
        }
    }

    if (!found)
        printf("No record found for room number %d.\n", search_id);

    fclose(fp);
}

void additem() {
    struct Hostel s;
    FILE *fp = fopen("data.txt", "a");
    if (!fp) {
        printf("Unable to open file.\n");
        return;
    }

    printf("Enter the details of the new room:\n");
    printf("Room Number: ");
    scanf("%d", &s.room_no);
    printf("Floor: ");
    scanf("%d", &s.floor);
    getchar();
    printf("Mentor Name: ");
    fgets(s.mentor, 100, stdin);
    s.mentor[strcspn(s.mentor, "\n")] = '\0';
    printf("No. of Students: ");
    scanf("%d", &s.no_of_students);

    fprintf(fp, "%d,%d,%s,%d\n", s.room_no, s.floor, s.mentor, s.no_of_students);
    fclose(fp);
    printf("New data added successfully!\n");
}

int main() {
    int choice;
    initialdata();

    while (1) {
        printf("\n===== HOSTEL MANAGEMENT MENU =====\n");
        printf("1. Display All Records\n");
        printf("2. Search by Room Number\n");
        printf("3. Add New Record\n");
        printf("4. Delete Record\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                displayall();
                break;
            case 2:
                searchById();
                break;
            case 3:
                additem();
                break;
            case 4:
                deleteRecord();
                break;
            case 5:
                printf("Exiting program.\n");
                return 0;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }
}
