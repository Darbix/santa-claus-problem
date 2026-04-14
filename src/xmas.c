//*****************************************
// xmas.c
// Author: David Kedra, xkedra00, FIT VUT
// IOS Project 2
//*****************************************

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <semaphore.h>
#include <fcntl.h>

#include <sys/stat.h>
#include <sys/shm.h>

#include "xmas.h"
#include "common.h"


mem_data_t *get_mem_ptr(int segment_id){
    // Verify the correctness of the segment return value
    if(segment_id < 0){
        fprintf(stderr, "Error: Cannot access shared memory segment!\n");
        return NULL;
    }
    // Link to shared memory
    mem_data_t *mem_ptr = shmat(segment_id, NULL, 0);

    if(mem_ptr == NULL){
        fprintf(stderr, "Error: Linking the shared memory failed!\n");
        exit(1);
    }

    return mem_ptr;
}

void sleep_rand_ms(int left, int right){
    // Nothing happens for the incorrect time
    if(right - left <= 0)
        return;

    // Multiplication by 1000 is needed for millisecond conversion (micro for usleep)
    int rnd = (rand() % ((right - left)*1000)) + (left*1000);
    usleep(rnd);
}

void santa_main(parsed_args_t *args, FILE *out_file, int segment_id){
    
    // Create a link to shared memory
    mem_data_t *mem_ptr = get_mem_ptr(segment_id);
    
    // Initialize all semaphores
    sem_t *sem_mem = sem_open(SEM_MEM_NM, O_CREAT, 0666, 1);            // Output message index and memory
    sem_t *sem_santa = sem_open(SEM_SANTA_NM, O_CREAT, 0666, 0);        // Semaphore to wake up Santa
    sem_t *sem_elf = sem_open(SEM_ELF_NM, O_CREAT, 0666, 1);            // Semaphore for counting elves
    sem_t *sem_help = sem_open(SEM_ELF_HELP_NM, O_CREAT, 0666, 0);      // Semaphore for granting help to elves
    sem_t *sem_reindeer = sem_open(SEM_REINDEER_NM, O_CREAT, 0666, 0);  // Semaphore for hitching reindeer

    // Semaphore error check
    if(sem_mem==SEM_FAILED || sem_santa==SEM_FAILED || sem_elf==SEM_FAILED || sem_help==SEM_FAILED || sem_reindeer==SEM_FAILED){
        fprintf(stderr, "Error: Opening semaphores failed!\n");
        shmdt(mem_ptr);
        exit(1);
    }
    
    // Output and shared index changes are controlled by the respective semaphore
    sem_wait(sem_mem);
        fprintf(out_file, "%d: Santa: going to sleep\n", mem_ptr->msg_index++);
    sem_post(sem_mem);

    int hitched_all = 0;    // Boolean check for hitching all reindeer
    int help_given = 1;     // Boolean check if help was actually finished and Santa went back to sleep
    int must_hitch = 0;     // Detection of the last reindeer to trigger hitching

    while(1){ // Waiting for wake up from another agent
     sem_wait(sem_santa);
        sem_wait(sem_mem);
            // All reindeer arrived
            if(mem_ptr->reindeer == args->n_rdeer && hitched_all == 0)
                must_hitch = 1;

            // Santa called after providing help to elves
            if(hitched_all == 0 && help_given == 0 && mem_ptr->elves == 0){
                fprintf(out_file, "%d: Santa: going to sleep\n", mem_ptr->msg_index++);
                
                // 3 elves can enter again and be added to the counter
                sem_post(sem_elf); // Elves are added in groups of 3, no need to post 3x

                help_given = 1;    // Help finished, reindeer can safely wake Santa
            }
            
            // If help to elves was completed and the last reindeer arrived
            if(help_given == 1 && must_hitch == 1){
                // If they are not yet hitched to the sleigh
                if(hitched_all == 0){
                    fprintf(out_file, "%d: Santa: closing workshop\n", mem_ptr->msg_index++);

                    for(unsigned int i = 0; i < args->n_rdeer; i++)
                        sem_post(sem_reindeer); 

                    hitched_all = 1;         // Everyone hitched (info for next cycle)
                    mem_ptr->stop_enter = 1; // No more elves allowed to enter, holidays

                    // *** Christmas closed *** All remaining elves must go on vacation
                    for(unsigned int i = 0; i < args->n_elf; i++)
                        sem_post(sem_elf); 
                    for(unsigned int i = 0; i < args->n_elf; i++)
                        sem_post(sem_help); 
                }
                // Reindeer are ready, end
                else if(hitched_all == 1 && mem_ptr->reindeer == 0){
                    fprintf(out_file, "%d: Santa: Christmas started\n", mem_ptr->msg_index++);
                    
                    sem_post(sem_mem);
                    break;
                }
            }
            // If 3 elves are at the door and reindeer are not yet ready, help is provided
            else if(mem_ptr->elves == 3 && must_hitch == 0){
                fprintf(out_file, "%d: Santa: helping elves\n", mem_ptr->msg_index++);

                help_given = 0; // Help started but not finished! Must not be interrupted by reindeer
                // Elf gets help and prints it; calls Santa back so he can go to sleep
                sem_post(sem_help);
                sem_post(sem_help);
                sem_post(sem_help);
            } 
            
        sem_post(sem_mem);
    }

    // Close all semaphores
    sem_close(sem_santa);
    sem_close(sem_elf);
    sem_close(sem_reindeer);
    sem_close(sem_mem);
    sem_close(sem_help);
    // Release shared memory pointer
    shmdt(mem_ptr);
    exit(0);
}


