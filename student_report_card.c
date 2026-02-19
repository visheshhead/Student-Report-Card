#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STUDENTS 50
#define MAX_NAME 50
#define SUBJECTS 5

typedef struct {
    int id;
    char name[MAX_NAME];
    float marks[SUBJECTS];
    float extra_marks;
    int attendance;
    float gpa;
} Student;

// Function to calculate GPA (including extra-curricular)
float calculateGPA(Student s) {
    float sum = 0.0;
    for(int i=0; i<SUBJECTS; i++) sum += s.marks[i];
    sum += s.extra_marks; // include extra-curricular
    return sum / (SUBJECTS + 1) / 20.0; // Scale to 5
}

// Function to generate bar chart for marks
void printBarChart(Student s) {
    printf("\nMarks Bar Chart:\n");
    for(int i=0; i<SUBJECTS; i++){
        printf("Subject %d: ", i+1);
        int stars = (int)(s.marks[i]/2); // scale 0-50 stars
        for(int j=0; j<stars; j++) printf("*");
        printf(" %.2f\n", s.marks[i]);
    }
    printf("Extra-Curricular: ");
    int stars = (int)(s.extra_marks/2);
    for(int j=0;j<stars;j++) printf("*");
    printf(" %.2f\n", s.extra_marks);
}

// Function to generate report card (console + file)
void generateReport(Student s, int isTopper) {
    printf("\n==== Report Card ====\n");
    printf("ID: %d\nName: %s\nAttendance: %d%%\n", s.id, s.name, s.attendance);
    for(int i=0;i<SUBJECTS;i++) printf("Subject %d Marks: %.2f\n", i+1, s.marks[i]);
    printf("Extra-Curricular Marks: %.2f\nGPA: %.2f\n", s.extra_marks, s.gpa);
    if(isTopper) printf("*** Topper of the Class! ***\n");
    printf("====================\n");

    // Save individual file
    char filename[100];
    sprintf(filename, "student_%d.txt", s.id);
    FILE *fp = fopen(filename, "w");
    if(fp==NULL){ printf("Error creating file!\n"); return; }
    fprintf(fp, "==== Report Card ====\nID: %d\nName: %s\nAttendance: %d%%\n", s.id, s.name, s.attendance);
    for(int i=0;i<SUBJECTS;i++) fprintf(fp, "Subject %d Marks: %.2f\n", i+1, s.marks[i]);
    fprintf(fp, "Extra-Curricular Marks: %.2f\nGPA: %.2f\n", s.extra_marks, s.gpa);
    if(isTopper) fprintf(fp, "*** Topper of the Class! ***\n");
    fprintf(fp,"====================\n");
    fclose(fp);

    // Bar chart
    printBarChart(s);
}

int main() {
    Student students[MAX_STUDENTS];
    int count=0, choice;

    do {
        printf("\n--- Advanced Student Report Card Generator ---\n");
        printf("1. Add Student\n2. View All Students\n3. Exit\nEnter your choice: ");
        scanf("%d",&choice);

        if(choice==1){
            Student s;
            s.id = count+1;
            printf("Enter name: ");
            getchar();
            fgets(s.name, MAX_NAME, stdin);
            s.name[strcspn(s.name,"\n")]=0;

            printf("Enter attendance (0-100): ");
            scanf("%d",&s.attendance);

            for(int i=0;i<SUBJECTS;i++){
                printf("Enter marks for subject %d: ", i+1);
                scanf("%f",&s.marks[i]);
            }
            printf("Enter extra-curricular marks (0-100): ");
            scanf("%f",&s.extra_marks);

            s.gpa = calculateGPA(s);
            students[count++] = s;

            // Determine topper
            int isTopper = 1;
            for(int i=0;i<count-1;i++){
                if(students[i].gpa > s.gpa){ isTopper=0; break; }
            }

            generateReport(s, isTopper);
            printf("Report card generated and saved!\n");
        }
        else if(choice==2){
            if(count==0) { printf("No students added yet!\n"); continue; }

            // Determine topper
            float maxGPA=0.0;
            for(int i=0;i<count;i++) if(students[i].gpa>maxGPA) maxGPA=students[i].gpa;

            for(int i=0;i<count;i++){
                int isTopper = (students[i].gpa == maxGPA) ? 1 : 0;
                generateReport(students[i], isTopper);
            }
        }
        else if(choice!=3){
            printf("Invalid choice! Try again.\n");
        }

    } while(choice!=3);

    printf("Exiting program...\n");
    return 0;
}