//*****************************************
// general.h
// Author: David Kedra, xkedra00, FIT VUT
// IOS Project 2
//*****************************************

#ifndef _GENERAL_H_
#define _GENERAL_H_

#include "common.h"

/**
 * @brief Function to process input arguments representing process counts and times
 * @param argc number of arguments
 * @param argv array of char* arguments
 * @param args structure where parsed values will be stored 
 */
void parse_args(int argc, char *argv[], parsed_args_t *args);

/**
 * @brief Creates a duplicated process and starts the required function (Santa/Elf/Rdeer) based on process type
 * @param proc_type type of process to start in the new process
 * @param id process number passed to the newly created process
 * @param out_file output file for process messages
 * @param segment_id shared memory ID
 * @return returns forked process PID (in the parent process only)
 */
pid_t create_process(int proc_type, int id, parsed_args_t *args, FILE *out_file, int segment_id);

/**
 * @brief Waits for child processes to terminate
 * @return returns 0 on success, or 1 on error 
 * @param santa_pid stored return code of the Santa process fork
 * @param elf_pids stored return codes of the Elf process forks (array)
 * @param reindeer_pids stored return codes of the Reindeer process forks (array)
 * @param args pointer to the structure of input values, information, and required counts
 */
int wait_for_pids(pid_t santa_pid, pid_t *elf_pids, pid_t *reindeer_pids, parsed_args_t *args);

/**
 * @brief Deletes all used semaphores from the system
 */
void unlink_all_sems();

/**
 * @brief Cleans up resources and deletes all used semaphores from the system
 * @param mem_ptr pointer to shared memory for detachment
 * @param out_file output file for process messages
 * @param segment_id shared memory ID
 */
void cleanup(mem_data_t *mem_ptr, int segment_id, FILE *out_file);

#endif
