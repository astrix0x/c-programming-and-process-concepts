#include <stdio.h>

struct Student {
    int id;
    char grade;
    char name[20];
};

int main() {
    struct Student s1 = {101, 'A', "Alice"};
    struct Student s2 = {102, 'B', "Bob"};
    struct Student s3 = {103, 'A', "Charlie"};

    printf("--- Student s1 ---\n");
    printf("ID:    %d\n", s1.id);
    printf("Name:  %s\n", s1.name);
    printf("Grade: %c\n\n", s1.grade);

    printf("--- Student s2 ---\n");
    printf("ID:    %d\n", s2.id);
    printf("Name:  %s\n", s2.name);
    printf("Grade: %c\n\n", s2.grade);

    printf("--- Student s3 ---\n");
    printf("ID:    %d\n", s3.id);
    printf("Name:  %s\n", s3.name);
    printf("Grade: %c\n\n", s3.grade);

    printf("Total Struct Size: %lu bytes\n", sizeof(s1));

    return 0;
}
