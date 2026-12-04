#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

/* Usage: lps25h_app [threshold_degC] [count]   (count 0 = forever) */
int main(int argc, char **argv)
{
    double thr = argc > 1 ? atof(argv[1]) : 30.0;
    int count = argc > 2 ? atoi(argv[2]) : 0;
    int i;

    for (i = 0; count == 0 || i < count; i++) {
        FILE *f = fopen("/dev/lps25h", "r");
        int mdeg;

        if (!f) {
            perror("/dev/lps25h");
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