void elf_main(const int elfID, parsed_args_t *args, FILE *out_file, int segment_id){
    srand(time(NULL)*getpid()+elfID*10);

    // Create a link to shared memory
    mem_data_t *mem_ptr = get_mem_ptr(segment_id);

    // Initialize all semaphores
    sem_t *sem_mem = sem_open(SEM_MEM_NM, O_CREAT, 0666, 1);            // Output message index and memory
    sem_t *sem_santa = sem_open(SEM_SANTA_NM, O_CREAT, 0666, 0);        // Semaphore to wake up Santa
    sem_t *sem_elf = sem_open(SEM_ELF_NM, O_CREAT, 0666, 1);            // Semaphore for counting elves
    sem_t *sem_help = sem_open(SEM_ELF_HELP_NM, O_CREAT, 0666, 0);      // Semaphore for granting help to elves
    
    // Semaphore error check
    if(sem_mem==SEM_FAILED || sem_santa==SEM_FAILED || sem_elf==SEM_FAILED || sem_help==SEM_FAILED){
        fprintf(stderr, "Error: Opening semaphores failed!\n");
        shmdt(mem_ptr);
        exit(1);
    }

    // Semaphore controlled message output for index increment, elf start
    sem_wait(sem_mem);
        fprintf(out_file, "%d: Elf %d: started\n", mem_ptr->msg_index++, elfID);
    sem_post(sem_mem);

    // Repeating work-help cycle
    while(1){
        // Independent work of the elf
        sleep_rand_ms(0, args->time_elf);

        // Elf calls for help and waits in the queue (sem_elf) until free
        sem_wait(sem_mem);
            fprintf(out_file, "%d: Elf %d: need help\n", mem_ptr->msg_index++, elfID);
        sem_post(sem_mem);

        // Waiting to enter the house until there are 3 elves
        sem_wait(sem_elf);
            sem_wait(sem_mem);
                if(mem_ptr->stop_enter == 0){
                    if(mem_ptr->elves < 3)
                        mem_ptr->elves++;
                    if(mem_ptr->elves == 3)
                        sem_post(sem_santa); // Waking Santa, he waits for memory
                    else if(mem_ptr->elves < 3)
                        sem_post(sem_elf); // Another can join until there are 3
                }
            sem_post(sem_mem);

        // Waiting for Santa to grant help "helping elves"
        sem_wait(sem_help);
            sem_wait(sem_mem);
                // Only if the elf was not called after "closing workshop"
                if(mem_ptr->stop_enter == 0){
                    // Subtracting from the queue of 3, the last one wakes Santa again so he can sleep
                    --mem_ptr->elves; // Always >= 0

                    fprintf(out_file, "%d: Elf %d: get help\n", mem_ptr->msg_index++, elfID);
                    
                    if(mem_ptr->elves == 0){
                        sem_post(sem_santa);
                    }
                }
                // After "closing workshop" help is not granted, elf takes a vacation
                else{
                    fprintf(out_file, "%d: Elf %d: taking holidays\n", mem_ptr->msg_index++, elfID);
                    
                    sem_post(sem_mem);
                    break;
                }
            sem_post(sem_mem);
    }

    // Closing all semaphores
    sem_close(sem_santa);
    sem_close(sem_elf);
    sem_close(sem_help);
    sem_close(sem_mem);
    // Detaching shared memory pointer
    shmdt(mem_ptr);
    exit(0);
}

void reindeer_main(const int rdID, parsed_args_t *args, FILE *out_file, int segment_id){
    srand(time(NULL)*getpid()+rdID*10);

    // Create a link to shared memory
    mem_data_t *mem_ptr = get_mem_ptr(segment_id);
    
    // Initializing all semaphores
    sem_t *sem_mem = sem_open(SEM_MEM_NM, O_CREAT, 0666, 1);            // Output message index and memory
    sem_t *sem_santa = sem_open(SEM_SANTA_NM, O_CREAT, 0666, 0);        // Semaphore for waking Santa
    sem_t *sem_reindeer = sem_open(SEM_REINDEER_NM, O_CREAT, 0666, 0);  // Semaphore for hitching reindeer

    // Possible semaphore opening error
    if(sem_mem==SEM_FAILED || sem_santa==SEM_FAILED || sem_reindeer==SEM_FAILED){
        fprintf(stderr, "Error: Opening semaphores failed!\n");
        shmdt(mem_ptr);
        exit(1);
    }

    // Controlled message output, reindeer start
    sem_wait(sem_mem);
        fprintf(out_file, "%d: RD %d: started\n", mem_ptr->msg_index++, rdID);
    sem_post(sem_mem);
    
    // Reindeer waits for a while before returning to Santa
    sleep_rand_ms(args->time_rdeer/2, args->time_rdeer);
    
    // Reindeer returning home
    sem_wait(sem_mem);
        fprintf(out_file, "%d: RD %d: return home\n", mem_ptr->msg_index++, rdID);
        
        // Waiting for all reindeer to arrive so the last one can wake Santa
        if(++mem_ptr->reindeer == args->n_rdeer)
            sem_post(sem_santa);  // Waking Santa by the last reindeer
    sem_post(sem_mem);

    // Managing hitching to the sleigh
    sem_wait(sem_reindeer);
        sem_wait(sem_mem);
            mem_ptr->reindeer--;  // Decrementing reindeer that are already hitched
            fprintf(out_file, "%d: RD %d: get hitched\n", mem_ptr->msg_index++, rdID);
            
            // If everyone is ready for departure, the counter signals Santa again
            if(mem_ptr->reindeer == 0){
                sem_post(sem_santa);
            }
        sem_post(sem_mem);

    // Closing semaphores for the process
    sem_close(sem_mem);
    sem_close(sem_santa);
    sem_close(sem_reindeer);
    // Detaching memory pointer
    shmdt(mem_ptr);
    exit(0);
}
