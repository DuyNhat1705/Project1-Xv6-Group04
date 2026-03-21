#include "kernel/types.h"
#include "kernel/param.h"
#include "user/user.h"

// [Project 1 modification]
/*
 * xargs for xv6
 *
 * Behavior:
 * - Read input from stdin line by line
 * - For each line:
 *      run command (given in argv) + append that line as an argument
 *
 * Example:
 *   echo hello | xargs echo hi
 *   -> exec("echo", ["echo", "hi", "hello", 0])
 */

void run_command(int argc, char *argv[], char *line) {
    char *exec_argv[MAXARG];
    int j;
    // Copy original arguments (skip argv[0] = "xargs")
    for (j = 1; j < argc; j++)
        exec_argv[j-1] = argv[j];
    exec_argv[j-1] = line;
    exec_argv[j] = 0;

    int pid = fork();
    if (pid < 0) { fprintf(2, "fork failed\n"); exit(1); }
    if (pid == 0) {
        exec(exec_argv[0], exec_argv);
        fprintf(2, "exec failed\n");
        exit(1);
    } else {
        wait(0);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(2, "Usage: xargs command [args...]\n");
        exit(1);
    }
    if (argc >= MAXARG - 1) {
        fprintf(2, "xargs: too many arguments\n");
        exit(1);
    }

    char buf[512];
    int i = 0;
    char c;
    int n;  // store return value of read

    while ((n = read(0, &c, 1)) == 1) {
        if (c == '\n') {
            buf[i] = 0;
            run_command(argc, argv, buf);
            i = 0;
        } else {
            if (i >= sizeof(buf) - 1) {
                fprintf(2, "xargs: input line too long\n");
                exit(1);
            }
            buf[i++] = c;
        }
    }

    // Handle last line if no newline at end
    if (i > 0) {
        buf[i] = 0;
        run_command(argc, argv, buf);
    }

    exit(0);
}
