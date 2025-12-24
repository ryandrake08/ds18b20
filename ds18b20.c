#include <glob.h>
#include <stdio.h>

int main(void)
{
    glob_t globbuf;
    FILE *filep;
    long value;

    if (glob("/sys/bus/w1/devices/28-*/w1_slave", 0, NULL, &globbuf) != 0)
    {
        printf("No DS18B20 sensors found\n");
        return 1;
    }

    for (size_t i = 0; i < globbuf.gl_pathc; i++)
    {
        if ((filep = fopen(globbuf.gl_pathv[i], "r")) == NULL)
        {
            printf("open error\n");
            return 1;
        }

        fscanf(filep, "%*[^t]t=%ld", &value);
        printf("%.15s: %ld.%03ld degrees C\n", globbuf.gl_pathv[i] + 20,
               value / 1000, value % 1000);

        fclose(filep);
    }

    globfree(&globbuf);
    return 0;
}
