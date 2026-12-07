/*
 * MATRIX PS3 RECORDER - safe launch shell.
 *
 * This build deliberately does not claim to record gameplay. It opens a
 * native PS3 system dialog and remains alive until the user dismisses it,
 * instead of printing to a debug TTY and exiting immediately.
 */
#include <unistd.h>
#include <sysutil/msg.h>
#include <sysutil/sysutil.h>

static volatile int dialog_finished = 0;

static void dialog_callback(msgButton button, void *userdata)
{
    (void)button;
    (void)userdata;
    dialog_finished = 1;
}

static void system_callback(u64 status, u64 param, void *userdata)
{
    (void)param;
    (void)userdata;
    if (status == SYSUTIL_EXIT_GAME)
        dialog_finished = 1;
}

int main(void)
{
    const char *message =
        "MATRIX PS3 RECORDER\n\n"
        "Launcher started successfully.\n\n"
        "Recording is not available in this build.\n"
        "The gameplay capture backend is still under development.\n\n"
        "Press X / OK to return to the XMB.";

    if (sysUtilRegisterCallback(SYSUTIL_EVENT_SLOT0, system_callback, 0) != SYSUTIL_OK)
        return 1;

    if (msgDialogOpen2(MSG_DIALOG_NORMAL | MSG_DIALOG_BTN_TYPE_OK,
                       message, dialog_callback, 0, 0) != 0) {
        sysUtilUnregisterCallback(SYSUTIL_EVENT_SLOT0);
        return 2;
    }

    while (!dialog_finished) {
        sysUtilCheckCallback();
        usleep(10000);
    }

    msgDialogClose(1000.0f);
    sysUtilCheckCallback();
    sysUtilUnregisterCallback(SYSUTIL_EVENT_SLOT0);
    return 0;
}
