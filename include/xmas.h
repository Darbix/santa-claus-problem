//*****************************************
// xmas.h
// Author: David Kedra, xkedra00, FIT VUT
// IOS Project 2
//*****************************************

#ifndef _XMAS_H_
#define _XMAS_H_

#include "common.h"

/**
 * @brief Main process of Santa. Cyclic behaviour, reacts to elves and reindeer
 * @param args structure of parsed configuration arguments
 * @param out_file output file where text messages are written
 */
void santa_main(parsed_args_t *args, FILE *out_file, int segment_id);

/**
 * @brief Main process of an Elf. After random work time, goes to Santa for help and back to work
 * @param args structure of parsed configuration arguments
 * @param out_file output file where text messages are written
 * @param elfID number of the created elf process (1 to args->n_elf)
 * @param segment_id shared memory ID
 */
void elf_main(const int elfID, parsed_args_t *args, FILE *out_file, int segment_id);

/**
 * @brief Main process of a Reindeer. Returns from a vacation after random time and waits for Santa
 * @param args structure of parsed configuration arguments
 * @param out_file output file where text messages are written
 * @param rfID number of the created reindeer process (1 to args->n_rdeer)
 * @param segment_id shared memory ID
 */
void reindeer_main(const int rdID, parsed_args_t *args, FILE *out_file, int segment_id);

/**
 * @brief Creates a pointer to the allocated shared memory in the form of a structure
 * @param segment_id shared memory ID
 * @return pointer to the mem_data_t structure in the shared segment
 */
mem_data_t *get_mem_ptr(int segment_id);

/**
 * @brief Function that puts the current process to sleep for a random time (in ms)
 * @param left lower bound of the interval for the random number (ms)
 * @param right upper bound of the interval for the random number (ms)
 */
void sleep_rand_ms(int left, int right);

#endif
