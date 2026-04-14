//*****************************************
// common.h
// Author: David Kedra, xkedra00, FIT VUT
// IOS Project 2
//*****************************************

#ifndef _COMMON_H_
#define _COMMON_H_

// Output file
#define OUT_FILE "logs.out"

// Enumeration of choices for create_process
enum proc_type {P_SANTA, P_ELF, P_REINDEER};


// Memory semaphore name protects reading/writing to shared memory
#define SEM_MEM_NM 		"xkedra00_sem_index_000"

// Santa semaphore name for waking up
#define SEM_SANTA_NM 	"xkedra00_sem_santa_001"

// Semaphore to hold entry for more than 3 elves
#define SEM_ELF_NM 		"xkedra00_sem_elf_010"

// Semaphore for granting help to elves
#define SEM_ELF_HELP_NM "xkedra00_sem_help_011"

// Semaphore for hitching reindeer
#define SEM_REINDEER_NM "xkedra00_sem_reindeer_100"


// Structure in shared memory
typedef struct{
	unsigned int msg_index;		// Index before each message
	unsigned int elves;			// Number of elves entering Santa's workshop
	unsigned int reindeer;		// Number of arrived reindeer
	int stop_enter;				// Stop sign for elves after closing the house
} mem_data_t;

// Structure filled with parsed arguments from program input
typedef struct{
	unsigned int n_elf;			// Number of elves
	unsigned int n_rdeer;		// Number of reindeer
	unsigned int time_elf;		// Time in [ms], elf works alone
	unsigned int time_rdeer;	// Time in [ms], after which a reindeer returns
} parsed_args_t;

#endif
