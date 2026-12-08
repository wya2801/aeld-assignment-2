#include <fcntl.h>
#include <string.h>
#include <sys/stat.h>
#include <syslog.h>
#include <unistd.h>

int main(int argc, char *argv[])
{
    openlog(NULL, 0, LOG_USER);

    if (argc != 3) {
        syslog(LOG_ERR, "Invalid number of arguments");
        return 1;
    }

    char *writefile = argv[1];
    char *writestr = argv[2];

    int fd = open(writefile, O_WRONLY | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);
    if (fd == -1) {
        syslog(LOG_ERR, "Failed to open file");
        return 1;
    }

    syslog(LOG_DEBUG, "Writing %s to %s", writestr, writefile);

    size_t len = strlen(writestr);
    ssize_t written = write(fd, writestr, len);
    int closed = close(fd);
    
    if (written == -1 || (size_t)written != len) syslog(LOG_ERR, "Failed to write to file");
    if (closed == -1) syslog(LOG_ERR, "Failed to close file");
    if (written == -1 || closed == -1) return 1;

    return 0;
}