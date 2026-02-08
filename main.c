/**
 * @file mjiggler/main.c
 *
 * Minimal mouse jiggler using libevdev/uinput.
 *
 * References:
 * - https://www.kernel.org/doc/html/v4.12/input/uinput.html
 * - https://www.freedesktop.org/software/libevdev/doc/latest/group__uinput.html
 */

#include <libevdev/libevdev-uinput.h>
#include <libevdev/libevdev.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

int
main(void)
{
   struct libevdev *dev;
   struct libevdev_uinput *uidev;
   int delta, axis;

   dev = libevdev_new();
   libevdev_set_name(dev, "Fake Mouse");
   libevdev_enable_event_type(dev, EV_REL);
   libevdev_enable_event_code(dev, EV_REL, REL_X, 0);
   libevdev_enable_event_code(dev, EV_REL, REL_Y, 0);
   libevdev_enable_event_type(dev, EV_KEY);  /* required for a valid mouse */
   libevdev_enable_event_code(dev, EV_KEY, BTN_MIDDLE, 0);
   libevdev_enable_event_type(dev, EV_SYN);
   libevdev_enable_event_code(dev, EV_SYN, SYN_REPORT, 0);

   uidev = 0;
   if (libevdev_uinput_create_from_device(dev, LIBEVDEV_UINPUT_OPEN_MANAGED, &uidev) != 0)
   {
      perror("libevdev_uinput_create_from_device");
      return -1;
   }

   srand(time(0));
   while (1)
   {
      delta = rand() % 41 - 20;  /* between -20 and 20 */
      axis = rand() % 2;  /* 0 or 1 */
      if (axis)
      {
         axis = REL_X;
      }
      else  /* axis == 0 */
      {
         axis = REL_Y;
      }

      libevdev_uinput_write_event(uidev, EV_REL, axis, delta);
      libevdev_uinput_write_event(uidev, EV_SYN, SYN_REPORT, 0);
      sleep(5);
   }

   return 0;
}
