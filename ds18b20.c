#include <dirent.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
 
int main(int argc, char *argv[])
{
    const char* devices_path = "/sys/bus/w1/devices/";
    char path[PATH_MAX];
    char buf[100];
    DIR* dirp;
    struct dirent* direntp;
    FILE* filep;
    char* temp;
    long value;

    // Check if /sys/bus/w1/devices/ exists.
    if((dirp = opendir(devices_path)) == NULL)
    {
        printf("opendir error\n");
        return 1;
    }

    // Reads the directories or files in the current directory.
    while((direntp = readdir(dirp)) != NULL)
    {
        // If 28- is the substring of d_name,
        // then copy d_name to rom and print rom.  
        if(strstr(direntp->d_name,"28-"))
        {
            // path becomes "/sys/bus/w1/devices/28-0xxxxxxxx/w1_slave"
            strcpy(path,devices_path);
            strcat(path,direntp->d_name);
            strcat(path,"/w1_slave");

            // Open the file in the path.
            if((filep = fopen(path,"r")) == NULL) 
            {
                printf("open error\n");
                return 1;
            }

            // Read the file
            if(fread(buf,1,sizeof(buf),filep) <= 0)
            {
                printf("read error\n");
                return 1;
            }

            // Returns the first index of 't'.
            temp = strchr(buf,'t');

            // Read the string following "t=".
            sscanf(temp,"t=%s",temp);

            // parse into integer
            value = strtol(temp,(char**)NULL,10);
            printf("%s: %ld.%03ld degrees C\n",direntp->d_name,value/1000,value%1000);

            fclose(filep);
        }
    }

    closedir(dirp);
    return 0;
}
