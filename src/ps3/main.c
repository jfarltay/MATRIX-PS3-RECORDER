/*
 * MATRIX PS3 RECORDER - bootstrap executable.
 * This is a launchable shell only; capture is intentionally unavailable until
 * a real, tested in-game backend is implemented.
 */
#include <stdio.h>

int main(void)
{
    /* PSL1GHT redirects stdout/stderr to the LV2 TTY when a debug channel is
       available. This diagnostic is useful during early bring-up. */
    puts("MATRIX PS3 RECORDER");
    puts("BOOTSTRAP BUILD - CAPTURE BACKEND NOT READY");
    puts("No recording command will be sent by this build.");
    return 0;
}
