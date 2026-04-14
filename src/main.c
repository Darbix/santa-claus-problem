//*****************************************
// main.c
// Author: David Kedra, xkedra00, FIT VUT
// IOS Project 2
//*****************************************

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <semaphore.h>

#include <sys/shm.h>
#include <sys/wait.h>

#include "general.h"


int main(int argc, char *argv[]){
	// Structure for input arguments (counts of elves, times, etc.)
	parsed_args_t args;
	// Parsing arguments into a structure of type parsed_args_t
	parse_args(argc, argv, &args);

	// Output file
	FILE *out_file = fopen(OUT_FILE, "w");
	if(out_file == NULL){
		fprintf(stderr, "Error: Opening the output file failed!\n");
		exit(1);
	}
	// Disable buffering, replacement for fflush after every fprintf in processes
	setbuf(out_file, NULL);

	// Shared memory with a private key
	int segment_id = shmget(IPC_PRIVATE, sizeof(mem_data_t), IPC_CREAT | IPC_EXCL | 0666);
	if(segment_id < 0){
		fprintf(stderr, "Error: Creating shared memory failed!\n");
		exit(1);
	}
	
	// Attach the shared memory and store data into the created structure
	mem_data_t *mem_ptr = shmat(segment_id, NULL, 0);
	mem_ptr->msg_index = 1;				// Message index starts from 1
	mem_ptr->elves = 0;
	mem_ptr->reindeer = 0;
	mem_ptr->stop_enter = 0;
	
	pid_t elf_pids[args.n_elf];			// Pids of elf processes
	pid_t reindeer_pids[args.n_rdeer];	// Pids of reindeer processes

	// Create one Santa process
	pid_t pid_santa = create_process(P_SANTA, 0, &args, out_file, segment_id);
	if(pid_santa == -1){
		cleanup(mem_ptr, segment_id, out_file);
		exit(1);
	}

	// Create args.n_elf Elf processes, pids are stored in an array
	for(unsigned int i = 0; i < args.n_elf; i++){
		elf_pids[i] = create_process(P_ELF, i+1, &args, out_file, segment_id);
		if(elf_pids[i] == -1){
			cleanup(mem_ptr, segment_id, out_file);
			exit(1);
		}
	}
	
	// Create args.n_rdeer Reindeer processes
	for(unsigned int i = 0; i < args.n_rdeer; i++){
		reindeer_pids[i] = create_process(P_REINDEER, i+1, &args, out_file, segment_id);
		if(reindeer_pids[i] == -1){
			cleanup(mem_ptr, segment_id, out_file);
			exit(1);
		}
	}

	// Wait for individual processes to finish
	if(wait_for_pids(pid_santa, elf_pids, reindeer_pids, &args)){
		cleanup(mem_ptr, segment_id, out_file);
		exit(1);
	}

	cleanup(mem_ptr, segment_id, out_file);
	return 0;
}
