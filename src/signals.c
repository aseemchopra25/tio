/*
 * tio - a serial device I/O tool
 *
 * Copyright (c) 2022  Martin Lund
 *
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public License
 * as published by the Free Software Foundation; either version 2
 * of the License, or (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, write to the Free Software
 * Foundation, Inc., 51 Franklin Street, Fifth Floor, Boston, MA
 * 02110-1301, USA.
 */

#include "config.h"
#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>
#include <errno.h>
#include "error.h"
#include "print.h"
#include "misc.h"
#include "tty.h"

static void signal_write(const char *message, size_t length)
{
    ssize_t unused = write(STDERR_FILENO, message, length);
    (void) unused;
}

static void signal_handler(int signum)
{
    /* Only async-signal-safe functions may be called here. tio_printf()
     * takes the stdio lock which another thread may hold when the signal
     * arrives, and exit() runs the atexit() handlers which are not
     * reentrant either; both can deadlock or corrupt state. */
    switch (signum)
    {
        case SIGHUP:
        {
            static const char message[] = "\r\nReceived SIGHUP signal\r\n";
            signal_write(message, sizeof(message) - 1);
            break;
        }
        case SIGINT:
        {
            static const char message[] = "\r\nReceived SIGINT signal\r\n";
            signal_write(message, sizeof(message) - 1);
            break;
        }
    }

    /* Restore terminal settings in reverse order of configuration, as
     * the atexit() handlers would (tcsetattr() is async-signal-safe) */
    stdout_restore();
    stdin_restore();

    _exit(EXIT_FAILURE);
}

void signal_handlers_install(void)
{
    signal(SIGHUP, signal_handler);
    signal(SIGINT, signal_handler);
    signal(SIGPIPE, SIG_IGN);
}
