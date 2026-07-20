#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>

struct Employee {
    int id;
    char name[30];
    float salary;
};

int main() {
    int fd;

    struct Employee emp[3] = {
        {101, "Alice", 50000},
        {102, "Bob", 60000},
        {103, "Charlie", 55000}
    };

    // Create/Open employees.txt
    fd = open("employees.txt", O_CREAT | O_RDWR | O_TRUNC, 0644);
    if (fd < 0) {
        perror("open");
        return 1;
    }

    // Write employee records
    write(fd, emp, sizeof(emp));

    printf("Employee records written successfully.\n");

    // Update second employee record
    struct Employee updated = {102, "Bob", 65000};

    lseek(fd, sizeof(struct Employee), SEEK_SET);

    write(fd, &updated, sizeof(updated));

    printf("Second employee record updated.\n");

    // Read third employee record directly
    struct Employee temp;

    lseek(fd, 2 * sizeof(struct Employee), SEEK_SET);

    read(fd, &temp, sizeof(temp));

    printf("\nRetrieved Record:\n");
    printf("ID     : %d\n", temp.id);
    printf("Name   : %s\n", temp.name);
    printf("Salary : %.2f\n", temp.salary);

    close(fd);

    return 0;
}