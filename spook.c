/***********************************
 * spook text editor
 *
 * init terminal (raw mode, alt screen)
 * load file into buffer
 * loop:
 *     render()
 *     key = read_key()
 *     handle(key)
 *     if quit: break
 * restore terminal
 *
 */
#include <ctype.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <termios.h>
#include <unistd.h>

struct termios orig_termios;

void die(const char *s)
{
    perror(s);
    exit(1);
}

void disableRawMode()
{ // Restore terminal into cooked mode :]
    if (tcsetattr(STDIN_FILENO, TCSAFLUSH, &orig_termios) == -1)
        die("tcsetattr");
}

void enableRawMode()
{
    if (tcgetattr(STDIN_FILENO, &orig_termios) == -1)
        die("tcgetattr");   // Get current terminal mode
    atexit(disableRawMode); // Run when exiting program

    struct termios raw = orig_termios; // New terminal mode for settings

    // Standard raw mode, except ctrl-V still works lol
    raw.c_iflag &= ~(BRKINT | ICRNL | INPCK | ISTRIP | IXON);
    raw.c_oflag &= ~(OPOST);
    raw.c_cflag |= (CS8);
    raw.c_lflag &= ~(ECHO | ICANON | ISIG);
    // Speed of read function
    raw.c_cc[VMIN] = 0;  // Byte minimum for return
    raw.c_cc[VTIME] = 1; // Time in 1/10 sec

    // Set terminal attributes with settings
    if (tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw) == -1)
        die("tcsetattr");
}

// int main(int argc, char **argv)
int main()
{
    enableRawMode(); // Set raw mode

    while (1)
    {
        char c = '\0';
        if (read(STDIN_FILENO, &c, 1) == -1 && errno != EAGAIN)
            die("read");
        if (iscntrl(c))
        {
            printf("%d\r\n", c);
        }
        else
        {
            printf("%d ('%c')\r\n", c, c);
        }
        if (c == 'q')
            break;
    }
    return 0;
}