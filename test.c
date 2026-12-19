#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>

int main()
{
    int fd ;
    char buffer[9];
    int bytes;
    fd= open("text.txt", O_RDONLY);
    bytes = read(fd, buffer, 9);
    buffer[bytes] = '\0';
    printf("Read: %s\n", buffer);
    printf("%i",bytes);
    return (0);
}