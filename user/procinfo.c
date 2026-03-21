#include "kernel/types.h"
#include "user/user.h"

// [Project 1 modification]
/*
 * procinfo - user program to retrieve process information
 *
 * Usage:
 *   procinfo        -> show info of current process
 *   procinfo <pid>  -> show info of specified process
 *
 * This program calls the procinfo system call to fetch
 * process information from the kernel and prints it.
 */

int main(int argc, char *argv[]) {
    struct procinfo info;
    int pid;

    // Determine target PID
    if (argc > 1) {
        pid = atoi(argv[1]);  // convert argument to integer
    } else {
        pid = getpid();       // default: current process
    }

    // Call system call
    if (procinfo(pid, &info) == 0) {

        // Mapping process states to human-readable strings
        char *states[] = {
            "UNUSED",
            "USED",
            "SLEEPING",
            "RUNNABLE",
            "RUNNING",
            "ZOMBIE"
        };

        // Print process information
        printf("Process: %s\n", info.name);
        printf("PID: %d, PPID: %d\n", info.pid, info.ppid);

        // Ensure state index is valid before accessing array
	int nstates = sizeof(states) / sizeof(states[0]);
	if (info.state >= 0 && info.state < nstates) {
       	 printf("State: %s\n", states[info.state]);
	} else {
   	 printf("State: UNKNOWN\n");
	}

        printf("Memory: %ld bytes\n", info.sz);

    } else {
        // Handle invalid PID or syscall failure
        printf("procinfo failed (PID %d not found)\n", pid);
    }

    exit(0);
}
