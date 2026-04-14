//*****************************************
// general.c
// Author: David Kedra, xkedra00, FIT VUT
// IOS Project 2
//*****************************************

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <semaphore.h>
#include <sys/wait.h>
#include <sys/shm.h>

#include "general.h"
#include "xmas.h"


void unlink_all_sems(){
	// Delete all semaphores from the system
	sem_unlink(SEM_MEM_NM);
	sem_unlink(SEM_SANTA_NM);
	sem_unlink(SEM_ELF_NM);
	sem_unlink(SEM_REINDEER_NM);
	sem_unlink(SEM_ELF_HELP_NM);
}

int wait_for_pids(pid_t santa_pid, pid_t *elf_pids, pid_t *reindeer_pids, parsed_args_t *args){
	// Each termination loads process termination information into it
	int exit_status = 0;
	int wrong_exit = 0;
	// Waiting for all processes from the main process
	waitpid(santa_pid, &exit_status, 0);
	// Process exit code, others will gradually terminate
	if((wrong_exit = WEXITSTATUS(exit_status)) != 0)
		fprintf(stderr, "Error: Terminating the Santa process failed!\n");
	
	for(unsigned int i = 0; i < args->n_elf; i++){
		waitpid(elf_pids[i], &exit_status, 0);	

		// Checking correct process termination with exit code 0
		if(wrong_exit == 0 && WEXITSTATUS(exit_status) != 0){
			fprintf(stderr, "Error: Terminating an Elf process failed!\n");
			wrong_exit = WEXITSTATUS(exit_status);
		}
		
	}
	for(unsigned int i = 0; i < args->n_rdeer; i++){
		waitpid(reindeer_pids[i], &exit_status, 0);	
		
		// Checking correct process termination with exit code 0
		if(wrong_exit == 0 && WEXITSTATUS(exit_status) != 0){
			fprintf(stderr, "Error: Terminating a Reindeer process failed!\n");
			wrong_exit = WEXITSTATUS(exit_status);
		}
	}
	return wrong_exit;
}

pid_t create_process(int proc_type, int id, parsed_args_t *args, FILE *out_file, int segment_id){

	pid_t curr_pid = fork();
	if(curr_pid == -1){
		fprintf(stderr, "Error: Forking a process failed!\n");
	}
	else if(curr_pid == 0){
		// New process starts and ends with the corresponding function:
		if(proc_type == P_SANTA){
			santa_main(args, out_file, segment_id);
		}
		else if(proc_type == P_ELF){
			elf_main(id, args, out_file, segment_id);
		}
		else if(proc_type == P_REINDEER){
			reindeer_main(id, args, out_file, segment_id);
		}
		// This will not execute if the process started successfully
		fprintf(stderr, "Error: Starting a process failed!\n");
		exit(1);
	}
	return curr_pid;
}

void parse_args(int argc, char *argv[], parsed_args_t *args){
	 if (argc == 1) {
        printf("Usage: ./main NE NR TE TR\n");
        printf("  NE: Number of elves (0 < NE < 1000)\n");
        printf("  NR: Number of reindeer (0 < NR < 20)\n");
        printf("  TE: Max time an elf works alone [ms] (0 <= TE <= 1000)\n");
        printf("  TR: Max time a reindeer is on vacation [ms] (0 <= TR <= 1000)\n");
        exit(0);
    }

	// The program must always be run with additional 4 arguments
	if(argc != 5){
		fprintf(stderr, "Error: Invalid arguments given!\n");
		exit(1);
	}
	
	// Parsing input arguments into corresponding variables
	for(int i = 1; i < argc; i++){
		char *temp = NULL;
		// Storing the conversion of the argument to a number
		int temp_int = (int)strtol(argv[i], &temp, 10);
		
		// Helper for storing argument error
		char bad_arg = 1;
		
		// If the argument contains a valid number, it will be stored in the corresponding variable
		if(temp_int >= 0 && temp[0] == '\0'){
			switch (i){
				case 1:
					args->n_elf = temp_int; 
					bad_arg = temp_int < 1000? 0: 1; 
					if(bad_arg)
						break;
					bad_arg = temp_int != 0? 0: 1;
					break;
				case 2:
					args->n_rdeer = temp_int; 
					bad_arg = temp_int < 20? 0: 1; 
					if(bad_arg)
						break;
					bad_arg = temp_int != 0? 0: 1;
					break;
				case 3:
					args->time_elf = temp_int; 
					bad_arg = temp_int <= 1000? 0: 1;
					break;
				case 4:
					args->time_rdeer = temp_int; 
					bad_arg = temp_int <= 1000? 0: 1;
					break;
			}
		}
		if(bad_arg){
			fprintf(stderr, "Error: Invalid argument format provided!\n");
			exit(1);
		}
	}
}

void cleanup(mem_data_t *mem_ptr, int segment_id, FILE *out_file) {
    // Detach shared memory if pointer exists
    if (mem_ptr != NULL)
        shmdt(mem_ptr);

    // Remove the shared memory segment from the system
    if (segment_id >= 0) {
        if (shmctl(segment_id, IPC_RMID, NULL) < 0)
            fprintf(stderr, "Error: Removing shared memory failed!\n");
    }

    // Remove named semaphores from the system
    unlink_all_sems();

    // Close the output file
    if (out_file != NULL)
        fclose(out_file);
}
