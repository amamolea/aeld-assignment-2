/*
 Write a C application finder-app/writer.c as described below
  Accepts the following arguments:
     - the first argument is a full path to a file (including filename) on
       the filesystem, referred to below as writefile;
     - the second argument is a text string which will be written within
       this file, referred to below as writestr

  Exits with value 1 error and print statements if any of the arguments
  above were not specified

  Creates a new file with name and path writefile with content writestr,
  overwriting any existing file and creating the path if it doesn’t exist.
  Exits with value 1 and error print statement if the file could not be
  created.

 Example
  writer.sh /tmp/aesd/assignment1/sample.txt ios

    Creates file
      /tmp/aesd/assignment1/sample.txt
      With content:
        ios
*/
#include <errno.h>
#include <stdio.h>
#include <string.h>
#include <syslog.h>

int main(int argc, char *argv[])
{
  openlog(NULL, 0, LOG_USER);

  if (argc < 3) {
    syslog(LOG_ERR, "Insuficient arguments");
    return 1;
  }

  const char* filepath = argv[1];
  const char* content = argv[2];
  size_t content_size = strlen(content);

  FILE* f = fopen(filepath, "w");
  if (f == NULL) {
    syslog(LOG_ERR, "Open failed, %s", strerror(errno));
    return 1;
  }

  syslog(LOG_DEBUG, "Writing %s to %s", content, filepath);

  size_t res = fwrite(content, sizeof(char), content_size, f);
  if (res != content_size) {
    syslog(LOG_ERR, "Write failed");
    return 1;
  }

  return 0;
}
