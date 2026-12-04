#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

/*
 * Future fan controller (user space).
 * Uses the standard hwmon interface of the lps25h driver:
 *   /sys/class/hwmon/hwmonX/temp1_input  (name == "lps25h"), milli-degC
 * Falls back to /dev/lps25h if hwmon is not found.
 * Usage: lps25h_app [threshold_degC] [count]   (count 0 = forever)
 */

static int find_hwmon(char *path, size_t size)
{
    char name_path[64], name[32];
    int i;

    for (i = 0; i < 16; i++) {
        FILE *f;

        snprintf(name_path, sizeof(name_path), "/sys/class/hwmon/hwmon%d/name", i);
        f = fopen(name_path, "r");
        if (!f)
            continue;
        if (fgets(name, sizeof(name), f) && strncmp(name, "lps25h", 6) == 0) {
            fclose(f);
            snprintf(path, size, "/sys/class/hwmon/hwmon%d/temp1_input", i);
            return 0;
        }
        fclose(f);
    }
    return -1;
}

int main(int argc, char **argv)
{
    double thr = argc > 1 ? atof(argv[1]) : 30.0;
    int count = argc > 2 ? atoi(argv[2]) : 0;
    char path[64] = "/dev/lps25h";
    int i;

    if (find_hwmon(path, sizeof(path)))
        fprintf(stderr, "hwmon not found, using %s\n", path);
    printf("source: %s\n", path);

    for (i = 0; count == 0 || i < count; i++) {
        FILE *f = fopen(path, "r");
        int mdeg;

        if (!f) {
            perror(path);
            return 1;
        }
        if (fscanf(f, "%d", &mdeg) != 1) {
            fprintf(stderr, "read error\n");
            fclose(f);
            return 1;
        }
        fclose(f);

        printf("temperature: %.2f C (threshold %.1f C) -> fan %s\n",
               mdeg / 1000.0, thr, mdeg / 1000.0 > thr ? "ON" : "OFF");
        fflush(stdout);
        sleep(1);
    }
    return 0;
}
